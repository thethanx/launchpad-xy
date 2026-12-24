// Launchpad session mode end to end: the driver's probe, the mode handshake and
// LED changes on both pattern pages, with a fake USB device standing in for the
// pad. Pad presses, mute toggles, arrow page changes and User settings mode are
// handled by the pattern_notes firmware capability; the extension only writes
// LEDs and never reads the IN endpoint.
#include "extension.cpp"
#include <cstdio>
#include <cstring>

#define CHECK(value) do { if (!(value)) return __LINE__; } while (false)
using namespace opxy;
using namespace opxy::extensions;
using namespace opxy::extensions::launchpad;

// The pattern_notes capability's page, mode, Keys state and settings hooks,
// stood in for by the host test.
static u32 fake_page, fake_bank, fake_mode, fake_track, fake_keys_track;
static bool fake_enabled = true;
static bool fake_keys_recording;
static u32 fake_key_state[8][8];
static u32 fake_active_pattern, fake_playing_bar, fake_send_mode;
static u32 fake_keys_corner = opxy::pattern_notes::kKeysCornerNone;
static u32 fake_keys_column8 = opxy::pattern_notes::kKeysColumn8None,
           fake_keys_fader = opxy::pattern_notes::kKeysColumn8None;
static bool fake_create_shift;
static u32 fake_length_hold;
static u32 fake_send_fader[16];
static u32 fake_bars[16][16];
static bool settings_poll_called, fake_reset_called;
static u32 fake_poll_us, fake_delete_view, fake_delete_hold;
namespace opxy { namespace pattern_notes {
u32 enabled() { return fake_enabled ? 1u : 0u; }
u32 page() { return fake_page; }
void set_page(u32 value) { if (value < 2) fake_page = value; }
u32 track_bank() { return fake_bank; }
void set_track_bank(u32 value) { if (value < 2) fake_bank = value; }
u32 mode() { return fake_mode; }
void set_mode(u32 value) { if (value < 5) fake_mode = value; }
u32 selected_track() { return fake_track; }
u32 keys_track() { return fake_keys_track; }
u32 keys_recording() { return fake_keys_recording ? 1u : 0u; }
u32 active_pattern() { return fake_active_pattern; }
u32 held_pattern() { return fake_active_pattern; }
u32 pattern_delete_view() { return fake_delete_view; }
u32 pattern_delete_hold() { return fake_delete_hold; }
u32 pattern_length_hold() { return fake_length_hold; }
u32 send_mode() { return fake_send_mode; }
u32 send_fader(u32 track) { return track < 16 ? fake_send_fader[track] : 0xffffffffu; }
u32 pattern_bars(u32 track, u32 pattern) {
    return track < 16 && pattern < 16 ? fake_bars[track][pattern] : 0;
}
u32 pattern_playing_bar(u32 track) { (void)track; return fake_playing_bar; }
u32 keys_corner() { return fake_keys_corner; }
u32 keys_column8() { return fake_keys_column8; }
u32 keys_column8_fader() { return fake_keys_fader; }
u32 pattern_create_shift() { return fake_create_shift ? 1u : 0u; }
u32 key_state(u32 column, u32 row_up) { return fake_key_state[column][row_up]; }
void key_states(u32* states) {
    for (u32 row_up = 0; row_up < 8; ++row_up)
        for (u32 column = 0; column < 8; ++column)
            states[row_up * 8 + column] = fake_key_state[column][row_up];
}
void settings_poll(u32 now_us) { settings_poll_called = true; fake_poll_us = now_us; }
void reset() { fake_reset_called = true; }
}}

namespace {
const u32 kMessages = 512;
u8 sent[kMessages][4];
u32 sent_count;
u32 out_transfers, in_transfers, interfaces;
u8 mode_bytes[24];
bool got_mode;
u32 fake_time_us;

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
        return -14;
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
void tick() {
    fake_time_us += 1000;
    const Motion sample = {0, 0, 0, fake_time_us, false};
    const InputMonitor monitor = {false, false, false};
    const MotionActions actions = {nullptr, nullptr};
    motion_hooks.motion(sample, monitor, actions);
}
void pump(u32 count = 8) { for (u32 i = 0; i < count; ++i) tick(); }
void clear_key_states() { std::memset(fake_key_state, 0, sizeof fake_key_state); }
void set_scene_states() {
    clear_key_states();
    fake_key_state[0][0] = 1 | opxy::pattern_notes::kLedSceneUsed |
                           opxy::pattern_notes::kLedSceneCurrent;
    fake_key_state[1][0] = 1 | opxy::pattern_notes::kLedSceneUsed;
}
}

