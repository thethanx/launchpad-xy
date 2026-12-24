#pragma once
#include <opxy/extension/Extension.hpp>
#include <opxy/extension/PatternNotes.hpp>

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
// The top row is 81 to 88 and the bottom row is 11 to 18.
inline u8 pad_note(u32 row, u32 column) {
    return static_cast<u8>((kRows - 1 - row) * 10 + column + 11);
}

// Palette values: 0 off, 1 dim white and 21 green were checked on the device;
// 3 white, 5 red, 7 dim red, 9 amber, 10 dark orange (dim amber), 33 light
// blue-green, 35 dim light blue-green, 37 light blue, 49 purple, 51 dim purple,
// 53 bright magenta, 56 bright pink (light pink), 82 pink, 95 bright pink and
// 96 bright orange are the Mini MK3 palette entries from its Programmer's
// Reference.
// Channel 1 (status 0x90) is static; channel 3 (status 0x92) pulses.
const u8 kOff = 0, kDimWhite = 1, kWhite = 3, kRed = 5, kDimRed = 7,
         kAmber = 9, kDimAmber = 10, kGreen = 21, kLightBlueGreen = 33,
         kDimLightBlueGreen = 35, kLightBlue = 37, kPurple = 49,
         kDimPurple = 51, kBrightMagenta = 53, kLightPink = 56, kPink = 82,
         kBrightPink = 95, kBrightOrange = 96;
struct Led { u8 value; bool pulse; };

// The pad for one track's pattern: dim white when the pattern exists and is
// empty (pulsing when it plays), otherwise dark for missing slots; with
// create_shift set (the Shift pad held), only the next pattern pad is red and
// tapping it creates the next pattern; purple when it has notes on tracks 9 to
// 16, light
// blue on tracks 1 to 8; pulsing in that colour while the pattern is queued or
// playing. On a muted track the whole column is red (including empty, missing
// and create pads), pulsing on the queued or playing pad. In Pattern view the
// selected track column is highlighted: the playing pattern is light
// blue-green (33, pulsing), other note patterns are dim light blue-green (35),
// and empty, create and missing pads keep their normal states.
inline Led pad_led(const Grid& grid, u32 track, u32 pattern, bool playing,
                   bool highlight = false, bool create_shift = false) {
    if (track >= 16 || pattern >= 16) return Led{kOff, false};
    const bool current = grid.current[track] == pattern;
    const bool muted = grid.muted[track] != 0;
    if (muted) {
        if (grid.queued[track] == pattern + 1) return Led{kRed, true};
        if (playing && current) return Led{kRed, true};
        return Led{kRed, false};
    }
    const u32 count = grid.counts[track];
    if (pattern >= count) {
        if (!create_shift || pattern != count || count >= 16)
            return Led{kOff, false};
        return Led{kRed, false};
    }
    if (!grid.notes[track][pattern]) {
        if (playing && current)
            return Led{highlight ? kLightBlueGreen : kDimWhite, true};
        return Led{kDimWhite, false};
    }
    const u8 colour = highlight
        ? ((playing && current) ? kLightBlueGreen : kDimLightBlueGreen)
        : (track >= 8 ? kPurple : kLightBlue);
    if (grid.queued[track] == pattern + 1) return Led{colour, true};
    if (playing && current) return Led{colour, true};
    return Led{colour, false};
}

// One pad of a temporary send or volume fader: the lit range is dim white, and
// the current level is the send's colour. marker and level are fader rows 0
// (bottom) to 7 (top); marker 0xffffffff means the fader is unavailable.
// Volume faders use rows 1 to 7 and draw row 0 as a mute pad.
inline Led send_fader_led(u32 level, u32 marker, u8 colour = kLightBlue) {
    if (marker > 7) return Led{kOff, false};
    if (level == marker) return Led{colour, false};
    if (level < marker) return Led{kDimWhite, false};
    return Led{kOff, false};
}

// One track's mixer mute pad: dim red when unmuted, bright red when muted.
inline Led mute_pad_led(bool muted) { return Led{muted ? kRed : kDimRed, false}; }

// Colour of the Keys top-corner page shown by the Left/Right arrows in drum or
// keys page Keys mode: arpeggiator purple, filter light blue. Outside a
// top-corner page the arrows are off.
inline u8 keys_corner_colour(u32 corner) {
    switch (corner) {
        case opxy::pattern_notes::kKeysCornerArp: return kPurple;
        case opxy::pattern_notes::kKeysCornerFilter: return kLightBlue;
        default: return kOff;
    }
}

