#include <opxy/extension.hpp>
#include <opxy/pattern_notes.hpp>
#include <opxy/usb_host.hpp>
#include "launchpad.hpp"

// Launchpad session mode for the OP-XY: the XY hosts the pad and lights it in
// Programmer mode. A pad press arrives at the XY as a MIDI note; the
// pattern_notes build capability turns each grid note into a pattern launch,
// create, delete, mute or length change in Pattern view, and maps it to a note
// on the selected track in Keys mode. Session (CC 95) selects Pattern view,
// Keys (CC 97) selects Keys mode, and User (CC 98) selects the pad settings
// mode (root, scale, quantization and enable); the top arrows switch pattern
// pages and track banks in Pattern view. This extension only sends LED changes
// and reads the page, bank, mode, pad state and grid state for the LEDs.

namespace opxy { namespace extensions { namespace launchpad {
namespace {

const u32 kOutLength = 64, kTimeoutMs = 50;

usb::Services services;
usb::Device device;
volatile bool attached;
u8 init_step;
bool ready;

Context view;
bool have_view;

u16 sent_pads[kPads];
u16 sent_buttons[8];
u16 sent_tracks[8];
bool sent_valid;

alignas(32) u8 outgoing[kOutLength];

u16 code(Led led) { return static_cast<u16>(led.value) | (led.pulse ? 0x100u : 0u); }

void reset() {
    sent_valid = false;
}

// One OUT transfer at most: up to 16 four-byte packets, pads first then the
// top row. A pad or button is sent only when its state differs from the last.
void send_leds() {
    if (!have_view) return;
    if (!sent_valid) {
        for (u32 i = 0; i < kPads; ++i) sent_pads[i] = 0xffff;
        for (u32 i = 0; i < 8; ++i) sent_buttons[i] = 0xffff;
        for (u32 i = 0; i < 8; ++i) sent_tracks[i] = 0xffff;
        sent_valid = true;
    }
    const u32 mode = opxy::pattern_notes::mode();
    if (!opxy::pattern_notes::enabled() && mode != opxy::pattern_notes::kModeSettings) {
        // Launch XY off: blank every pad, top button and track light once.
        u32 length = 0, messages = 0;
        for (u32 i = 0; i < kPads && messages < 16; ++i) {
            if (sent_pads[i] == 0) continue;
            sent_pads[i] = 0;
            led_packet(outgoing + length, pad_note(i / 8, i % 8), Led{kOff, false});
            length += 4;
            ++messages;
        }
        for (u32 i = 0; i < 8 && messages < 16; ++i) {
            const u8 number = static_cast<u8>(91 + i);
            const u8 value = number == cc::user ? kDimWhite : kOff;
            if (sent_buttons[i] == value) continue;
            sent_buttons[i] = value;
            cc_led_packet(outgoing + length, number, value);
            length += 4;
            ++messages;
        }
        for (u32 i = 0; i < cc::tracks && messages < 16; ++i) {
            if (sent_tracks[i] == 0) continue;
            sent_tracks[i] = 0;
            cc_led_packet(outgoing + length, static_cast<u8>(cc::track_top - i * cc::track_step), kOff);
            length += 4;
            ++messages;
        }
        if (length) services.transfer(device, kOutEndpoint, kBulk, outgoing, static_cast<u16>(length), kTimeoutMs);
        return;
    }
    const u32 page = opxy::pattern_notes::page() < 2 ? opxy::pattern_notes::page() : 0;
    const u32 bank = opxy::pattern_notes::track_bank() < 2 ? opxy::pattern_notes::track_bank() : 0;
    const bool patterns = mode == opxy::pattern_notes::kModePatterns;
    const bool keys = mode == opxy::pattern_notes::kModeKeys;
    const bool settings = mode == opxy::pattern_notes::kModeSettings;
    u32 length = 0, messages = 0;
    const bool playing = view.transport.playing;
    u32 key_states[kPads];
    if (keys || settings) opxy::pattern_notes::key_states(key_states);
    for (u32 row = 0; row < 8 && messages < 16; ++row) {
        for (u32 column = 0; column < 8 && messages < 16; ++column) {
            const u32 index = row * 8 + column;
            const Led led = (keys || settings)
                ? key_led(key_states[(7 - row) * 8 + column])
                : pad_led(view.grid, bank * 8 + column, page * 8 + row, playing);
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
        if (number == cc::session) value = patterns ? kGreen : kDimWhite;
        else if (number == cc::keys) value = keys ? kGreen : kDimWhite;
        else if (number == cc::user) value = settings ? kGreen : kDimWhite;
        else if (patterns && number == cc::up) value = page ? kDimWhite : kGreen;
        else if (patterns && number == cc::down) value = page ? kGreen : kDimWhite;
        else if (patterns && number == cc::left) value = bank ? kDimWhite : kGreen;
        else if (patterns && number == cc::right) value = bank ? kGreen : kDimWhite;
        if (sent_buttons[i] == value) continue;
        sent_buttons[i] = value;
        cc_led_packet(outgoing + length, number, value);
        length += 4;
        ++messages;
    }
    u32 held_bars = 0, active_bar = 0;
    if (patterns) {
        const u32 held = opxy::pattern_notes::held_pattern();
        if (held) {
            const u32 held_pattern = held - 1u;
            const u32 held_track = held_pattern / 16u;
            const u32 held_index = held_pattern % 16u;
            held_bars = opxy::pattern_notes::pattern_bars(held_track, held_index);
            if (held_bars && view.playing && view.grid.current[held_track] == held_index)
                active_bar = opxy::pattern_notes::pattern_playing_bar(held_track);
        }
    }
    const u32 track = opxy::pattern_notes::selected_track();
    for (u32 i = 0; i < cc::tracks && messages < 16; ++i) {
        Led led = {kOff, false};
        if (settings) led = Led{kOff, false};
        else if (patterns) led = pattern_column_led(i, held_bars, active_bar);
        else if (i == track) led = Led{kGreen, false};
        else led = Led{kDimWhite, false};
        const u16 value = code(led);
        if (sent_tracks[i] == value) continue;
        sent_tracks[i] = value;
        cc_led_packet(outgoing + length, static_cast<u8>(cc::track_top - i * cc::track_step),
                      led.value, led.pulse);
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
        opxy::pattern_notes::set_page(0);
        opxy::pattern_notes::set_track_bank(0);
        opxy::pattern_notes::set_mode(opxy::pattern_notes::kModePatterns);
        if (services.set_interface) services.set_interface(device, kMidiInterface, 0);
        init_step = 1;
        return;
    }
    if (init_step == 1) {
        const u32 length = mode_packets(outgoing);
        services.transfer(device, kOutEndpoint, kBulk, outgoing, static_cast<u16>(length), kTimeoutMs);
        init_step = 2;
        ready = true;
    }
}

void context(const Context& c) {
    view = c;
    have_view = true;
}

void motion(const Motion&, const InputMonitor&, const MotionActions&) {
    opxy::pattern_notes::settings_poll();
    if (!attached) return;
    if (!ready) { init(); return; }
    if (!have_view) return;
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