int main() {
    CHECK(hooks.context && !hooks.queued_control && hooks.usb_host_ready && motion_hooks.motion);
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

    // Track 0 holds 16 patterns: patterns 1, 3, 9 and 10 have notes.
    // Track 1 holds 2 patterns: pattern 2 has notes, both are empty otherwise.
    Context c = {};
    c.recording = {1, 2, 0, 16 * 480, 0, 0, true, true};
    c.playing = true;
    c.grid.current[0] = 0;
    c.grid.current[1] = 1;
    c.grid.counts[0] = 16;
    c.grid.counts[1] = 2;
    c.grid.notes[0][0] = 1;
    c.grid.notes[0][2] = 1;
    c.grid.notes[0][8] = 1;
    c.grid.notes[0][9] = 1;
    c.grid.notes[1][1] = 1;
    // Track 2 plays a blank pattern; track 8 (bank 1) has a blank playing
    // current pattern and a second pattern with notes.
    c.grid.counts[2] = 1;
    c.grid.current[2] = 0;
    c.grid.counts[8] = 2;
    c.grid.current[8] = 0;
    c.grid.notes[8][1] = 1;
    c.grid.counts[15] = 2;
    c.grid.current[15] = 1;
    c.grid.notes[15][0] = 1;
    c.transport = {1200, 100, true};
    hooks.context(c);

    // A stale page, bank and mode at connect reset to page 0, bank 0 and
    // Pattern view.
    fake_page = 1;
    fake_bank = 1;
    fake_mode = opxy::pattern_notes::kModeKeys;
    fake_track = 7;  // no column in bank 1 (tracks 1 to 8) highlighted here
    // Two updates open the interface and send Programmer mode and brightness.
    pump();
    CHECK(fake_page == 0 && fake_bank == 0 && fake_mode == opxy::pattern_notes::kModePatterns);
    CHECK(interfaces == 1 && got_mode);
    CHECK(mode_bytes[0] == 0x04 && mode_bytes[1] == 0xf0 && mode_bytes[5] == 0x29);
    CHECK(mode_bytes[12] == 0x04 && mode_bytes[20] == 0x07 && mode_bytes[22] == 0x28 &&
          mode_bytes[23] == 0xf7);
    // Page 0 pad colours: the playing track 0 pattern 0 keeps its light blue
    // and pulses; empty existing patterns are dim white; patterns with notes
    // are light blue; missing pads are dark without Shift; track 1's playing
    // pattern 2 pulses blue.
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 37));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 1));
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(2, 1), 0)); // missing pad off without Shift
    CHECK(has_message(0x09, 0x90, pad_note(0, 1), 1));
    CHECK(has_message(0x09, 0x92, pad_note(1, 1), 37));
    CHECK(!has_message(0x09, 0x90, pad_note(1, 1), 37));
    // With Shift held only the next pattern pad is red; other missing pads are
    // off and existing empty patterns stay dim white.
    fake_create_shift = true;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(2, 1), 5));  // track 2 pattern 3 is next: red
    CHECK(has_message(0x09, 0x90, pad_note(3, 1), 0));  // track 2 pattern 4 is off
    CHECK(!has_message(0x09, 0x90, pad_note(3, 1), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 1), 5)); // empty existing stays dim white
    CHECK(!has_message(0x09, 0x90, pad_note(1, 0), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 0), 5)); // existing pattern not red
    fake_create_shift = false;
    pump(12);
    // Track 2 plays a blank pattern: its pad pulses dim white.
    CHECK(has_message(0x09, 0x92, pad_note(0, 2), 1));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 2), 1));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 2), 0));
    // Buttons: Session green; Keys dim; Up green and Down dim for page 0;
    // Left green and Right dim for tracks 1 to 8.
    CHECK(has_message(0x0b, 0xb0, cc::session, 21));
    CHECK(has_message(0x0b, 0xb0, cc::scene, 1));
    CHECK(has_message(0x0b, 0xb0, cc::keys, 1));
    CHECK(has_message(0x0b, 0xb0, cc::up, 21));
    CHECK(has_message(0x0b, 0xb0, cc::down, 1));
    CHECK(has_message(0x0b, 0xb0, cc::left, 21));
    CHECK(has_message(0x0b, 0xb0, cc::right, 1));
    CHECK(has_message(0x0b, 0xb0, cc::user, 1));
    // In Pattern view the top four track-column buttons show the active
    // pattern's length (off when there is no active pattern); send 1 is light
    // pink, send 2 light blue, the mixer button amber (seventh), scene save
    // purple, and the Shift pad red.
    CHECK(has_message(0x0b, 0xb0, 89, 0));
    CHECK(has_message(0x0b, 0xb0, 79, 0));
    CHECK(has_message(0x0b, 0xb0, 69, 0));
    CHECK(has_message(0x0b, 0xb0, 59, 0));
    CHECK(has_message(0x0b, 0xb0, 49, 56));
    CHECK(has_message(0x0b, 0xb0, 39, 37));
    CHECK(has_message(0x0b, 0xb0, 29, 9));
    CHECK(has_message(0x0b, 0xb0, 19, 5));

    // The selected track's column is highlighted in Pattern view: its playing
    // pattern pulses light blue-green (33), other pattern pads with notes are
    // dim light blue-green (35), and empty, create and other-track pads keep
    // their normal colours.
    sent_count = 0;
    fake_track = 0;
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 33));  // track 1 pattern 1 playing
    CHECK(!has_message(0x09, 0x90, pad_note(0, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 35));  // track 1 pattern 3 dim
    CHECK(!has_message(0x09, 0x90, pad_note(2, 0), 37));
    CHECK(!has_message(0x09, 0x90, pad_note(1, 0), 35)); // empty stays dim white
    CHECK(!has_message(0x09, 0x90, pad_note(1, 0), 0));
    CHECK(!has_message(0x09, 0x90, pad_note(2, 1), 35)); // missing pad stays off
    CHECK(!has_message(0x09, 0x92, pad_note(1, 1), 33)); // track 2 unchanged
    CHECK(!has_message(0x09, 0x92, pad_note(0, 2), 33)); // track 3 empty playing unchanged
    // Switching the selected track moves the highlight to that column.
    sent_count = 0;
    fake_track = 1;
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 37));  // track 1 normal again
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 37));
    CHECK(has_message(0x09, 0x92, pad_note(1, 1), 33));  // track 2 playing pattern
    CHECK(!has_message(0x09, 0x90, pad_note(1, 1), 37));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 1), 35)); // track 2 empty pattern stays dim white
    CHECK(!has_message(0x09, 0x90, pad_note(0, 1), 0));
    CHECK(!has_message(0x09, 0x90, pad_note(2, 1), 35)); // track 2 missing pad stays off
    // A selected track outside the displayed bank highlights nothing.
    sent_count = 0;
    fake_track = 8;
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(1, 1), 37));
    CHECK(!has_message(0x09, 0x92, pad_note(1, 1), 33));
    // An empty playing pattern on the selected track pulses light blue-green.
    sent_count = 0;
    fake_track = 2;
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(0, 2), 33));
    CHECK(!has_message(0x09, 0x92, pad_note(0, 2), 1));
    sent_count = 0;
    fake_track = 7;
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(0, 2), 1));   // back to dim white
    sent_count = 0;

    // The active pattern always shows its length without holding a pad: three
    // white bars, and bar 2 pulses light blue because it plays now.
    sent_count = 0;
    fake_active_pattern = 1;  // track 1 pattern 1
    fake_bars[0][0] = 3;
    fake_playing_bar = 2;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 89, 3));
    CHECK(has_message(0x0b, 0xb2, 79, 37));
    CHECK(!has_message(0x0b, 0xb0, 79, 3));
    CHECK(has_message(0x0b, 0xb0, 69, 3));
    CHECK(!has_message(0x0b, 0xb0, 59, 3));  // bar 4 stays dark
    // A one-bar active pattern shows only the top button, pulsing on bar 1.
    sent_count = 0;
    fake_bars[0][0] = 1;
    fake_playing_bar = 1;
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 89, 37));
    CHECK(!has_message(0x0b, 0xb0, 89, 3));
    CHECK(has_message(0x0b, 0xb0, 79, 0));
    CHECK(has_message(0x0b, 0xb0, 69, 0));
    // Moving the active pattern to another track/pattern updates the bars.
    sent_count = 0;
    fake_active_pattern = 18;  // track 2 pattern 2 (index 1)
    fake_bars[1][1] = 3;
    fake_playing_bar = 2;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 89, 3));
    CHECK(has_message(0x0b, 0xb2, 79, 37));
    CHECK(has_message(0x0b, 0xb0, 69, 3));
    // Playing bars 5 to 8 turns the four length pads pink: bars outside the
    // pattern length are dark, and the playing bar pulses pink.
    sent_count = 0;
    fake_bars[1][1] = 8;
    fake_playing_bar = 6;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 89, 82));
    CHECK(has_message(0x0b, 0xb2, 79, 82));
    CHECK(has_message(0x0b, 0xb0, 69, 82));
    CHECK(has_message(0x0b, 0xb0, 59, 82));
    CHECK(!has_message(0x0b, 0xb0, 89, 3));
    CHECK(!has_message(0x0b, 0xb0, 79, 3));
    sent_count = 0;
    fake_bars[1][1] = 6;
    fake_playing_bar = 5;
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 89, 82));  // bar 5 plays pink
    CHECK(has_message(0x0b, 0xb0, 79, 82));  // bar 6 pink
    CHECK(has_message(0x0b, 0xb0, 69, 0));   // bars 7 and 8 dark
    CHECK(has_message(0x0b, 0xb0, 59, 0));
    // First tap on a bar arms the target: every bar pad is dark except the
    // target pad, which pulses red, so the pending state does not look like
    // the playing bar display.
    sent_count = 0;
    fake_bars[0][0] = 2;
    fake_playing_bar = 1;
    fake_length_hold = 2;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 89, 0));   // bar 1 was lit; now dark
    CHECK(has_message(0x0b, 0xb2, 79, 5));   // armed bar 2 pulses red
    CHECK(!has_message(0x0b, 0xb0, 79, 5));
    CHECK(!has_message(0x0b, 0xb2, 69, 5));  // bars 3 and 4 stay dark
    CHECK(!has_message(0x0b, 0xb2, 59, 5));
    CHECK(!has_message(0x0b, 0xb0, 89, 3));
    // Another first tap replaces the armed target.
    sent_count = 0;
    fake_bars[0][0] = 1;
    fake_length_hold = 3;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 79, 0));
    CHECK(has_message(0x0b, 0xb2, 69, 5));   // armed bar 3 pulses red
    CHECK(!has_message(0x0b, 0xb0, 69, 5));
    CHECK(!has_message(0x0b, 0xb0, 89, 3));
    CHECK(!has_message(0x0b, 0xb0, 59, 3));
    // Shift held at the first tap arms bars 5 to 8: only the target pad is
    // lit, pulsing red, and the other bars are dark.
    sent_count = 0;
    fake_bars[0][0] = 2;
    fake_playing_bar = 1;
    fake_length_hold = 2 | 0x10;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 69, 0));   // bar 3 was armed; now dark
    CHECK(has_message(0x0b, 0xb2, 79, 5));   // armed bar 6 (bar 2 high), pulsing red
    CHECK(!has_message(0x0b, 0xb0, 79, 5));
    CHECK(!has_message(0x0b, 0xb0, 89, 82));
    CHECK(!has_message(0x0b, 0xb2, 89, 5));
    CHECK(!has_message(0x0b, 0xb2, 59, 5));
    sent_count = 0;
    fake_length_hold = 0;
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 89, 37));  // back to the normal playing bar
    sent_count = 0;
    fake_active_pattern = 1;
    fake_bars[0][0] = 1;
    fake_playing_bar = 1;
    pump(12);

    // A muted track turns its whole grid column red, including empty,
    // missing and create pads; the current playing pattern pulses red.
    sent_count = 0;
    c.grid.muted[0] = 1;
    c.grid.muted[1] = 1;
    hooks.context(c);
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 0), 5));
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 5));
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 5));
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(2, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(2, 1), 5));  // create pad red
    CHECK(has_message(0x09, 0x90, pad_note(3, 1), 5));  // missing pad red
    CHECK(has_message(0x09, 0x90, pad_note(0, 1), 5));  // empty pad red
    CHECK(!has_message(0x09, 0x90, pad_note(2, 0), 9)); // not amber
    // Unmuting returns the current pad to pulsing blue, note patterns to solid
    // blue, empty patterns to dim white and missing pads to off.
    sent_count = 0;
    c.grid.muted[0] = 0;
    c.grid.muted[1] = 0;
    hooks.context(c);
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 37));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 1));
    CHECK(has_message(0x09, 0x90, pad_note(2, 1), 0));
    CHECK(!has_message(0x09, 0x92, pad_note(0, 0), 5));

    // Pattern delete view: existing patterns with notes are red, existing empty
    // patterns amber, and missing/create pads dark.
    sent_count = 0;
    fake_delete_view = 1;
    hooks.context(c);
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 5));   // track 1 pattern 1 has notes
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 9));   // track 1 pattern 2 empty
    CHECK(has_message(0x09, 0x90, pad_note(1, 1), 5));   // track 2 pattern 2 has notes
    CHECK(has_message(0x09, 0x90, pad_note(0, 1), 9));   // track 2 pattern 1 empty
    CHECK(!has_message(0x09, 0x90, pad_note(2, 1), 5));  // track 2 missing pad stays dark
    CHECK(!has_message(0x09, 0x90, pad_note(2, 1), 9));
    // The pad that passed the 0.4 s delete hold pulses; other pattern pads stay
    // steady.
    sent_count = 0;
    fake_delete_hold = 1;  // track 1 pattern 1
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 0), 5));
    CHECK(!has_message(0x09, 0x92, pad_note(1, 0), 9));  // other pad stays steady
    fake_delete_hold = 0;
    sent_count = 0;
    pump(12);
    fake_delete_view = 0;
    sent_count = 0;
    pump(12);

    // Holding send 1 turns every track column into an 8-step fader: pads
    // below the level are dim white, the current level is light pink, and
    // above it is off. Send 2 uses light blue and the mixer faders use light blue.
    sent_count = 0;
    fake_send_mode = opxy::pattern_notes::kSendModeFx1;
    fake_send_fader[0] = 4;
    fake_send_fader[1] = 0;
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 49, 56));  // active send 1 pulses light pink
    CHECK(!has_message(0x0b, 0xb0, 49, 56));
    CHECK(!has_message(0x0b, 0xb2, 39, 37)); // send 2 does not pulse
    CHECK(!has_message(0x0b, 0xb2, 29, 9));  // mixer does not pulse
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 0));   // row 7 above marker 4
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 0));   // row 5 above marker 4
    CHECK(has_message(0x09, 0x90, pad_note(3, 0), 56));  // row 4 marker: send 1 light pink
    CHECK(!has_message(0x09, 0x90, pad_note(4, 0), 0));  // row 3 below marker stays dim white
    CHECK(!has_message(0x09, 0x90, pad_note(7, 0), 0));  // row 0 below marker stays dim white
    CHECK(has_message(0x09, 0x90, pad_note(7, 1), 56));  // track 2 at 0: bottom marker
    // Send 2 marks the top row at full level in its own light blue colour.
    sent_count = 0;
    fake_send_mode = opxy::pattern_notes::kSendModeFx2;
    fake_send_fader[0] = 7;
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 39, 37));  // active send 2 pulses light blue
    CHECK(!has_message(0x0b, 0xb0, 39, 37));
    CHECK(has_message(0x0b, 0xb0, 49, 56));  // send 1 is steady again
    CHECK(!has_message(0x0b, 0xb2, 29, 9));  // mixer does not pulse
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 37));
    CHECK(!has_message(0x09, 0x90, pad_note(1, 0), 0));  // row 1 below marker stays dim white
    // Holding the amber mixer button turns every track column into a volume
    // fader: the bottom row is dim red when unmuted and bright red when muted.
    // Row 5 is the third row from the top (0 dB) and row 1 is -60 dB.
    sent_count = 0;
    c.grid.muted[1] = 1;
    hooks.context(c);
    fake_send_mode = opxy::pattern_notes::kSendModeVolume;
    fake_send_fader[0] = 5;
    fake_send_fader[1] = 1;
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 29, 9));   // active mixer pulses amber
    CHECK(!has_message(0x0b, 0xb0, 29, 9));
    CHECK(has_message(0x0b, 0xb0, 39, 37));  // send 2 is steady again
    CHECK(!has_message(0x0b, 0xb2, 49, 56)); // send 1 does not pulse
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 0));   // row 7 above marker 5
    CHECK(!has_message(0x09, 0x90, pad_note(1, 0), 37)); // row 6 above marker 5 is off
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 7));   // unmuted: dim red mute pad
    CHECK(has_message(0x09, 0x90, pad_note(6, 1), 37));  // track 2 marker at -60 dB
    CHECK(has_message(0x09, 0x90, pad_note(7, 1), 5));   // muted: bright red mute pad
    // Releasing the mixer returns to the pattern pads.
    sent_count = 0;
    c.grid.muted[1] = 0;
    hooks.context(c);
    fake_send_mode = opxy::pattern_notes::kSendModeOff;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 29, 9));   // mixer steady again
    CHECK(!has_message(0x0b, 0xb2, 49, 56)); // no fader active: no pulse
    CHECK(!has_message(0x0b, 0xb2, 39, 37));
    CHECK(!has_message(0x0b, 0xb2, 29, 9));
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 37));  // track 1 pattern 1 playing
    sent_count = 0;

    // Scene mode (Drums button, purple): all 64 pads are scenes. The used
    // current scene is green, other used scenes purple, unused scenes dark;
    // the track column is dark.
    set_scene_states();
    sent_count = 0;
    fake_mode = opxy::pattern_notes::kModeScenes;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 21));
    CHECK(has_message(0x09, 0x90, pad_note(7, 1), 49));
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 0));   // unused scene dark
    CHECK(has_message(0x0b, 0xb0, cc::scene, 21));       // green scene button
    CHECK(has_message(0x0b, 0xb0, cc::session, 1));
    CHECK(has_message(0x0b, 0xb0, 89, 0));              // track column dark
    CHECK(has_message(0x0b, 0xb0, 19, 0));
    // A queued scene pad pulses: purple when not current, green when current.
    clear_key_states();
    fake_key_state[0][0] = 1 | opxy::pattern_notes::kLedSceneUsed |
                           opxy::pattern_notes::kLedSceneCurrent;
    fake_key_state[1][0] = 1 | opxy::pattern_notes::kLedSceneUsed |
                           opxy::pattern_notes::kLedSceneQueued;
    fake_key_state[2][0] = 1 | opxy::pattern_notes::kLedSceneCurrent |
                           opxy::pattern_notes::kLedSceneQueued;
    sent_count = 0;
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(7, 1), 49));
    CHECK(!has_message(0x09, 0x90, pad_note(7, 1), 49));
    CHECK(has_message(0x09, 0x92, pad_note(7, 2), 21));
    CHECK(!has_message(0x09, 0x90, pad_note(7, 2), 21));
    set_scene_states();
    sent_count = 0;
    pump(12);
    // Scene delete view: every used scene is red and pulsing.
    sent_count = 0;
    clear_key_states();
    fake_key_state[0][0] = 1 | opxy::pattern_notes::kLedSceneUsed |
                           opxy::pattern_notes::kLedSceneDelete;
    fake_key_state[1][0] = 1 | opxy::pattern_notes::kLedSceneUsed |
                           opxy::pattern_notes::kLedSceneDelete |
                           opxy::pattern_notes::kLedSceneCurrent;
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(7, 0), 5));
    CHECK(has_message(0x09, 0x92, pad_note(7, 1), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(7, 0), 49));
    sent_count = 0;
    fake_mode = opxy::pattern_notes::kModePatterns;
    pump(12);
    sent_count = 0;

    // A queued pattern keeps its notes colour and pulses; while playing the
    // current pattern also pulses its colour.
    sent_count = 0;
    c.grid.queued[0] = 3;  // pattern 3 (index 2) is queued on track 0
    hooks.context(c);
    pump(8);
    CHECK(has_message(0x09, 0x92, pad_note(2, 0), 37));
    CHECK(!has_message(0x09, 0x90, pad_note(2, 0), 37));
    CHECK(sent_count == 1);
    sent_count = 0;
    c.grid.queued[0] = 0;
    hooks.context(c);
    pump(8);
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 37));
    CHECK(sent_count == 1);
    sent_count = 0;

    // Motion polls the pattern_notes capability every update for settings
    // changes and popups.
    settings_poll_called = false;
    pump(1);
    CHECK(settings_poll_called && fake_poll_us != 0);

    // The extension never reads input: stock's MIDI path owns it.
    pump(16);
    CHECK(in_transfers == 0);

    // A steady view sends nothing more.
    const u32 before = sent_count;
    pump(4);
    CHECK(sent_count == before);

    // The pattern_notes capability moves to page 1 (patterns 9 to 16) on the
    // Down arrow. The changed pads and arrow LEDs are sent on the next updates.
    sent_count = 0;
    fake_page = 1;
    pump(8);
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 37));   // pattern 9 has notes
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 37));   // pattern 10 has notes
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 1));    // pattern 11 is empty: dim white
    CHECK(!has_message(0x09, 0x90, pad_note(0, 0), 21));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 1), 37));  // track 1 lacks pattern 9: stays dark
    CHECK(has_message(0x09, 0x90, pad_note(1, 1), 0));    // nor pattern 10
    CHECK(has_message(0x0b, 0xb0, cc::up, 1));
    CHECK(has_message(0x0b, 0xb0, cc::down, 21));

    // Track bank 1 (tracks 9 to 16): pads with notes are purple, a blank
    // playing current pattern pulses dim white, the create pad is dim white,
    // and Left/Right show the active bank.
    sent_count = 0;
    fake_page = 0;
    fake_bank = 1;
    pump(12);
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 1));    // track 8 blank playing
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 49));   // track 8 pattern 2 has notes: purple
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 0));    // missing pad off without Shift
    CHECK(!has_message(0x09, 0x90, pad_note(1, 0), 37));  // not light blue on bank 1
    CHECK(has_message(0x09, 0x90, pad_note(0, 7), 49));   // track 16 pattern 1 has notes: purple
    CHECK(has_message(0x0b, 0xb0, cc::left, 1));
    CHECK(has_message(0x0b, 0xb0, cc::right, 21));
    sent_count = 0;
    fake_bank = 0;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 37));   // track 1 pattern 3 light blue again
    CHECK(has_message(0x0b, 0xb0, cc::left, 21));
    CHECK(has_message(0x0b, 0xb0, cc::right, 1));

    // Performance mode: percussion punch-in pads are red and melodic ones are
    // amber (pulsing while held), others dark, and the Session button is amber.
    sent_count = 0;
    clear_key_states();
    fake_key_state[0][2] = 1 | 16 | opxy::pattern_notes::kLedPerformancePercussion;
    fake_key_state[1][2] = 1 | 16 | opxy::pattern_notes::kLedPerformancePercussion | 4;
    fake_key_state[4][2] = 1 | 16;  // melodic punch-in pad: amber
    fake_key_state[0][5] = 1 | opxy::pattern_notes::kLedPerformanceTape;
    fake_key_state[1][5] = 1 | opxy::pattern_notes::kLedPerformanceTape | 4;
    fake_key_state[0][6] = 1 | opxy::pattern_notes::kLedPerformanceSendLow;
    fake_key_state[7][7] = 1 | opxy::pattern_notes::kLedPerformanceSendHigh;
    fake_mode = opxy::pattern_notes::kModePerformance;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(5, 0), 5));
    CHECK(has_message(0x09, 0x92, pad_note(5, 1), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(5, 0), 9));
    CHECK(has_message(0x09, 0x90, pad_note(5, 4), 9));  // melodic punch-in FX amber
    CHECK(!has_message(0x09, 0x90, pad_note(4, 0), 9));
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 49));  // tape key: purple
    CHECK(has_message(0x09, 0x92, pad_note(2, 1), 49)); // held tape key pulses
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 21)); // send 40% row: green
    CHECK(has_message(0x09, 0x90, pad_note(0, 7), 37)); // send 80% row: light blue
    CHECK(has_message(0x0b, 0xb0, cc::session, 9));
    CHECK(has_message(0x0b, 0xb0, 89, 0));
    sent_count = 0;
    fake_mode = opxy::pattern_notes::kModePatterns;
    pump(12);
    sent_count = 0;

    // Keys mode: root pads light blue, other pads white, active instrument
    // notes green (red while recording), chromatic notes outside the Brain
    // scale off, drum pads light blue, punch-in FX pads amber (pulsing while
    // held), others off; Keys button green, Session dim, arrows show the
    // current top-corner page colour.
    sent_count = 0;
    clear_key_states();
    fake_mode = opxy::pattern_notes::kModeKeys;
    fake_track = 3;  // XY selected track 4: Keys view follows it
    fake_keys_track = 3;
    fake_keys_corner = opxy::pattern_notes::kKeysCornerArp;
    fake_bars[3][0] = 3;  // active track 4 current pattern has 3 bars
    fake_playing_bar = 2;
    fake_key_state[0][0] = 3;  // bottom-left: in range + root
    fake_key_state[1][0] = 1;  // next pad: in range + white
    fake_key_state[2][0] = 5;  // next pad: held + white
    fake_key_state[0][5] = 1 | opxy::pattern_notes::kLedOutOfScale;  // chromatic note outside Brain scale
    fake_key_state[0][2] = 3 | 256;  // active root note: green normally
    fake_key_state[1][2] = 1 | 256;  // active other note: green normally
    fake_key_state[1][1] = 9;  // drum pad: in range + drum
    fake_key_state[2][1] = 41;  // muted drum pad: in range + drum + muted
    fake_key_state[0][1] = 9 | 256;  // active drum pad: white
    fake_key_state[3][1] = 41 | 256;  // muted active drum pad stays red
    fake_key_state[0][7] = 1 | 2 | opxy::pattern_notes::kLedArpToggle;  // arp on purple
    fake_key_state[0][6] = 1 | 2 | opxy::pattern_notes::kLedArpToggle;  // hold active purple
    fake_key_state[1][6] = 1 | 2 | opxy::pattern_notes::kLedArpOption;  // rate down active purple
    fake_key_state[1][7] = 1 | 2 | opxy::pattern_notes::kLedArpOption;  // rate up active purple
    fake_key_state[2][7] = 1 | opxy::pattern_notes::kLedArpOption;       // type up off dim white
    fake_key_state[6][3] = 1 | opxy::pattern_notes::kLedClear;  // Clear notes dim amber
    fake_key_state[6][2] = 1 | opxy::pattern_notes::kLedClear | 4;  // armed Clear parameters pulses dim amber
    fake_key_state[6][4] = 1 | opxy::pattern_notes::kLedUndo | 2;  // Undo available red
    fake_key_state[6][0] = 1 | opxy::pattern_notes::kLedPitchBendDown | 4;  // held velocity down
    fake_key_state[6][1] = 1 | opxy::pattern_notes::kLedPitchBendUp;  // velocity up
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 37));  // root is light blue
    CHECK(!has_message(0x09, 0x90, pad_note(7, 0), 21));
    CHECK(has_message(0x09, 0x90, pad_note(7, 1), 3));
    CHECK(has_message(0x09, 0x90, pad_note(7, 2), 3));
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 0));  // out-of-scale note is off
    CHECK(!has_message(0x09, 0x90, pad_note(2, 0), 1));
    CHECK(!has_message(0x09, 0x90, pad_note(2, 0), 3));
    CHECK(has_message(0x09, 0x90, pad_note(5, 0), 21));  // active root note is green
    CHECK(!has_message(0x09, 0x90, pad_note(5, 0), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(5, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(5, 1), 21));  // active note is green
    CHECK(!has_message(0x09, 0x90, pad_note(5, 1), 5));
    CHECK(!has_message(0x09, 0x90, pad_note(5, 1), 3));
    CHECK(has_message(0x09, 0x90, pad_note(6, 1), 37));
    CHECK(has_message(0x09, 0x90, pad_note(6, 2), 5));   // muted drum pad is red
    CHECK(!has_message(0x09, 0x90, pad_note(6, 2), 37));
    CHECK(has_message(0x09, 0x90, pad_note(6, 0), 3));   // active drum pad flashes white
    CHECK(!has_message(0x09, 0x90, pad_note(6, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(6, 3), 5));   // muted active drum pad stays red
    CHECK(has_message(0x09, 0x90, pad_note(4, 6), 10));  // Clear notes is dim amber
    CHECK(has_message(0x09, 0x92, pad_note(5, 6), 10));  // armed Clear parameters pulses dim amber
    CHECK(has_message(0x09, 0x90, pad_note(3, 6), 5));   // Undo available is red
    CHECK(has_message(0x09, 0x90, pad_note(6, 6), 21));  // velocity up green
    CHECK(has_message(0x09, 0x92, pad_note(7, 6), 21));  // held velocity down pulses green
    CHECK(!has_message(0x09, 0x90, pad_note(7, 6), 21));
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 49));  // arp toggle on purple
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 49));  // hold active purple
    CHECK(has_message(0x09, 0x90, pad_note(1, 1), 49));  // active rate down purple
    CHECK(has_message(0x09, 0x90, pad_note(0, 1), 49));  // active rate up purple
    CHECK(has_message(0x09, 0x90, pad_note(0, 2), 1));   // inactive type up dim white
    CHECK(has_message(0x09, 0x92, pad_note(7, 6), 21)); // held bend down pulses green
    CHECK(!has_message(0x09, 0x90, pad_note(7, 6), 21));
    CHECK(has_message(0x09, 0x90, pad_note(6, 6), 21)); // bend up green
    CHECK(has_message(0x0b, 0xb0, cc::keys, 21));
    CHECK(has_message(0x0b, 0xb0, cc::session, 1));
    CHECK(has_message(0x0b, 0xb0, cc::up, 0));
    CHECK(has_message(0x0b, 0xb0, cc::down, 0));
    CHECK(has_message(0x0b, 0xb0, cc::left, 49));  // arp page arrows purple
    CHECK(has_message(0x0b, 0xb0, cc::right, 49));
    // In Keys mode the right column keeps the Pattern view track-column
    // controls for the active XY track: bars 1 to 3, with bar 2 pulsing light
    // blue, then FX I, FX II, mixer and Shift. No button shows track selection.
    CHECK(has_message(0x0b, 0xb0, 89, 3));   // bar 1 white
    CHECK(has_message(0x0b, 0xb2, 79, 37));  // active bar 2 pulses light blue
    CHECK(has_message(0x0b, 0xb0, 69, 3));   // bar 3 white
    CHECK(!has_message(0x0b, 0xb0, 59, 3));  // bar 4 off
    const auto keys_mode = opxy::pattern_notes::kModeKeys;
    CHECK(track_column_led(3, keys_mode, 3, 2).value == kOff);
    CHECK(track_column_led(4, keys_mode, 3, 2).value == kLightPink);
    CHECK(track_column_led(5, keys_mode, 3, 2).value == kLightBlue);
    CHECK(track_column_led(6, keys_mode, 3, 2).value == kAmber);
    CHECK(track_column_led(7, keys_mode, 3, 2).value == kRed);
    // In Keys expanded view and loopview there is no column 8 fader view:
    // Send 1, Send 2 and Mixer are dark, while bars and Shift stay active.
    CHECK(track_column_led(0, keys_mode, 3, 2, 0, false).value == kWhite);
    CHECK(track_column_led(4, keys_mode, 3, 2, 0, false).value == kOff);
    CHECK(track_column_led(5, keys_mode, 3, 2, 0, false).value == kOff);
    CHECK(track_column_led(6, keys_mode, 3, 2, 0, false).value == kOff);
    CHECK(track_column_led(7, keys_mode, 3, 2, 0, false).value == kRed);
    // The send or mixer button pulses in its colour while its fader is active.
    CHECK(track_column_led(4, keys_mode, 3, 2, 0, true,
                           opxy::pattern_notes::kSendModeFx1).pulse);
    CHECK(!track_column_led(4, keys_mode, 3, 2, 0, true,
                            opxy::pattern_notes::kSendModeFx2).pulse);
    CHECK(track_column_led(5, keys_mode, 3, 2, 0, true,
                           opxy::pattern_notes::kSendModeFx2).pulse);
    CHECK(track_column_led(6, keys_mode, 3, 2, 0, true,
                           opxy::pattern_notes::kSendModeVolume).pulse);
    CHECK(track_column_led(4, opxy::pattern_notes::kModePatterns, 3, 2, 0, true,
                           opxy::pattern_notes::kSendModeFx1).pulse);
    CHECK(track_column_led(5, opxy::pattern_notes::kModePatterns, 3, 2, 0, true,
                           opxy::pattern_notes::kSendModeFx2).pulse);
    CHECK(track_column_led(6, opxy::pattern_notes::kModePatterns, 3, 2, 0, true,
                           opxy::pattern_notes::kSendModeVolume).pulse);
    // Expanded view has no fader view: the send button stays off and steady.
    CHECK(track_column_led(4, keys_mode, 3, 2, 0, false,
                           opxy::pattern_notes::kSendModeFx1).value == kOff);
    CHECK(!track_column_led(4, keys_mode, 3, 2, 0, false,
                            opxy::pattern_notes::kSendModeFx1).pulse);
    // Armed length targets: only the target pad is lit, red and pulsing;
    // every other bar pad is dark, for bars 1 to 4 and bars 5 to 8 alike.
    CHECK(track_column_led(0, opxy::pattern_notes::kModePatterns, 1, 0, 2).value == kOff);
    CHECK(track_column_led(1, opxy::pattern_notes::kModePatterns, 1, 0, 2).value == kRed);
    CHECK(track_column_led(1, opxy::pattern_notes::kModePatterns, 1, 0, 2).pulse);
    CHECK(track_column_led(2, opxy::pattern_notes::kModePatterns, 1, 0, 2).value == kOff);
    CHECK(track_column_led(0, opxy::pattern_notes::kModePatterns, 1, 0, 2 | 0x10).value == kOff);
    CHECK(track_column_led(1, opxy::pattern_notes::kModePatterns, 1, 0, 2 | 0x10).value == kRed);
    CHECK(track_column_led(1, opxy::pattern_notes::kModePatterns, 1, 0, 2 | 0x10).pulse);
    CHECK(track_column_led(2, opxy::pattern_notes::kModePatterns, 1, 0, 2 | 0x10).value == kOff);
    CHECK(!has_message(0x0b, 0xb0, 89, 21));
    CHECK(!has_message(0x0b, 0xb0, 79, 1));
    // While recording, actively playing instrument notes turn red.
    sent_count = 0;
    fake_keys_recording = true;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(5, 0), 5));   // active root note red
    CHECK(has_message(0x09, 0x90, pad_note(5, 1), 5));   // active note red
    CHECK(!has_message(0x09, 0x90, pad_note(5, 0), 21));
    sent_count = 0;
    fake_keys_recording = false;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(5, 0), 21));
    CHECK(has_message(0x09, 0x90, pad_note(5, 1), 21));
    // Following the XY active track moves the right-column bars to that track's
    // current pattern; the right column still shows the fixed controls.
    sent_count = 0;
    fake_track = 2;
    fake_keys_track = 2;
    fake_bars[2][0] = 2;
    fake_playing_bar = 0;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 79, 3));   // bar 2 white
    CHECK(has_message(0x0b, 0xb0, 69, 0));   // bar 3 off
    CHECK(track_column_led(0, keys_mode, 2, 0).value == kWhite);
    CHECK(track_column_led(1, keys_mode, 2, 0).value == kWhite);
    CHECK(track_column_led(2, keys_mode, 2, 0).value == kOff);
    CHECK(track_column_led(4, keys_mode, 2, 0).value == kLightPink);
    CHECK(!has_message(0x0b, 0xb0, 69, 21));
    CHECK(!has_message(0x0b, 0xb0, 79, 1));

    // Keys column 8 views: volume, FX I and FX II faders use the same lit-range
    // look as the Pattern view faders; the volume bottom row is the mute pad.
    // Pattern pages use the pattern pad colours for the Keys track.
    fake_enabled = true;
    fake_mode = opxy::pattern_notes::kModeKeys;
    fake_track = 0;
    fake_keys_track = 0;
    fake_playing_bar = 0;
    fake_page = 0;
    fake_bank = 0;
    fake_playing_bar = 0;
    clear_key_states();
    sent_count = 0;
    fake_key_state[7][7] = 1;  // ignored while a column 8 view overrides it
    fake_key_state[7][0] = 1;  // normal bottom-right Keys pad restored later
    fake_keys_corner = opxy::pattern_notes::kKeysCornerArp;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Velocity;
    fake_keys_fader = 4;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(3, 7), 33));  // velocity marker light blue-green
    CHECK(has_message(0x09, 0x90, pad_note(6, 7), 1));   // below marker dim white
    CHECK(has_message(0x09, 0x90, pad_note(7, 7), 1));   // below marker dim white
    CHECK(!has_message(0x09, 0x90, pad_note(7, 7), 7));  // velocity has no mute pad
    sent_count = 0;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Volume;
    fake_keys_fader = 5;
    c.grid.muted[0] = 0;
    hooks.context(c);
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 29, 9));   // active mixer pulses amber
    CHECK(!has_message(0x0b, 0xb0, 29, 9));
    CHECK(!has_message(0x0b, 0xb2, 39, 37));
    CHECK(!has_message(0x0b, 0xb2, 49, 56));
    CHECK(!has_message(0x09, 0x90, pad_note(0, 7), 3));  // row_up 7 above marker: off, not white
    CHECK(has_message(0x09, 0x90, pad_note(2, 7), 37));  // volume marker light blue
    CHECK(has_message(0x09, 0x90, pad_note(3, 7), 1));   // below marker dim white
    CHECK(has_message(0x09, 0x90, pad_note(7, 7), 7));   // mute pad dim red
    sent_count = 0;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Send1;
    fake_keys_fader = 4;
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 49, 56));  // active send 1 pulses light pink
    CHECK(!has_message(0x0b, 0xb0, 49, 56));
    CHECK(has_message(0x0b, 0xb0, 29, 9));   // mixer steady again
    CHECK(!has_message(0x0b, 0xb2, 39, 37)); // send 2 does not pulse
    CHECK(!has_message(0x09, 0x90, pad_note(1, 7), 56)); // above marker stays off
    CHECK(!has_message(0x09, 0x90, pad_note(1, 7), 1));
    CHECK(has_message(0x09, 0x90, pad_note(3, 7), 56));  // FX I marker light pink
    CHECK(has_message(0x09, 0x90, pad_note(7, 7), 1));   // send bottom row dim white
    sent_count = 0;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Send2;
    fake_keys_fader = 7;
    pump(12);
    CHECK(has_message(0x0b, 0xb2, 39, 37));  // active send 2 pulses light blue
    CHECK(!has_message(0x0b, 0xb0, 39, 37));
    CHECK(has_message(0x0b, 0xb0, 49, 56));  // send 1 is steady again
    CHECK(!has_message(0x0b, 0xb2, 29, 9));  // mixer does not pulse
    CHECK(has_message(0x09, 0x90, pad_note(0, 7), 37));  // FX II marker top light blue
    CHECK(has_message(0x09, 0x90, pad_note(1, 7), 1));   // row below lit dim white
    CHECK(!has_message(0x09, 0x90, pad_note(7, 7), 7));  // not a mute pad
    sent_count = 0;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Patterns1;
    fake_bars[0][0] = 1;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, 39, 37));  // send 2 steady again
    CHECK(!has_message(0x0b, 0xb2, 49, 56)); // no fader view: no pulse
    CHECK(!has_message(0x0b, 0xb2, 39, 37));
    CHECK(!has_message(0x0b, 0xb2, 29, 9));
    CHECK(has_message(0x09, 0x92, pad_note(0, 7), 37));  // pattern 1 current playing
    CHECK(has_message(0x09, 0x90, pad_note(2, 7), 37));  // pattern 3 has notes
    CHECK(!has_message(0x09, 0x90, pad_note(1, 7), 37)); // empty pattern stays dim white, not blue
    sent_count = 0;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Patterns2;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(0, 7), 37));  // pattern 9 has notes
    CHECK(has_message(0x09, 0x90, pad_note(1, 7), 37));  // pattern 10 has notes
    CHECK(has_message(0x09, 0x90, pad_note(2, 7), 1));   // pattern 11 empty dim white
    CHECK(!has_message(0x09, 0x90, pad_note(2, 7), 37));
    // Keys patterns views create only with the Shift pad held: on a 2-pattern
    // Keys track the next slot is dark without Shift, and red with Shift;
    // later pads stay dark.
    sent_count = 0;
    fake_track = 1;
    fake_keys_track = 1;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Patterns1;
    fake_create_shift = false;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(0, 7), 1));   // empty pattern 1 dim white
    CHECK(has_message(0x09, 0x92, pad_note(1, 7), 37));  // pattern 2 playing
    CHECK(has_message(0x09, 0x90, pad_note(2, 7), 0));   // next slot dark without Shift
    CHECK(!has_message(0x09, 0x90, pad_note(2, 7), 5));
    sent_count = 0;
    fake_create_shift = true;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(2, 7), 5));   // pattern 3 next: red with Shift
    CHECK(!has_message(0x09, 0x90, pad_note(3, 7), 5));  // pattern 4 stays off
    sent_count = 0;
    fake_create_shift = false;
    fake_track = 0;
    fake_keys_track = 0;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8None;
    fake_keys_fader = opxy::pattern_notes::kKeysColumn8None;
    fake_keys_corner = opxy::pattern_notes::kKeysCornerNone;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(7, 7), 3));   // normal Keys pad again
    CHECK(has_message(0x0b, 0xb0, cc::left, 0));        // no corner page: arrows off
    CHECK(has_message(0x0b, 0xb0, cc::right, 0));
    sent_count = 0;
    clear_key_states();
    fake_key_state[0][0] = 3;  // bottom-left root for the re-enable check
    fake_key_state[1][0] = 1;  // neighbour pad lit so turning off sends its zero
    pump(12);
    sent_count = 0;

    // The Keys top-corner page colours both Left and Right arrows: arpeggiator
    // purple, filter light blue, and none off. Changing column 8 does not change
    // the arrow colour, and the keys keep their normal colours.
    clear_key_states();
    fake_key_state[0][0] = 1;  // bottom-left note: normally white
    fake_key_state[1][0] = 3;  // next note (root): normally light blue
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Volume;
    fake_keys_fader = opxy::pattern_notes::kKeysColumn8None;
    fake_keys_corner = opxy::pattern_notes::kKeysCornerArp;
    sent_count = 0;
    pump(4);
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 3));
    CHECK(has_message(0x09, 0x90, pad_note(7, 1), 37));
    CHECK(has_message(0x0b, 0xb0, cc::left, 49));         // arp arrows purple
    CHECK(has_message(0x0b, 0xb0, cc::right, 49));
    CHECK(has_message(0x0b, 0xb2, 29, 9));                // active mixer pulses amber
    const u32 arrow_corners[2] = {
        opxy::pattern_notes::kKeysCornerArp,
        opxy::pattern_notes::kKeysCornerFilter,
    };
    const u8 arrow_colours[2] = {49, 37};
    fake_keys_corner = opxy::pattern_notes::kKeysCornerNone;
    sent_count = 0;
    pump(4);
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Send2;
    for (u32 i = 0; i < 2; ++i) {
        sent_count = 0;
        fake_keys_corner = arrow_corners[i];
        pump(4);
        CHECK(has_message(0x0b, 0xb0, cc::left, arrow_colours[i]));
        CHECK(has_message(0x0b, 0xb0, cc::right, arrow_colours[i]));
        // No note key gets the page colour.
        CHECK(!has_message(0x09, 0x90, pad_note(7, 1), arrow_colours[i]));
        CHECK(!has_message(0x09, 0x90, pad_note(2, 5), arrow_colours[i]));
        CHECK(!has_message(0x09, 0x90, pad_note(2, 0), arrow_colours[i]));
    }
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Volume;
    sent_count = 0;
    fake_keys_corner = opxy::pattern_notes::kKeysCornerNone;
    pump(4);
    CHECK(has_message(0x0b, 0xb0, cc::left, 0));
    CHECK(has_message(0x0b, 0xb0, cc::right, 0));

    // On a drum track the Left/Right arrows show the top-corner page colour;
    // the drum pads, velocity pads and Clear pads keep their colours.
    clear_key_states();
    fake_key_state[0][0] = 1 | 8;  // bottom-left drum pad
    fake_key_state[0][3] = 1 | 8;  // top row of the 6x4 drum box
    fake_key_state[6][3] = 1 | opxy::pattern_notes::kLedClear | 4;  // armed Clear notes: pulsing dim amber
    fake_key_state[6][4] = 1 | opxy::pattern_notes::kLedUndo | 4;  // armed Undo while unavailable: pulsing dim red
    fake_key_state[6][1] = 1 | opxy::pattern_notes::kLedPitchBendUp | 4;  // held velocity up
    fake_key_state[6][0] = 1 | opxy::pattern_notes::kLedPitchBendDown;  // velocity down
    fake_keys_corner = opxy::pattern_notes::kKeysCornerArp;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Volume;
    sent_count = 0;
    pump(4);
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 37));
    CHECK(has_message(0x09, 0x90, pad_note(4, 0), 37));
    CHECK(has_message(0x09, 0x92, pad_note(4, 6), 10));  // armed Clear notes pulses dim amber
    CHECK(has_message(0x09, 0x92, pad_note(3, 6), 7));   // unavailable Undo pulses dim red
    CHECK(has_message(0x09, 0x92, pad_note(6, 6), 21));  // held velocity up pulses green
    CHECK(has_message(0x09, 0x90, pad_note(7, 6), 21));  // velocity down green
    CHECK(has_message(0x0b, 0xb0, cc::left, 49));       // arp page arrows purple
    CHECK(has_message(0x0b, 0xb0, cc::right, 49));
    sent_count = 0;
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8Send1;
    pump(4);
    CHECK(has_message(0x0b, 0xb2, 49, 56));             // active send 1 pulses light pink
    CHECK(!has_message(0x09, 0x90, pad_note(7, 0), 21));
    CHECK(!has_message(0x09, 0x90, pad_note(4, 0), 21));
    fake_keys_column8 = opxy::pattern_notes::kKeysColumn8None;
    clear_key_states();
    fake_key_state[0][0] = 3;  // bottom-left root for the re-enable check
    fake_key_state[1][0] = 1;  // neighbour pad lit so turning off sends its zero
    sent_count = 0;
    pump(12);
    sent_count = 0;

    // While Launch XY is off, the pads, top buttons and track lights are blank;
    // when it is on again, the current view's LEDs return.
    sent_count = 0;
    fake_enabled = false;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 0));
    CHECK(has_message(0x09, 0x90, pad_note(7, 1), 0));
    CHECK(has_message(0x0b, 0xb0, cc::keys, 0));
    CHECK(has_message(0x0b, 0xb0, cc::session, 0));
    CHECK(!has_message(0x0b, 0xb0, cc::user, 0));  // User stays visible
    CHECK(has_message(0x0b, 0xb0, 89, 0));
    CHECK(has_message(0x0b, 0xb0, 19, 0));
    sent_count = 0;
    fake_enabled = true;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 37));
    CHECK(has_message(0x0b, 0xb0, cc::keys, 21));

    // User settings mode: settings pads use the new role bits. Green for the
    // selected pad, white keys white, black keys purple, scales light blue,
    // quantization dim white, Brain amber.
    clear_key_states();
    fake_key_state[0][6] = 1 | 2 | opxy::pattern_notes::kLedWhiteKey;   // white C selected
    fake_key_state[1][6] = 1 | opxy::pattern_notes::kLedWhiteKey;       // white D
    fake_key_state[0][7] = 1 | opxy::pattern_notes::kLedBlackKey;      // black C#
    fake_key_state[2][6] = 1 | opxy::pattern_notes::kLedWhiteKey |
                           opxy::pattern_notes::kLedOutOfScale;        // dim white key
    fake_key_state[1][7] = 1 | opxy::pattern_notes::kLedBlackKey |
                           opxy::pattern_notes::kLedOutOfScale;        // dim purple key
    fake_key_state[7][7] = 1 | opxy::pattern_notes::kLedBrain;         // Brain
    fake_key_state[0][5] = 1 | opxy::pattern_notes::kLedScale;         // scale major
    fake_key_state[0][2] = 1 | 2 | opxy::pattern_notes::kLedQuant;     // launch quantization active
    fake_key_state[1][2] = 1 | opxy::pattern_notes::kLedNewPatternLength | (2u << 1); // new length 3 bars
    fake_key_state[1][1] = 1 | opxy::pattern_notes::kLedNewPatternLength | (7u << 1); // new length 8 bars
    fake_key_state[6][2] = 1 | 2 | opxy::pattern_notes::kLedKeyMode;    // legacy keys page role
    fake_key_state[5][2] = 1 | opxy::pattern_notes::kLedKeyMode;        // legacy expanded role
    fake_key_state[3][2] = 1 | 2 | opxy::pattern_notes::kLedSceneQuant; // scene launch quantization active
    fake_key_state[4][2] = 1 | opxy::pattern_notes::kLedSceneOrder;    // scenes descending
    sent_count = 0;
    fake_mode = opxy::pattern_notes::kModeSettings;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 21));   // selected white key
    CHECK(has_message(0x09, 0x90, pad_note(1, 1), 3));    // white key
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 49));   // black key purple
    CHECK(has_message(0x09, 0x90, pad_note(1, 2), 1));    // out-of-scale white key dim white
    CHECK(!has_message(0x09, 0x90, pad_note(1, 2), 3));
    CHECK(has_message(0x09, 0x90, pad_note(0, 1), 51));   // out-of-scale black key dim purple
    CHECK(!has_message(0x09, 0x90, pad_note(0, 1), 49));
    CHECK(has_message(0x09, 0x90, pad_note(0, 7), 9));    // Brain amber
    CHECK(has_message(0x09, 0x90, pad_note(2, 0), 37));   // scale light blue
    CHECK(has_message(0x09, 0x90, pad_note(5, 0), 21));   // launch quantization active
    CHECK(has_message(0x09, 0x90, pad_note(5, 1), 49));   // new pattern length 3 bars purple
    CHECK(has_message(0x09, 0x90, pad_note(6, 1), 96));   // new pattern length 8 bars bright orange
    CHECK(has_message(0x09, 0x90, pad_note(5, 6), 21));   // legacy keys page role green
    CHECK(has_message(0x09, 0x90, pad_note(5, 5), 37));   // legacy expanded role light blue
    CHECK(has_message(0x09, 0x90, pad_note(5, 3), 21));   // scene launch quantization active
    CHECK(has_message(0x09, 0x90, pad_note(5, 4), 49));   // scene order descending purple
    CHECK(has_message(0x0b, 0xb0, cc::keys, 1));          // Keys dim
    // Custom scale edit keyboard: the root stays green, included notes pulse
    // white, and notes turned off are dim red; the custom scale pad is green.
    clear_key_states();
    sent_count = 0;
    pump(12);
    fake_key_state[0][6] = 1 | 2 | opxy::pattern_notes::kLedWhiteKey |
                           opxy::pattern_notes::kLedCustomEdit;  // root C green
    fake_key_state[1][6] = 1 | opxy::pattern_notes::kLedWhiteKey |
                           opxy::pattern_notes::kLedCustomEdit;  // D on, pulsing white
    fake_key_state[2][6] = 1 | opxy::pattern_notes::kLedWhiteKey |
                           opxy::pattern_notes::kLedCustomEdit |
                           opxy::pattern_notes::kLedCustomOff;  // E off, dim red
    fake_key_state[0][7] = 1 | opxy::pattern_notes::kLedBlackKey |
                           opxy::pattern_notes::kLedCustomEdit;  // C# on, pulsing white
    fake_key_state[1][7] = 1 | opxy::pattern_notes::kLedBlackKey |
                           opxy::pattern_notes::kLedCustomEdit |
                           opxy::pattern_notes::kLedCustomOff;  // D# off, dim red
    fake_key_state[7][6] = 1 | 2 | opxy::pattern_notes::kLedScale; // custom pad selected
    sent_count = 0;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 21));   // root green
    CHECK(has_message(0x09, 0x92, pad_note(1, 1), 3));    // on note pulsing white
    CHECK(has_message(0x09, 0x90, pad_note(1, 2), 7));    // off note dim red
    CHECK(has_message(0x09, 0x92, pad_note(0, 0), 3));    // on black key pulsing white
    CHECK(has_message(0x09, 0x90, pad_note(0, 1), 7));    // off black key dim red
    CHECK(has_message(0x09, 0x90, pad_note(1, 7), 21));   // custom pad green
    // Ascending scene order: the scene order pad turns light blue.
    sent_count = 0;
    fake_key_state[4][2] = 1 | 2 | opxy::pattern_notes::kLedSceneOrder;
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(5, 4), 37));
    // Launch XY off keeps the User settings panel visible.
    sent_count = 0;
    fake_enabled = false;
    pump(12);
    CHECK(!has_message(0x09, 0x90, pad_note(1, 0), 0));   // panel stays lit
    // Leaving settings while Launch XY is off blanks the panel but keeps User
    // visible.
    sent_count = 0;
    fake_mode = opxy::pattern_notes::kModeKeys;
    pump(12);
    CHECK(has_message(0x0b, 0xb0, cc::user, 1));          // User dim white
    CHECK(has_message(0x0b, 0xb0, cc::keys, 0));
    CHECK(has_message(0x09, 0x90, pad_note(1, 0), 0));
    CHECK(!has_message(0x0b, 0xb0, 69, 21));

    // Loopview Keys mode: faders use their role colour at the current level and
    // dim white below it; the filter on pad is green, the selected filter light
    // blue, other filters dim white; loop mute buttons are red muted and dim
    // red unmuted; unused pads stay dark.
    fake_enabled = true;
    sent_count = 0;
    clear_key_states();
    fake_mode = opxy::pattern_notes::kModeKeys;
    const u32 loopview = opxy::pattern_notes::kLedLoopview;
    const u32 role = opxy::pattern_notes::kLoopviewRoleShift;
    const u32 mark = opxy::pattern_notes::kLoopviewMark;
    fake_key_state[6][4] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleSendFx1 << role) | mark;
    fake_key_state[6][3] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleSendFx1 << role);
    fake_key_state[7][7] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleSendFx2 << role) | mark;
    fake_key_state[4][2] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleCutoff << role) | mark;
    fake_key_state[5][6] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleResonance << role) | mark;
    fake_key_state[0][7] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleFilterOn << role) | mark;
    fake_key_state[1][6] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleFilterChoice << role);
    fake_key_state[2][6] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleFilterChoice << role) | mark;
    fake_key_state[2][5] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleFilterEnvelope << role) | mark;
    fake_key_state[3][5] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleFilterKey << role);
    fake_key_state[0][0] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleLoopMute << role) | mark;
    fake_key_state[1][0] = 1 | loopview |
        (opxy::pattern_notes::kLoopviewRoleLoopMute << role);
    pump(12);
    CHECK(has_message(0x09, 0x90, pad_note(3, 6), 56));  // FX I marker light pink
    CHECK(has_message(0x09, 0x90, pad_note(4, 6), 1));   // below marker dim white
    CHECK(has_message(0x09, 0x90, pad_note(0, 7), 37));  // FX II marker light blue
    CHECK(has_message(0x09, 0x90, pad_note(5, 4), 9));   // cutoff marker amber
    CHECK(has_message(0x09, 0x90, pad_note(1, 5), 82));  // resonance marker pink
    CHECK(has_message(0x09, 0x90, pad_note(0, 0), 21));  // filter on green
    CHECK(has_message(0x09, 0x90, pad_note(1, 1), 1));   // unselected filter dim white
    CHECK(has_message(0x09, 0x90, pad_note(1, 2), 37));  // selected filter light blue
    CHECK(has_message(0x09, 0x90, pad_note(2, 2), 21));  // filter envelope marker green
    CHECK(has_message(0x09, 0x90, pad_note(2, 3), 1));   // key unmarked dim white
    CHECK(has_message(0x09, 0x90, pad_note(7, 0), 5));   // muted loop red
    CHECK(has_message(0x09, 0x90, pad_note(7, 1), 7));   // unmuted loop dim red
    CHECK(!has_message(0x09, 0x90, pad_note(7, 2), 5));  // no loop stays dark
    CHECK(!has_message(0x09, 0x90, pad_note(7, 2), 7));
    sent_count = 0;
    clear_key_states();

    // Unplug: capability state resets and no more transfers are sent.
    fake_reset_called = false;
    registered->remove(fake_services, d, 0);
    CHECK(fake_reset_called);
    const u32 transfers = out_transfers + in_transfers;
    pump();
    CHECK(out_transfers + in_transfers == transfers);

    std::puts("ok");
    return 0;
}
