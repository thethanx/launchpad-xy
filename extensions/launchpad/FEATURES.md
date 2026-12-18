# Launch XY feature summary

This document lists the features built for the Launchpad Mini MK3 on the OP-XY.
The step-by-step user guide is in [LAUNCH_XY.md](LAUNCH_XY.md).

## Connection and display

- The XY hosts a Launchpad Mini MK3 on its USB-C port. No computer is needed.
- The extension claims interface 0 to keep stock's audio driver away, then uses
  interface 1 (MIDI streaming) for bulk OUT and IN endpoints.
- On connect, the extension sends Programmer mode and brightness 40.
- LEDs are sent as 4-byte USB-MIDI packets. Only changed pads and buttons are
  sent. One OUT transfer carries up to 16 messages per update.
- The extension never reads the pad's IN endpoint. Stock's MIDI path owns input.
- Pads use channel 1 status `0x90` for static light and channel 3 status `0x92`
  for pulsing light.

## Pattern view (Session button)

- Columns are tracks 1 to 8, left to right, on bank 1.
- Rows are patterns 1 to 8 on page 1, top to bottom.
- The Up and Down arrows select page 1 (patterns 1 to 8) and page 2 (patterns
  9 to 16).
- The Left and Right arrows select track bank 1 (tracks 1 to 8) and bank 2
  (tracks 9 to 16). Bank 2 uses the same eight columns for tracks 9 to 16.
- The page and bank start at their first positions when the pad connects.
- A pad press launches that track's pattern. The launch follows the selected
  quantization in `pattern_cc`.
- The XY screen does not move and the transport does not stop.
- A pattern the track does not hold is ignored. Value clamping cannot select a
  wrong pattern.
- A pad just below the track's last pattern is dim white. Press it to copy the
  last pattern, clear the copy, raise the track's pattern count and launch it.
- Pressing a playing pad does not mute it.
- Pad colours:
  - Dark: the track does not hold the pattern, or the pattern is empty.
  - Light blue: the pattern has notes on tracks 1 to 8.
  - Purple: the pattern has notes on tracks 9 to 16.
  - Pulsing light blue or purple: the pattern is queued or playing.
  - Amber: the track is muted. All existing pattern pads in the track are amber; a queued or playing one pulses amber.
  - Dim white: create and launch the next pattern.
- A pattern change keeps its track muted. Only the mute control changes the mute.
- The active page and bank arrows are green. Inactive arrows are dim white.
- In Pattern view the right-column buttons have their own functions:
  - Top four, off unless a pattern pad is held: while held they show that
    pattern's length bars 1 to 4, top button is bar 1. The bar playing now
    pulses white. Hold a pattern pad and press a bar button, or hold a bar
    button and press a pattern pad.
  - Sixth, amber: hold it and press a pattern pad to mute or unmute that track
    in the current scene.
  - Bottom, red: hold it and press a pattern pad to delete that pattern. The
    last pattern cannot be deleted.
- The active mode button is green and the other mode buttons are dim white.

## Keys mode (Keys button)

- The 8x8 grid is an isomorphic note layout.
- The bottom-left pad is the root; pads to the right move up one scale degree.
  Each row above starts on the fourth scale degree above the row below (three
  scale degrees up).
- Chromatic scale moves one semitone per pad. Major and minor scales move one
  scale degree per pad.
- Each track keeps its own Keys octave. Up and Down arrows transpose the selected
  track by one octave per press (12 semitones), inside MIDI 0 to 127 and octave
  limits -4 to +6. Track 3 starts one octave down; other tracks start at 0.
- Root note selects C to B. Scale selects `chromatic` or the seven Brain mode
  names `major`, `dorian`, `phrygian`, `lydian`, `mixolydian`, `minor` and `locrian`.
- `Brain` is one setting that replaces both root and scale. When it is on, both
  follow the Brain's stored song key and resolved mode. Selecting a root key or
  scale pad turns Brain off and uses the manual root and scale.
- If the Brain is not available, Brain falls back to root C and chromatic scale.
- Pad presses use stock's normal live note path on the selected track. Notes
  record when that track is armed.
- Releasing a pad releases its mapped note. If several held pads map to the
  same pitch, the note plays until the last of them is released. Duplicate
  press or release messages are ignored. Changing track or mode releases any
  notes still held by the Launchpad.
- Notes outside MIDI 0 to 127 stay dark.
- Pad colours:
  - Light blue: root pitch class.
  - White: another note in the grid.
  - Dim white: with scale `chromatic`: a note outside the XY Brain's current
    scale.
  - Red: that note is actively playing on the selected track. This includes
    sequenced notes from the XY and live notes.
  - Light blue: drum pad on a drum track.
  - White flash: that drum note is actively playing.
  - Amber: punch-in FX pad.
  - Pulsing amber: punch-in FX pad held.
  - Red: muted drum pad.
- Active note feedback reads stock's per-track note gate map. It is not an
  audio envelope reading.
- Left and Right arrows do nothing in Keys mode.
- In Keys mode the right column selects tracks 1 to 8: CC 89 (top) is track 1
  and CC 19 (bottom) is track 8. The selected track is green and the others
  are dim white. Stock's selected-track byte follows it so routing and menus
  follow the selection.

## Drum tracks in Keys mode

- A drum track replaces the grid with:
  - A 6-column by 4-row box at the bottom left for the 24 drum sample notes
    (MIDI 53 to 76).
  - A 6-column by 2-row group at the top left for the first 12 percussion
    punch-in FX (MIDI 53 to 64 on track 9).
  - An 8-pad volume slider in the rightmost column (column 7).
- Drum sample notes stay chromatic while Launch XY is on. Stock's Brain map does
  not transpose them.
