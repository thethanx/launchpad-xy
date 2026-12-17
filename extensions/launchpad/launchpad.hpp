#pragma once
#include <opxy/extension.hpp>

// The Launchpad Mini MK3 in Programmer mode: pad notes, LED colours and the
// grid page arithmetic. This file has no device calls, so host tests exercise it.
namespace opxy { namespace extensions { namespace launchpad {

// Novation Launchpad Mini MK3. Interface 1 is MIDI streaming: bulk OUT 0x01 and
// IN 0x81, 64 bytes. Interface 0 is the audio control interface, claimed only to
// keep stock's audio class driver from binding it.
const u16 kVendor = 0x1235, kProduct = 0x0113;
const u8 kMidiInterface = 1, kInEndpoint = 0x81, kOutEndpoint = 0x01, kBulk = 2;

const u8 kRows = 8, kColumns = 8, kPads = 64;

// The grid's note numbers: row 0 is the top row and column 0 the left column.
// The top row is 81 to 88 and the bottom row 11 to 18.
inline u8 pad_note(u32 row, u32 column) {
    return static_cast<u8>((kRows - 1 - row) * 10 + column + 11);
}
inline bool pad_from_note(u32 note, u32& row, u32& column) {
    const u32 tens = note / 10, units = note % 10;
    if (tens < 1 || tens > 8 || units < 1 || units > 8) return false;
    row = 8 - tens;
    column = units - 1;
    return true;
}

// Palette values: 0 off, 1 dim white and 21 green were checked on the device;
// 5 red and 37 light blue are the Mini MK3 palette entries for red and light
// blue (Launchpad Mini MK3 Programmer's Reference), not yet checked on the
// device. Channel 1 (status 0x90) is static; channel 3 (status 0x92) pulses.
const u8 kOff = 0, kDimWhite = 1, kGreen = 21, kLightBlue = 37, kRed = 5;
struct Led { u8 value; bool pulse; };

// The pad for one track's pattern: dark when the track does not hold it; red
// when it is the track's current pattern and the track is muted; solid green
// while that unmuted pattern plays; pulsing green while the pattern is queued
// and waiting for its launch quantization boundary; light blue when it has
// notes; dim white when empty.
inline Led pad_led(const Grid& grid, u32 track, u32 pattern, bool playing) {
    if (track >= 16 || pattern >= 16 || pattern >= grid.counts[track]) return Led{kOff, false};
    const bool current = grid.current[track] == pattern;
    if (current && grid.muted[track]) return Led{kRed, false};
    if (grid.queued[track] == pattern + 1) return Led{kGreen, true};
    if (playing && current) return Led{kGreen, false};
    return Led{grid.notes[track][pattern] ? kLightBlue : kDimWhite, false};
}

// Top row buttons, in Programmer mode: CC numbers.
namespace cc {
const u8 up = 91, down = 92, left = 93, right = 94;
const u8 session = 95, drums = 96, keys = 97, user = 98;
}

// Bar length in 96-per-quarter ticks for 4/4: four quarter notes.
const u32 kBarTicks = 4 * 96;
inline u32 next_bar(u32 ticks) { return (ticks / kBarTicks + 1) * kBarTicks; }

// USB-MIDI event packets: 4 bytes each, packet header first. The header holds
// the cable in the high nibble and the CIN in the low nibble. Each SysEx message
// goes as three packets, as the pad took them on the device.
inline void led_packet(u8* out, u8 note, Led led) {
    out[0] = 0x09;
    out[1] = static_cast<u8>(led.pulse ? 0x92 : 0x90);
    out[2] = note;
    out[3] = led.value;
}
inline void cc_led_packet(u8* out, u8 controller, u8 value) {
    out[0] = 0x0b;
    out[1] = 0xb0;
    out[2] = controller;
    out[3] = value;
}

// Programmer mode F0 00 20 29 02 0D 00 7F F7, then brightness 40 (0x28):
// F0 00 20 29 02 0D 08 28 F7, as 24 bytes of packets.
inline u32 mode_packets(u8* out) {
    static const u8 mode[12] = {0x04, 0xf0, 0x00, 0x20, 0x04, 0x29, 0x02, 0x0d,
                                0x07, 0x00, 0x7f, 0xf7};
    static const u8 brightness[12] = {0x04, 0xf0, 0x00, 0x20, 0x04, 0x29, 0x02, 0x0d,
                                      0x07, 0x08, 0x28, 0xf7};
    for (u32 i = 0; i < 12; ++i) {
        out[i] = mode[i];
        out[12 + i] = brightness[i];
    }
    return 24;
}

// Decode one USB-MIDI event packet. Cable 1 copies are ignored. Returns false
// for messages the script does not use. kind 0 is a note, kind 1 a control
// change; a value of 0 is a release.
inline bool decode_packet(const u8* packet, u8& kind, u8& number, u8& value) {
    if ((packet[0] >> 4) != 0) return false;
    const u8 status = packet[1] & 0xf0;
    if (status == 0x90) { kind = 0; number = packet[2]; value = packet[3]; return true; }
    if (status == 0xb0) { kind = 1; number = packet[2]; value = packet[3]; return true; }
    return false;
}

}}}
