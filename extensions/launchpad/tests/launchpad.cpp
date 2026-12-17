// Launchpad session mode end to end: the driver's probe, the mode handshake,
// pad presses with quantized and immediate launches, and LED changes, with a
// fake USB device standing in for the pad.
#include "extension.cpp"
#include <cstdio>
#include <cstring>

#define CHECK(value) do { if (!(value)) return __LINE__; } while (false)
using namespace opxy;
using namespace opxy::extensions;
using namespace opxy::extensions::launchpad;

namespace {
const u32 kMessages = 512;
u8 sent[kMessages][4];
u32 sent_count;
u32 out_transfers, in_transfers, interfaces;
u8 mode_bytes[24];
bool got_mode;
u8 injected[64];
u32 injected_length;

u32 launches, launch_track, launch_pattern;
bool accept_launch = true;
Context launched;
bool launch_action(const Context& c, u32 track, u32 pattern) {
    if (!accept_launch) return false;
    ++launches; launch_track = track; launch_pattern = pattern; launched = c;
    return true;
}
const MotionActions actions = {nullptr, launch_action};

const usb::Driver* registered;
bool add_driver(const usb::Driver& d) { registered = &d; return true; }
const usb::Registry registry = {add_driver};

void fake_log(const char*) {}
i32 fake_control(const usb::Device&, u8, u8, u16, u16, void*, u16) { return 0; }
i32 fake_set_interface(const usb::Device&, u8 interface, u8 alternate) {
    if (interface == kMidiInterface && alternate == 0) ++interfaces;
    return 0;
}
i32 fake_transfer(const usb::Device&, u8 endpoint, u8 type, void* data, u16 length, u32) {
    if (type != kBulk) return -1;
    if (endpoint == kInEndpoint) {
        ++in_transfers;
        if (!injected_length) return -14;
        const u32 n = injected_length < length ? injected_length : length;
        std::memcpy(data, injected, n);
        injected_length = 0;
        return static_cast<i32>(n);
    }
    if (endpoint != kOutEndpoint) return -1;
    ++out_transfers;
    const u8* bytes = static_cast<const u8*>(data);
    if (length == 24 && !got_mode) {
        std::memcpy(mode_bytes, bytes, 24);
        got_mode = true;
        return 24;
    }
    for (u32 i = 0; i + 4 <= length; i += 4) {
        if (sent_count >= kMessages) return -1;
        std::memcpy(sent[sent_count], bytes + i, 4);
        ++sent_count;
    }
    return static_cast<i32>(length);
}
const usb::Services fake_services = {fake_log, fake_control, fake_set_interface, fake_transfer};

bool has_message(u8 a, u8 b, u8 c, u8 d) {
    for (u32 i = 0; i < sent_count; ++i)
        if (sent[i][0] == a && sent[i][1] == b && sent[i][2] == c && sent[i][3] == d) return true;
    return false;
}
void inject(const u8* bytes, u32 length) {
    std::memcpy(injected, bytes, length);
    injected_length = length;
}
void tick() {
    const Motion sample = {0, 0, 0, 0, false};
    const InputMonitor monitor = {false, false, false};
    motion_hooks.motion(sample, monitor, actions);
}
void pump(u32 count = 8) { for (u32 i = 0; i < count; ++i) tick(); }
void cancel_button(u8 number, u8 value) {
    const u8 packet[8] = {0x0b, 0xb0, number, value, 0x1b, 0xb0, number, value};
    inject(packet, 8);
    pump();
}
void pad_press(u8 note) {
    const u8 packet[8] = {0x09, 0x90, note, 0x7f, 0x19, 0x90, note, 0x7f};
    inject(packet, 8);
    pump();
}
}

int main() {
    CHECK(hooks.context && hooks.usb_host_ready && motion_hooks.motion);
    hooks.usb_host_ready(registry);
    CHECK(registered && std::strcmp(registered->name, "launchpad") == 0);
    const u16 match = registered->matches[0].flags;
    CHECK(match == (usb::match::vendor | usb::match::product));
    CHECK(registered->matches[0].vendor_id == kVendor && registered->matches[0].product_id == kProduct);
    usb::Device d = {};
    d.handle = 1;
    CHECK(registered->probe(fake_services, d, 0) == 1);
    CHECK(registered->probe(fake_services, d, 2) == 0);
    CHECK(registered->probe(fake_services, d, 1) == 1);

    // Track 0 plays pattern 0 (with notes); both tracks 0 and 1 hold two patterns.
    Context c = {};
    c.recording = {1, 2, 0, 16 * 480, 0, 0, true, true};
    c.playing = true;
    c.grid.current[0] = 0;
    c.grid.current[1] = 0;
    c.grid.counts[0] = 2;
    c.grid.counts[1] = 2;
    c.grid.notes[0][0] = 1;
    c.grid.notes[0][1] = 0;
    c.grid.notes[1][1] = 1;
    c.transport = {1200, 100, true};
    hooks.context(c);

    // Two updates open the interface and send Programmer mode and brightness.
    pump();
    CHECK(interfaces == 1 && got_mode);
    CHECK(mode_bytes[0] == 0x04 && mode_bytes[1] == 0xf0 && mode_bytes[5] == 0x29);
    CHECK(mode_bytes[12] == 0x04 && mode_bytes[20] == 0x07 && mode_bytes[22] == 0x28 &&
          mode_bytes[23] == 0xf7);
    // Pad colours: playing track 0 pattern 0 pulses green; its empty pattern 1 is
    // dim white; a pattern it does not hold is dark.
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 21));
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 1));
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 0));
    CHECK(has_message(0x0b, 0xb0, cc::session, 21));
    CHECK(has_message(0x0b, 0xb0, cc::user, 21));
    CHECK(has_message(0x0b, 0xb0, cc::up, 1));

    // A quantized press waits for the next bar (384 ticks at 100).
    pad_press(pad_note(1, 0));  // track 0, pattern 1
    CHECK(launches == 0);
    c.transport.ticks96 = 383; hooks.context(c); pump();
    CHECK(launches == 0);
    c.transport.ticks96 = 384; hooks.context(c); pump();
    CHECK(launches == 1 && launch_track == 0 && launch_pattern == 1);
    CHECK(launched.transport.ticks96 == 384);

    // A press on a pattern the track does not hold is ignored.
    pad_press(pad_note(2, 0));
    CHECK(launches == 1);

    // Stopped: a quantized press launches at once.
    c.transport.playing = false; c.playing = false; hooks.context(c);
    pad_press(pad_note(1, 0));
    CHECK(launches == 2 && launch_track == 0 && launch_pattern == 1);
    c.transport.playing = true; c.playing = true; c.transport.ticks96 = 100; hooks.context(c);

    // User turns quantize off: the button goes dark and a press launches at once.
    cancel_button(cc::user, 0x7f);
    pump(2);
    CHECK(has_message(0x0b, 0xb0, cc::user, 0));
    pad_press(pad_note(1, 1));  // track 1, pattern 1 (has notes)
    CHECK(launches == 3 && launch_track == 1 && launch_pattern == 1);

    // Up and down move the pattern page; a missing page 2 pad is dark.
    cancel_button(cc::up, 0x7f);
    pump(40);  // let the diagnostic press blip on pad 0 decay
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 0));
    pad_press(pad_note(0, 0));
    CHECK(launches == 3);
    cancel_button(cc::down, 0x7f);
    pump(40);
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 21));

    // Unplug: no more transfers.
    registered->remove(fake_services, d, 0);
    const u32 before = out_transfers + in_transfers;
    pump();
    CHECK(out_transfers + in_transfers == before);

    std::puts("ok");
    return 0;
}
