#include <opxy/extension/Extension.hpp>
#include <opxy/extension/PatternNotes.hpp>
#include <opxy/extension/UsbHost.hpp>
#include "launchpad.hpp"

// Launchpad session mode for the OP-XY: the XY hosts the pad and lights it in
// Programmer mode. A pad press arrives at the XY as a MIDI note; the
// pattern_notes build capability turns each grid note into a pattern launch,
// select, create, delete, mute, volume, send or length change, or a scene
// select/save, in Pattern view, maps it to a note on the selected track in Keys
// mode and triggers one of the 24 punch-in effects in Performance mode. Session
// (CC 95) selects Pattern view on release, or Performance mode when released
// in Pattern view; holding it 0.4 s opens the Pattern delete view. The
// Drums/Scene button (CC 96) selects Scene mode and holds 0.4 s for scene delete
// view, Keys (CC 97) selects Keys mode, and User (CC 98) selects pad settings;
// the arrows switch pattern pages and track banks in Pattern view, or octaves
// and column 8 views in Keys mode. This extension only sends LED changes and
// reads the page, bank,
// mode, pad state and grid state for the LEDs.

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
u8 track_cc(u32 index) { return static_cast<u8>(cc::track_top - index * cc::track_step); }

void flush(u32 length) {
    if (length) services.transfer(device, kOutEndpoint, kBulk, outgoing, static_cast<u16>(length), kTimeoutMs);
}
void put_pad(u32 index, Led led, u32& length, u32& messages) {
    const u16 value = code(led);
    if (sent_pads[index] == value) return;
    sent_pads[index] = value;
    led_packet(outgoing + length, pad_note(index / 8, index % 8), led);
    length += 4;
    ++messages;
}
void put_cc(u16& slot, u8 number, Led led, u32& length, u32& messages) {
    const u16 value = code(led);
    if (slot == value) return;
    slot = value;
    cc_led_packet(outgoing + length, number, led.value, led.pulse);
    length += 4;
    ++messages;
}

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
        for (u32 i = 0; i < kPads && messages < 16; ++i)
            put_pad(i, Led{kOff, false}, length, messages);
        for (u32 i = 0; i < 8 && messages < 16; ++i) {
            const u8 number = static_cast<u8>(91 + i);
            const u8 value = number == cc::user ? kDimWhite : kOff;
            put_cc(sent_buttons[i], number, Led{value, false}, length, messages);
        }
        for (u32 i = 0; i < cc::tracks && messages < 16; ++i)
            put_cc(sent_tracks[i], track_cc(i), Led{kOff, false}, length, messages);
        flush(length);
        return;
    }
    const u32 page = opxy::pattern_notes::page() < 2 ? opxy::pattern_notes::page() : 0;
    const u32 bank = opxy::pattern_notes::track_bank() < 2 ? opxy::pattern_notes::track_bank() : 0;
    const bool patterns = mode == opxy::pattern_notes::kModePatterns;
    const bool keys = mode == opxy::pattern_notes::kModeKeys;
    const bool scenes = mode == opxy::pattern_notes::kModeScenes;
    const bool settings = mode == opxy::pattern_notes::kModeSettings;
    const bool performance = mode == opxy::pattern_notes::kModePerformance;
    const bool pattern_delete = patterns && opxy::pattern_notes::pattern_delete_view() != 0;
    const u32 send_mode = opxy::pattern_notes::send_mode();
    u32 fader_levels[8] = {};
    if (send_mode) {
        for (u32 column = 0; column < 8; ++column)
            fader_levels[column] = opxy::pattern_notes::send_fader(bank * 8 + column);
    }
    const u8 fader_colour = send_mode == opxy::pattern_notes::kSendModeFx1
                                ? kLightPink : kLightBlue;
    u32 length = 0, messages = 0;
    const bool playing = view.transport.playing;
    // Pattern view highlights the XY's selected track. Keys mode follows that
    // same active track.
    const u32 track = opxy::pattern_notes::selected_track();
    const u32 keys_track = opxy::pattern_notes::keys_track();
    const u32 keys_column8 = keys ? opxy::pattern_notes::keys_column8()
                                  : opxy::pattern_notes::kKeysColumn8None;
    const u32 keys_corner = keys ? opxy::pattern_notes::keys_corner()
                                 : opxy::pattern_notes::kKeysCornerNone;
    const u32 keys_fader = keys &&
        (keys_column8 == opxy::pattern_notes::kKeysColumn8Velocity ||
         keys_column8 == opxy::pattern_notes::kKeysColumn8Volume ||
         keys_column8 == opxy::pattern_notes::kKeysColumn8Send1 ||
         keys_column8 == opxy::pattern_notes::kKeysColumn8Send2)
        ? opxy::pattern_notes::keys_column8_fader()
        : opxy::pattern_notes::kKeysColumn8None;
    const bool keys_recording =
        keys && opxy::pattern_notes::keys_recording() != 0;
    const bool create_shift = opxy::pattern_notes::pattern_create_shift() != 0;
    u32 key_states[kPads];
    if (keys || settings || scenes || performance)
        opxy::pattern_notes::key_states(key_states);
    for (u32 row = 0; row < 8 && messages < 16; ++row) {
        for (u32 column = 0; column < 8 && messages < 16; ++column) {
            const u32 index = row * 8 + column;
            Led led;
            if (keys && column == 7 &&
                keys_column8 != opxy::pattern_notes::kKeysColumn8None) {
                if (keys_column8 == opxy::pattern_notes::kKeysColumn8Patterns1 ||
                    keys_column8 == opxy::pattern_notes::kKeysColumn8Patterns2) {
                    const u32 pattern =
                        (keys_column8 == opxy::pattern_notes::kKeysColumn8Patterns2 ? 8u : 0u) + row;
                    led = pad_led(view.grid, keys_track, pattern, playing, false, create_shift);
                } else {
                    const u32 level = 7u - row;
                    if (keys_column8 == opxy::pattern_notes::kKeysColumn8Volume && !level)
                        led = mute_pad_led(view.grid.muted[keys_track] != 0);
                    else {
                        const u8 colour =
                            keys_column8 == opxy::pattern_notes::kKeysColumn8Velocity
                                ? kLightBlueGreen
                            : keys_column8 == opxy::pattern_notes::kKeysColumn8Send1
                                ? kLightPink : kLightBlue;
                        led = send_fader_led(level, keys_fader, colour);
                    }
                }
            } else if (keys || settings || performance) {
                led = key_led(key_states[(7 - row) * 8 + column], keys_recording);
            } else if (scenes) {
                led = scene_led(key_states[(7 - row) * 8 + column]);
            } else if (send_mode) {
                if (send_mode == opxy::pattern_notes::kSendModeVolume && row == 7)
                    led = mute_pad_led(view.grid.muted[bank * 8 + column] != 0);
                else
                    led = send_fader_led(7 - row, fader_levels[column], fader_colour);
            } else if (pattern_delete) {
                led = pattern_delete_led(view.grid, bank * 8 + column, page * 8 + row,
                                         opxy::pattern_notes::pattern_delete_hold());
            } else {
                const u32 grid_track = bank * 8 + column;
                led = pad_led(view.grid, grid_track, page * 8 + row, playing,
                              track == grid_track, create_shift);
            }
            put_pad(index, led, length, messages);
        }
    }
    for (u32 i = 0; i < 8 && messages < 16; ++i) {
        const u8 number = static_cast<u8>(91 + i);
        const u8 value = top_button_led(number, mode, page, bank, keys_corner);
        put_cc(sent_buttons[i], number, Led{value, false}, length, messages);
    }
    u32 active_bars = 0, active_bar = 0;
    if (patterns) {
        const u32 active = opxy::pattern_notes::active_pattern();
        if (active) {
            const u32 active_id = active - 1u;
            const u32 active_track = active_id / 16u;
            const u32 active_index = active_id % 16u;
            active_bars = opxy::pattern_notes::pattern_bars(active_track, active_index);
            if (active_bars && view.playing && view.grid.current[active_track] == active_index)
                active_bar = opxy::pattern_notes::pattern_playing_bar(active_track);
        }
    } else if (keys) {
        const u32 active_index = view.grid.current[keys_track];
        active_bars = opxy::pattern_notes::pattern_bars(keys_track, active_index);
        if (active_bars && playing)
            active_bar = opxy::pattern_notes::pattern_playing_bar(keys_track);
    }
    // The send or mixer button pulses while its fader is active: a latched or
    // held fader page in Pattern view, or the column 8 send/volume view in
    // Keys mode.
    u32 active_fader = opxy::pattern_notes::kSendModeOff;
    if (patterns) {
        active_fader = send_mode;
    } else if (keys) {
        if (keys_column8 == opxy::pattern_notes::kKeysColumn8Send1)
            active_fader = opxy::pattern_notes::kSendModeFx1;
        else if (keys_column8 == opxy::pattern_notes::kKeysColumn8Send2)
            active_fader = opxy::pattern_notes::kSendModeFx2;
        else if (keys_column8 == opxy::pattern_notes::kKeysColumn8Volume)
            active_fader = opxy::pattern_notes::kSendModeVolume;
    }
    const u32 length_hold = opxy::pattern_notes::pattern_length_hold();
    for (u32 i = 0; i < cc::tracks && messages < 16; ++i) {
        const Led led = track_column_led(i, mode, active_bars, active_bar,
                                         length_hold,
                                         keys_column8 != opxy::pattern_notes::kKeysColumn8None,
                                         active_fader);
        put_cc(sent_tracks[i], track_cc(i), led, length, messages);
    }
    flush(length);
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

void motion(const Motion& sample, const InputMonitor&, const MotionActions&) {
    opxy::pattern_notes::settings_poll(static_cast<u32>(sample.time));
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
    opxy::pattern_notes::reset();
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