- A punch-in FX press routes to track 9 and releases there. Hold a pad to run
  the effect; it pulses amber while held.
- The volume slider levels are, from top to bottom:
  `+6 dB`, `+4 dB`, `+2 dB`, `0 dB` (default), `-4 dB`, `-8 dB`, `-16 dB`,
  and off/muted (`-30 dB` floor).
- Hold one or more drum pads, then press a slider pad to set every held pad to
  that level. The slider writes each drum key's stock level byte, marks the
  project changed and publishes each key.
- The slider shows the last held pad's current level in bright purple. Other
  slider pads are dim purple.
- Hold only muted drum pads and press the bottom slider pad to return them all
  to 0 dB. Hold any unmuted pad and press the bottom pad to mute all held pads.
- A muted drum pad is red, even while its note plays. Its live hit is silenced;
  sequenced hits use the stored -30 dB level.
- The volume level is saved in the project with each drum key.

## User settings mode (User button)

- The User button selects a pad settings grid. Pads are counted from the top:
  - Row 2 has the white keys `C D E F G A B` in columns 0 to 6.
  - Row 1 has the black keys in one group of five: `C#` and `D#` in columns 1
    and 2, `F#`, `G#` and `A#` in columns 3 to 5, and `Brain` at top-right
    (column 7). Gaps at columns 0 and 6 are dark.
  - Row 3 columns 0 to 7 are `chromatic` first, then the seven modes: `major`,
    `dorian`, `phrygian`, `lydian`, `mixolydian`, `minor`, `locrian`.
  - Row 6 columns 0 to 7 are launch quantization: `off`, `1/32`, `1/16`, `1/8`,
    `1/4`, `1/2`, `1 bar`, `pattern`.
  - Bottom-left (row 8, column 0) toggles Launch XY on or off.
  - Other pads are dark and do nothing.
- Pressing a root key sets the root note and turns Brain off. Pressing a scale
  pad sets the scale and turns Brain off. Pressing `Brain` turns Brain on and
  replaces both root and scale with the Brain's current root and scale. Pressing
  quantization sets the launch timing. Pressing enable toggles Launch XY.
- The selected root, scale and quantization pads are green; the `Brain` pad is
  green when Brain is on. While Brain is on, the root and scale pads are not
  selected. White keys are white, black keys purple, scale pads light blue,
  quantization pads dim white, `Brain` amber, and enable green when on or red
  when off.
- Each selection shows a centered popup for about 2 seconds, for example `root note: C`,
  `scale: dorian`, `key/scale: brain`, `launch quantization: 1/8` or
  `launch XY: off`. Quick presses apply in order; leaving settings mode clears
  queued actions. The enable pad toggles Launch XY after settings load.
- Turning Launch XY off releases held notes, resets page, bank and the per-track
  Keys octaves (track 3 starts one octave down again), and keeps the User
  settings panel lit so the enable pad can turn it back on.
  Other modes blank Launchpad LEDs while Launch XY is off, except the User
  button stays dim white so settings can be opened again.
- The right-column track LEDs are dark in User settings mode.
- Settings are saved in `user/launchpad.cfg` on the XY (`OXLP` version 3).
  Version 2 files migrate old Brain root/scale values to the Brain setting.
  Version 1 files are read and migrated to `1/32`.
- The stock COM and System menus are not changed or hooked.

## Firmware pieces

- `pattern_cc` (SDK capability): queues launch and create requests from the MIDI
  task, applies launch quantization, pastes one 33-byte scene record on the
  controller path, keeps the track mute across pattern changes, and
  saves/loads Launch XY settings.
- `pattern_notes` (SDK capability): decodes Launchpad notes and top controls,
  maps Pattern view, Keys mode and User settings mode, handles drum and
  punch-in pads, volume slider, active note feedback, Brain notes, scale masks
  and stock popup feedback. It adds five authenticated hook sites on stock OS
  1.2.1.
- `pattern_notes` public API: page/bank/mode/selected track getters and setters,
  `key_state` and `key_states` for Keys and User settings LEDs, `held_pattern`,
  `pattern_bars` and `pattern_playing_bar` for Pattern view length LEDs,
  `settings_poll`, and Brain note help for drum tracks.
- `launchpad` extension: USB host driver, Programmer mode handshake, LEDs and
  button lights, and per-frame state reads. It reads all 64 Keys or User
  settings states in one call per frame.
- Off, `pattern_notes` leaves stock records unchanged and `pattern_cc` ignores
  CC 108 to 123. Both capabilities are only linked when an extension names them.

## Limits and side effects

- Keys mode selects tracks 1 to 8 only. Tracks 9 to 16 are available in Pattern
  view through the Right arrow bank.
- While Launch XY is on, any MIDI input on channel 1 that sends a note in the
  grid range (11 to 88), or CC 19 to 97 with a nonzero value, is taken, not only
  the Launchpad.
- Channel 1 note-on messages in the grid range are silenced in Pattern view and
  rewritten in Keys mode.
- Active note feedback follows note gates, not audio release tails. Short hits
  between display updates can be missed.
- Launch XY settings are on the Launchpad's User button, not in the XY's COM or
  System menus.

## Files

- `extension.cpp`: USB driver, Programmer mode, LED updates.
- `launchpad.hpp`: palette, pad/button packets, grid and Keys LED rules.
- `tests/launchpad.cpp`: host test for the extension.
- `LAUNCH_XY.md`: full user guide.
- `README.md`: short user guide.
- SDK `sdk/include/opxy/pattern_notes.hpp` and
  `sdk/platform/opxy-1.2.1/pattern_notes.*`: `pattern_notes` capability.
- SDK `sdk/platform/opxy-1.2.1/pattern_cc.*`: launch queue, quantization and
  settings storage.