// A Keys or User settings mode pad: off out of range. User settings pads use
// green for the selected pad or an active cyclic setting, white keys white,
// black keys purple (dim white or dim purple when outside the chosen key/scale),
// scale pads light blue, Brain amber, and new pattern length pads light blue/
// green/purple/amber/pink/bright pink/bright magenta/bright orange for 1 to 8
// bars. Keys mode: light blue on a root pitch class, white on other notes, off
// on chromatic notes outside the stock Brain scale, green while an instrument
// note is actively playing (red while recording), light blue on the 24 drum
// pads of a drum track (white while a drum note plays, red when muted, dark
// without a sample), dim amber on the Clear notes and Clear parameters pads
// in column 7 rows 5 and 6 (pulsing while the 0.4 s hold is armed), red on the
// Undo pad above them in column 7 row 4 (bright when undo is available, dim
// when it is not, pulsing while the 0.4 s hold is armed), green (pulsing
// while held) on the two keys page pitch bend pads and on the two drum page
// velocity up/down pads in column 7, purple/dim white on the arpeggiator
// toggle and hold pads, purple/dim white on the arpeggiator rate, type and
// range option pads, and on the Keys filter page green on/off, light blue type
// pads, and the selected target and fader step in the target colour (amber
// cutoff, pink resonance, green envelope, light blue key).
// Loopview Keys mode: faders use their
// colour at the current level (light pink FX I, light blue FX II, amber
// cutoff, pink resonance) and dim white below it; the filter on/off pad is
// green on and dim white off; the selected filter is light blue and the
// others dim white; loop mute buttons are red when muted and dim red when the
// loop exists and is unmuted.
inline Led key_led(u32 state, bool recording = false) {
    if (!(state & 1u)) return Led{kOff, false};
    if (state & opxy::pattern_notes::kLedLoopview) {
        const u32 role = (state & opxy::pattern_notes::kLoopviewRoleMask) >>
                         opxy::pattern_notes::kLoopviewRoleShift;
        const bool mark = (state & opxy::pattern_notes::kLoopviewMark) != 0;
        switch (role) {
            case opxy::pattern_notes::kLoopviewRoleSendFx1:
                return Led{mark ? kLightPink : kDimWhite, false};
            case opxy::pattern_notes::kLoopviewRoleSendFx2:
                return Led{mark ? kLightBlue : kDimWhite, false};
            case opxy::pattern_notes::kLoopviewRoleCutoff:
                return Led{mark ? kAmber : kDimWhite, false};
            case opxy::pattern_notes::kLoopviewRoleResonance:
                return Led{mark ? kPink : kDimWhite, false};
            case opxy::pattern_notes::kLoopviewRoleFilterOn:
                return Led{mark ? kGreen : kDimWhite, false};
            case opxy::pattern_notes::kLoopviewRoleFilterChoice:
                return Led{mark ? kLightBlue : kDimWhite, false};
            case opxy::pattern_notes::kLoopviewRoleLoopMute:
                return Led{mark ? kRed : kDimRed, false};
            case opxy::pattern_notes::kLoopviewRoleFilterEnvelope:
                return Led{mark ? kGreen : kDimWhite, false};
            case opxy::pattern_notes::kLoopviewRoleFilterKey:
                return Led{mark ? kLightBlue : kDimWhite, false};
            default:
                return Led{kOff, false};
        }
    }
    if ((state & opxy::pattern_notes::kLedCustomEdit) ==
        opxy::pattern_notes::kLedCustomEdit) {
        if (state & opxy::pattern_notes::kLedCustomOff) return Led{kDimRed, false};
        if (state & 2u) return Led{kGreen, false};
        return Led{kWhite, true};
    }
    if (state & opxy::pattern_notes::kLedArpOption)
        return Led{(state & 2u) ? kPurple : kDimWhite, false};
    if (state & opxy::pattern_notes::kLedArpToggle)
        return Led{(state & 2u) ? kPurple : kDimWhite, false};
    // Legacy default Keys layout role; the capability no longer sets
    // kLedKeyMode because Keys mode always starts on the keys page.
    if (state & opxy::pattern_notes::kLedKeyMode)
        return Led{(state & 2u) ? kGreen : kLightBlue, false};
    if (state & opxy::pattern_notes::kLedNewPatternLength) {
        const u32 bars = ((state >> 1) & 7u) + 1u;
        const u8 colour = bars == 1 ? kGreen : bars == 2 ? kLightBlue
                        : bars == 3 ? kPurple : bars == 4 ? kAmber
                        : bars == 5 ? kPink : bars == 6 ? kBrightPink
                        : bars == 7 ? kBrightMagenta : kBrightOrange;
        return Led{colour, false};
    }
    // Legacy top-left pattern bar state; the capability no longer sets
    // kLedPatternBar because the bars moved to the right column.
    if (state & opxy::pattern_notes::kLedPatternBar) {
        const bool high = (state & 2u) != 0;
        const bool playing = (state & 4u) != 0;
        if (high) return Led{kPink, playing};
        return Led{playing ? kLightBlue : kWhite, playing};
    }
    if (state & opxy::pattern_notes::kLedPerformancePercussion)
        return Led{(state & 256u) ? kWhite : kRed, (state & 4u) != 0};
    if (state & opxy::pattern_notes::kLedSceneOrder)
        return Led{(state & 2u) ? kLightBlue : kPurple, false};
    if (state & opxy::pattern_notes::kLedSceneQuant)
        return Led{(state & 2u) ? kGreen : kDimWhite, false};
    if (state & opxy::pattern_notes::kLedBrain)
        return Led{(state & 2u) ? kGreen : kAmber, false};
    if (state & opxy::pattern_notes::kLedQuant)
        return Led{(state & 2u) ? kGreen : kDimWhite, false};
    if (state & opxy::pattern_notes::kLedScale)
        return Led{(state & 2u) ? kGreen : kLightBlue, false};
    if (state & opxy::pattern_notes::kLedBlackKey)
        return Led{(state & 2u) ? kGreen
                  : (state & opxy::pattern_notes::kLedOutOfScale) ? kDimPurple
                  : kPurple, false};
    if (state & opxy::pattern_notes::kLedWhiteKey)
        return Led{(state & 2u) ? kGreen
                  : (state & opxy::pattern_notes::kLedOutOfScale) ? kDimWhite
                  : kWhite, false};
    if (state & opxy::pattern_notes::kLedPerformanceTape)
        return Led{(state & 256u) ? kWhite : kPurple, (state & 4u) != 0};
    if (state & opxy::pattern_notes::kLedPerformanceSendLow)
        return Led{kGreen, false};
    if (state & opxy::pattern_notes::kLedPerformanceSendHigh)
        return Led{kLightBlue, false};
    if (state & (opxy::pattern_notes::kLedPitchBendUp |
                 opxy::pattern_notes::kLedPitchBendDown))
        return Led{kGreen, (state & 4u) != 0};
    // Bit 23 (kLedUndo): the red Undo pad above the Clear pads. Bright red
    // when stock undo is available, dim red when it is not; pulsing while the
    // 0.4 s hold is armed.
    if (state & opxy::pattern_notes::kLedUndo)
        return Led{(state & 2u) ? kRed : kDimRed, (state & 4u) != 0};
    // Bit 6 (kLedClear, legacy alias kLedDrumMute): the dim amber Clear notes
    // and Clear parameters pads, pulsing while their 0.4 s hold is armed.
    if (state & opxy::pattern_notes::kLedClear)
        return Led{kDimAmber, (state & 4u) != 0};
    if (state & 16u) return Led{(state & 256u) ? kWhite : kAmber, (state & 4u) != 0};
    if (state & 32u) return Led{kRed, false};
    if (state & 8u) return Led{(state & 256u) ? kWhite : kLightBlue, false};
    if (state & 256u) return Led{recording ? kRed : kGreen, false};
    if (state & 2u) return Led{kLightBlue, false};
    if (state & opxy::pattern_notes::kLedOutOfScale) return Led{kOff, false};
    return Led{kWhite, false};
}

