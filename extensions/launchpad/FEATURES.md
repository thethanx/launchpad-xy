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
- A pad just below the track's last pattern is dim amber. Press it to copy the
  last pattern, clear the copy, raise the track's pattern count and launch it.
- Pressing the pad of the track's current pattern toggles that track's mute in
  the current scene. Press it again to unmute.
- Pad colours:
  - Dark: the track does not hold the pattern.
  - Dim white: the pattern exists and has no notes.
  - Light blue: the pattern has notes on tracks 1 to 8.
  - Purple: the pattern has notes on tracks 9 to 16.
  - Pulsing green: the pattern is queued and waits for its launch boundary.
  - Solid green: the pattern is playing and has notes.
  - Dim yellow: the pattern is playing and has no notes.
  - Red: the pattern is current and its track is muted.
  - Dim amber: create and launch the next pattern.
- The active page and bank arrows are green. Inactive arrows are dim white.
- The right-column buttons (CC 89 top to CC 19 bottom) select tracks 1 to 8.
  The selected track is green and the others are dim white. The selected track
  is also written to stock's selected-track byte so stock routing and menus
  follow it.
- The active mode button is green and the other is dim white.

## Keys mode (Keys button)

- The 8x8 grid is an isomorphic note layout.
- The bottom-left pad is the root; pads to the right move up one scale degree.
  Each row above starts on the fourth scale degree above the row below (three
  scale degrees up).
- Chromatic scale moves one semitone per pad. Major and minor scales move one
  scale degree per pad.
- Up and Down arrows transpose Keys mode by one octave per press (12 semitones),
  inside MIDI 0 to 127 and octave limits -4 to +6.
- Root note selects C to B, or `brain` to use the Brain's stored song key.
- Scale selects `chromatic`, `major`, `minor`, or `brain` to use the Brain's
  mode name and seven-note set.
- If the Brain is not available, `brain` falls back to root C and chromatic
  scale.
- Pad presses use stock's normal live note path on the selected track. Notes
  record when that track is armed.
- Releasing a pad releases its mapped note. If several held pads map to the
  same pitch, the note plays until the last of them is released. Duplicate
  press or release messages are ignored. Changing track or mode releases any
  notes still held by the Launchpad.
- Notes outside MIDI 0 to 127 stay dark.
- Pad colours:
  - Green: root pitch class.
  - White: another note in the grid.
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

## Drum tracks in Keys mode

- A drum track replaces the grid with:
  - A 6-column by 4-row box at the bottom left for the 24 drum sample notes
    (MIDI 53 to 76).
  - A 4-column by 3-row group at the top left for the first 12 percussion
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

## Launch XY settings menu

- On the COM screen, click encoder 4 (key 13) to open the menu. The menu uses
  stock's `prefs_left_menu.svg` and `prefs_generic.svg` artwork and cursor
  boxes.
- Column 1 lists sections: `enable`, `quantize` and `keys mode`. The dark grey
  encoder (encoder 0) scrolls the sections.
- `enable` and `quantize` have no key column. The light grey or white encoder
  (encoders 2 and 3) changes the value directly. Their value box shows the value
  in black text in column 3.
- **Note:** the menu layout needs to be updated in future updates. The current
  menu keeps the earlier uncollapsed layout.
- `keys mode` uses the mid grey encoder (encoder 1) to select `root note` or
  `scale` in column 2. The light grey or white encoder changes the value in the
  light value box in column 3.
- Unused rows and SVG placeholders are hidden and blanked. No asterisks are
  used.
- Settings:
  - `enable`: Launch XY on or off. On by default. Off, pad notes, top controls
    and CC 108 to 123 behave as stock. Turning it off releases held notes,
    resets page, mode and octave, and blanks Launchpad LEDs.
  - `quantize`: `off`, `1/32` (default), `1/16`, `1/8`, `1/4`, `1/2`, `1 bar`,
    and `pat end`. Note divisions wait for the next boundary in the transport
    clock. `pat end` waits for the track's current pattern to wrap. A launch
    while stopped starts at once.
  - `root note`: `C` to `B` or `brain`. Default `C`.
  - `scale`: `chromatic`, `major`, `minor` or `brain`. Default `chromatic`.
- Settings are saved in `user/launchpad.cfg` on the XY (`OXLP` version 2).
  Version 1 files are read and migrated to `1/32`.
- M1 or a second encoder 4 click closes the menu and swallows its release.
  Any other key closes the menu and reaches stock, so track and mode keys work.
- While the menu is open, encoder turns and menu clicks go to a fake controller.
  Stock COM values cannot change.
- When the menu is closed, stock COM and System menus work unchanged.

## Firmware pieces

- `pattern_cc` (SDK capability): queues launch and create requests from the MIDI
  task, applies launch quantization, pastes one 33-byte scene record on the
  controller path, clears the track mute, and saves/loads Launch XY settings.
- `pattern_notes` (SDK capability): decodes Launchpad notes and top controls,
  maps Pattern view and Keys mode, handles drum and punch-in pads, volume
  slider, active note feedback, Brain notes, and the COM options menu. It adds
  eleven authenticated hook sites on stock OS 1.2.1.
- `pattern_notes` public API: page/bank/mode/selected track getters and setters,
  `key_state` and `key_states` for Keys LEDs, `settings_poll`, and Brain note
  help for drum tracks.
- `launchpad` extension: USB host driver, Programmer mode handshake, LEDs and
  button lights, and per-frame state reads. It reads all 64 Keys states in one
  call per frame.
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
- The stock System > MIDI menu is fixed in stock UI code, so Launch XY stays on
  the COM encoder 4 trigger.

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
