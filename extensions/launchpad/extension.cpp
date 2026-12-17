#include <opxy/extension.hpp>
#include <opxy/usb_host.hpp>
#include "launchpad.hpp"

// Launchpad session mode for the OP-XY: the XY hosts the pad and owns both
// directions of its MIDI interface. The motion callback reads presses, launches
// a pattern at once or at the next bar line, and sends only LED changes.
namespace opxy { namespace extensions { namespace launchpad {
namespace {

const u8 kPendingNone = 0xff;
const u32 kInLength = 64, kOutLength = 64;
const u32 kReadEvery = 8, kTimeoutMs = 50;

usb::Services services;
usb::Device device;
volatile bool attached;
u8 init_step;
bool ready;

Context view;
bool have_view;

u8 page;              // 0: patterns 1-8, 1: patterns 9-16
bool quantize;
u8 pending[8];        // a pattern index per track, kPendingNone when empty
u32 pending_target;
u32 updates;
u32 last_ticks;
bool have_last_ticks;
u16 sent_pads[kPads];
u16 sent_buttons[8];
bool sent_valid;

// Temporary field diagnostics: pad 0 blinks white when a pad press is read and
// pad 63 pulses green when launch_pattern returns false. Remove after the test.
u32 debug_input, debug_fail;
u32 last_read_status;

void log_line(const char* tag, u32 a, u32 b, u32 c) {
    if (!services.log) return;
    char text[64];
    u32 n = 0;
    while (tag[n] && n < 20) { text[n] = tag[n]; ++n; }
    const u32 values[3] = {a, b, c};
    for (u32 i = 0; i < 3; ++i) {
        text[n++] = ' ';
        for (u32 shift = 28;; shift -= 4) {
            text[n++] = "0123456789abcdef"[(values[i] >> shift) & 0xf];
            if (shift == 0) break;
        }
    }
    text[n] = 0;
    services.log(text);
}

alignas(32) u8 incoming[kInLength];
alignas(32) u8 outgoing[kOutLength];

u16 code(Led led) { return static_cast<u16>(led.value) | (led.pulse ? 0x100u : 0u); }

void reset() {
    page = 0;
    quantize = true;
    for (u32 t = 0; t < 8; ++t) pending[t] = kPendingNone;
    pending_target = 0;
    updates = 0;
    have_last_ticks = false;
    sent_valid = false;
    debug_input = 0;
    debug_fail = 0;
    last_read_status = 0;
}

void press(u32 track, u32 pattern, const MotionActions& actions) {
    if (!have_view || track >= 8 || pattern >= 16) return;
    if (pattern >= view.grid.counts[track]) {  // no such pattern: ignore the press
        log_line("lp ignore", track, pattern, view.grid.counts[track]);
        return;
    }
    if (view.grid.current[track] == pattern) {        // already playing: cancel a pending change
        pending[track] = kPendingNone;
        log_line("lp same", track, pattern, view.transport.ticks96);
        return;
    }
    if (quantize && view.transport.playing) {
        pending[track] = static_cast<u8>(pattern);
        pending_target = next_bar(view.transport.ticks96);
        log_line("lp pending", track, pattern, view.transport.ticks96);
        return;
    }
    pending[track] = kPendingNone;
    const bool ok = actions.launch_pattern(view, track, pattern);
    if (!ok) debug_fail = 30;
    log_line(ok ? "lp launch ok" : "lp launch no", track, pattern, view.grid.current[track]);
}

void drain(const MotionActions& actions, bool restart) {
    bool waiting = false;
    for (u32 t = 0; t < 8; ++t) if (pending[t] != kPendingNone) { waiting = true; break; }
    if (!waiting || !have_view) return;
    bool fire = !view.transport.playing || restart;
    if (!fire && view.transport.ticks96 >= pending_target) fire = true;
    if (!fire) return;
    for (u32 t = 0; t < 8; ++t) {
        if (pending[t] == kPendingNone) continue;
        const u32 pattern = pending[t];
        pending[t] = kPendingNone;
        const bool ok = actions.launch_pattern(view, t, pattern);
        if (!ok) debug_fail = 30;
        log_line(ok ? "lp drain ok" : "lp drain no", t, pattern, view.transport.ticks96);
    }
}

void control(u8 number, u8 value) {
    if (!value) return;  // release
    if (number == cc::up) page = 1;
    else if (number == cc::down) page = 0;
    else if (number == cc::user) quantize = !quantize;
}

void handle_packet(const u8* packet, const MotionActions& actions) {
    u8 kind, number, value;
    if (!decode_packet(packet, kind, number, value)) return;
    if (kind == 1) { control(number, value); return; }
    if (!value) return;  // note release
    u32 row, column;
    if (!pad_from_note(number, row, column)) return;
    debug_input = 30;
    log_line("lp press", column, page * 8 + row, number);
    press(column, page * 8 + row, actions);
}

void read_input(const MotionActions& actions) {
    const i32 result = services.transfer(device, kInEndpoint, kBulk, incoming, kInLength, kTimeoutMs);
    if (result <= 0) {
        const u32 status = static_cast<u32>(result);
        if (status != last_read_status) log_line("lp readstat", status, 0, 0);
        last_read_status = status;
        return;
    }
    const u32 bytes = static_cast<u32>(result);
    last_read_status = bytes;
    log_line("lp read", bytes, incoming[2], incoming[3]);
    for (u32 i = 0; i + 4 <= bytes; i += 4) handle_packet(incoming + i, actions);
}

// One OUT transfer at most: up to 16 four-byte packets, pads first then the
// top row. A pad or button is sent only when its state differs from the last.
void send_leds() {
    if (!have_view) return;
    if (!sent_valid) {
        for (u32 i = 0; i < kPads; ++i) sent_pads[i] = 0xffff;
        for (u32 i = 0; i < 8; ++i) sent_buttons[i] = 0xffff;
        sent_valid = true;
    }
    u32 length = 0, messages = 0;
    const bool playing = view.transport.playing;
    for (u32 row = 0; row < 8 && messages < 16; ++row) {
        for (u32 column = 0; column < 8 && messages < 16; ++column) {
            const u32 index = row * 8 + column;
            Led led = pad_led(view.grid, column, page * 8 + row, playing);
            if (index == 0 && debug_input) led = Led{3, false};       // white: press read
            if (index == 63 && debug_fail) led = Led{21, true};       // pulse: launch refused
            const u16 value = code(led);
            if (sent_pads[index] == value) continue;
            sent_pads[index] = value;
            led_packet(outgoing + length, pad_note(row, column), led);
            length += 4;
            ++messages;
        }
    }
    for (u32 i = 0; i < 8 && messages < 16; ++i) {
        const u8 number = static_cast<u8>(91 + i);
        u8 value = 0;
        if (number == cc::up || number == cc::down) value = kDimWhite;
        else if (number == cc::session) value = kGreen;
        else if (number == cc::user) value = quantize ? kGreen : kOff;
        if (sent_buttons[i] == value) continue;
        sent_buttons[i] = value;
        cc_led_packet(outgoing + length, number, value);
        length += 4;
        ++messages;
    }
    if (!length) return;
    services.transfer(device, kOutEndpoint, kBulk, outgoing, static_cast<u16>(length), kTimeoutMs);
}

// Two updates: open the MIDI interface, then send Programmer mode and brightness.
void init() {
    if (init_step == 0) {
        reset();
        i32 result = -1;
        if (services.set_interface) result = services.set_interface(device, kMidiInterface, 0);
        log_line("lp setif", static_cast<u32>(result), 0, 0);
        init_step = 1;
        return;
    }
    if (init_step == 1) {
        const u32 length = mode_packets(outgoing);
        const i32 result = services.transfer(device, kOutEndpoint, kBulk, outgoing,
                                            static_cast<u16>(length), kTimeoutMs);
        log_line("lp mode", static_cast<u32>(result), 0, 0);
        init_step = 2;
        ready = true;
    }
}

void context(const Context& c) {
    view = c;
    have_view = true;
}

void motion(const Motion&, const InputMonitor&, const MotionActions& actions) {
    if (!attached) return;
    if (!ready) { init(); return; }
    if (!have_view) return;
    bool restart = false;
    if (view.transport.playing) {
        if (have_last_ticks && view.transport.ticks96 < last_ticks &&
            last_ticks - view.transport.ticks96 > kBarTicks) restart = true;
        last_ticks = view.transport.ticks96;
        have_last_ticks = true;
    } else {
        have_last_ticks = false;
    }
    drain(actions, restart);
    if (debug_input) --debug_input;
    if (debug_fail) --debug_fail;
    ++updates;
    if (updates % kReadEvery == 0) {
        read_input(actions);
        return;
    }
    send_leds();
}

u32 probe(const usb::Services& offered, const usb::Device& d, u32 interface) {
    if (interface != 0 && interface != kMidiInterface) return 0;
    services = offered;
    device = d;
    attached = true;
    return 1;
}

void remove(const usb::Services&, const usb::Device&, u32) {
    attached = false;
    ready = false;
    init_step = 0;
    have_view = false;
}

const usb::Match matches[] = {
    {static_cast<u16>(usb::match::vendor | usb::match::product), kVendor, kProduct, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
};
const usb::Driver driver = {"launchpad", matches, probe, remove};

void host_ready(const usb::Registry& registry) {
    registry.add(driver);
}

}
extern constexpr Hooks hooks = Hooks().with_context(context).with_usb_host_ready(host_ready);
extern constexpr MotionHooks motion_hooks = {motion, nullptr};
}}}