// One pad of the Pattern delete view: an existing pattern with notes is bright
// red, an existing empty pattern is amber, and a missing slot or create pad is
// dark. hold is pattern_delete_hold(): the held pad (track * 16 + pattern + 1)
// pulses once its 0.4 s delete hold is armed.
inline Led pattern_delete_led(const Grid& grid, u32 track, u32 pattern,
                              u32 hold = 0) {
    if (track >= 16 || pattern >= 16) return Led{kOff, false};
    if (pattern >= grid.counts[track]) return Led{kOff, false};
    const bool armed = hold == track * 16u + pattern + 1u;
    return Led{grid.notes[track][pattern] ? kRed : kAmber, armed};
}

// One pad of the Scene mode grid: green for the used current scene, purple for
// another used scene, off for an unused scene; a queued scene pulses green
// when current or purple otherwise. In delete view every used scene is red and
// pulsing.
inline Led scene_led(u32 state) {
    if (!(state & 1u)) return Led{kOff, false};
    if (state & opxy::pattern_notes::kLedSceneDelete) return Led{kRed, true};
    if (state & opxy::pattern_notes::kLedSceneQueued)
        return Led{(state & opxy::pattern_notes::kLedSceneCurrent) ? kGreen : kPurple, true};
    if (state & opxy::pattern_notes::kLedSceneCurrent) return Led{kGreen, false};
    if (state & opxy::pattern_notes::kLedSceneUsed) return Led{kPurple, false};
    return Led{kOff, false};
}

// Top row buttons, in Programmer mode: CC numbers. In Pattern view and Keys
// view the right column keeps the same controls: the top four buttons show the
// active pattern's length bars 1 to 4 (white, the active bar pulses light blue),
// or bars 5 to 8 in pink while a bar from 5 to 8 plays (the active bar pulses);
// an armed length target from the first tap turns every other bar pad dark and
// pulses only the target pad red until a second tap confirms it. The fifth and
// sixth are the FX I (light pink) and FX II (light blue) send buttons, the
// seventh is the amber mixer button, and the bottom is the red Shift pad. In
// Keys view those controls
// act on the XY's active track. Send 1, Send 2 and Mixer are dark in Keys
// expanded view and loopview, where column 8 has no fader view. The send or
// mixer button that is active (a latched fader page in Pattern view, or the
// column 8 send or volume view in Keys mode) pulses in its colour. Pressing
// Session while already in Pattern view opens Performance view. In Keys mode
// with a top corner (drum or keys page), the Left and Right arrows show the
// current top-corner page colour (arpeggiator purple, filter light blue).
namespace cc {
const u8 up = 91, down = 92, left = 93, right = 94;
const u8 session = 95, scene = 96, keys = 97, user = 98;
const u8 track_top = 89, track_step = 10, tracks = 8;
}

inline Led track_column_led(u32 index, u32 mode, u32 bars, u32 active_bar,
                            u32 length_hold = 0, bool keys_fader = true,
                            u32 active_fader = opxy::pattern_notes::kSendModeOff) {
    if (mode != opxy::pattern_notes::kModePatterns &&
        mode != opxy::pattern_notes::kModeKeys)
        return Led{kOff, false};
    if (index < 4) {
        // First-tap armed length target: only the target pad (bits 0..3) is
        // lit, red and pulsing, so the bar display does not look like playing
        // bars. Bit 4 records whether Shift was held for bars 5 to 8.
        const u32 pending = length_hold & 0x0fu;
        if (pending) {
            if (index != pending - 1) return Led{kOff, false};
            return Led{kRed, true};
        }
        const bool high = active_bar > 4;
        const u32 offset = high ? 4u : 0u;
        const u32 visible = bars > offset ? bars - offset : 0u;
        if (index >= visible) return Led{kOff, false};
        if (active_bar == offset + index + 1)
            return Led{high ? kPink : kLightBlue, true};
        return Led{high ? kPink : kWhite, false};
    }
    if (mode == opxy::pattern_notes::kModeKeys && !keys_fader)
        return index == 7 ? Led{kRed, false} : Led{kOff, false};
    if (index == 4)
        return Led{kLightPink, active_fader == opxy::pattern_notes::kSendModeFx1};
    if (index == 5)
        return Led{kLightBlue, active_fader == opxy::pattern_notes::kSendModeFx2};
    if (index == 6)
        return Led{kAmber, active_fader == opxy::pattern_notes::kSendModeVolume};
    return index == 7 ? Led{kRed, false} : Led{kOff, false};
}

inline u8 top_button_led(u32 number, u32 mode, u32 page, u32 bank,
                         u32 keys_corner = opxy::pattern_notes::kKeysCornerNone) {
    const auto patterns = opxy::pattern_notes::kModePatterns;
    if (number == cc::session)
        return mode == patterns ? kGreen
             : mode == opxy::pattern_notes::kModePerformance ? kAmber : kDimWhite;
    if (number == cc::scene) return mode == opxy::pattern_notes::kModeScenes ? kGreen : kDimWhite;
    if (number == cc::keys) return mode == opxy::pattern_notes::kModeKeys ? kGreen : kDimWhite;
    if (number == cc::user) return mode == opxy::pattern_notes::kModeSettings ? kGreen : kDimWhite;
    if (mode == opxy::pattern_notes::kModeKeys) {
        if (keys_corner != opxy::pattern_notes::kKeysCornerNone &&
            (number == cc::left || number == cc::right))
            return keys_corner_colour(keys_corner);
        return kOff;
    }
    if (mode != patterns) return kOff;
    if (number == cc::up) return page ? kDimWhite : kGreen;
    if (number == cc::down) return page ? kGreen : kDimWhite;
    if (number == cc::left) return bank ? kDimWhite : kGreen;
    if (number == cc::right) return bank ? kGreen : kDimWhite;
    return kOff;
}

// USB-MIDI event packets: 4 bytes each, packet header first. The header holds
// the cable in the high nibble and the CIN in the low nibble. Each SysEx message
// goes as three packets, as the pad took them on the device.
inline void led_packet(u8* out, u8 note, Led led) {
    out[0] = 0x09;
    out[1] = static_cast<u8>(led.pulse ? 0x92 : 0x90);
    out[2] = note;
    out[3] = led.value;
}
inline void cc_led_packet(u8* out, u8 controller, u8 value, bool pulse = false) {
    out[0] = 0x0b;
    out[1] = pulse ? 0xb2 : 0xb0;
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

}}}
