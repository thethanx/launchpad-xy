# Launch XY

Launch XY turns a Launchpad Mini MK3, plugged into the OP-XY's USB-C port, into a
controller for the XY's patterns and notes. The XY hosts the pad directly. No
computer is in the chain.

The pad runs in Programmer mode, with brightness 40. Launch XY has two modes:

- **Pattern view** (Session button): launch and create patterns.
- **Keys mode** (Keys button): play an isomorphic 8x8 note grid.

## Pad and buttons

The 8x8 grid sends MIDI notes on channel 1. Column 0 is the left column; row 0
is the top row. The top row sends notes 81 to 88, and the bottom row 11 to 18.

The top row buttons send control changes on channel 1:

| Button | CC |
| --- | --- |
| Arrow up | 91 |
| Arrow down | 92 |
| Arrow left | 93 |
| Arrow right | 94 |
| Session | 95 |
| Drums | 96 |
| Keys | 97 |
| User | 98 |

Session selects Pattern view. Keys selects Keys mode. The active mode button is
green; the other is dim white.

## Pattern view

Columns are tracks 1 to 8, left to right, on bank 1. Rows are patterns 1 to 8
on page 1, and patterns 9 to 16 on page 2, top to bottom.

Press the Right arrow to select tracks 9 to 16 (bank 2); the same columns are
then tracks 9 to 16, left to right. Press the Left arrow to return to tracks 1
to 8. The active bank's arrow is green; the other is dim white. The bank starts
on tracks 1 to 8 when the pad connects.

Pad colours:

| Colour | Meaning |
| --- | --- |
| Dark | The track does not hold this pattern. A press does nothing. |
| Dim white | The pattern exists and has no notes. |
| Light blue | The pattern on tracks 1 to 8 exists and has notes. |
| Purple | The pattern on tracks 9 to 16 exists and has notes. |
| Pulsing green | The pattern is queued and waits for its launch boundary. |
| Solid green | The pattern is playing now and has notes. |
| Dim yellow | The pattern is playing now and has no notes (it plays silence). |
| Red | The pattern is current and its track is muted. |
| Dim amber | Press to create and launch the track's next pattern. |

The dim amber create pad sits just below the track's last pattern. If the last
pattern is on page 1, the create pad is on page 1; otherwise it is on page 2
(patterns 9 to 16). It does not appear when the track holds 16 patterns. A press
copies the last pattern into the next slot, clears its notes, raises the count,
marks the project changed and launches the new empty pattern.

The Up arrow selects page 1 (patterns 1 to 8). The Down arrow selects page 2
(patterns 9 to 16). The active page's arrow is green; the other is dim white.
The page starts at page 1 when the pad connects. The Left and Right arrows
select the track bank as above.

Press a pad to launch that track's pattern. The XY screen does not change, the
transport does not stop, and a pattern the track does not hold is ignored. The
launch writes the current scene, so it saves with the project.

Press the pad of the track's current pattern to toggle that track's mute in the
current scene. Press it again to unmute. A launch of another pattern on a muted
track keeps the track muted; selecting a new pattern on a muted track unmutes it.

## Keys mode

The grid is isomorphic. The bottom-left pad is the root; pads move to the right
from there. Each row above starts 4 scale degrees above the row below it, so
pitch classes repeat across the grid.

With scale set to `chromatic`, each pad is one semitone above its left
neighbour. For root C the bottom row is C, C#, D, D#, E, F, F#, G, and the row
above starts on F.

With scale set to `major` or `minor`, pads move by scale degrees: one pad right
is the next scale degree, and one row up is 3 scale degrees, so each row starts
on the 4th scale degree above the root. For root C, the row above starts on F.
The root is the bottom-left pad, and scale notes wrap into higher octaves
across the grid.

Up and Down arrows transpose Keys mode by one octave per press (12 semitones).
Notes that fall outside MIDI 0 to 127 turn dark.

Pad colours:

| Colour | Meaning |
| --- | --- |
| Green | Root pitch class |
| White | Another note in the grid, or a drum pad while its note plays |
| Red | Note actively playing on the selected track |
| Light blue | Drum pad on a drum track (6x4 box, bottom left) |
| Amber | Punch-in FX pad on a drum track (4x3 group, top left) |
| Pulsing amber | Punch-in FX pad held (effect active) |
| Dark | Note outside the grid, drum box, punch-in group or MIDI 0 to 127 |

The right column selects the track for Keys mode: the top button (CC 89) is
track 1, and each button below is the next track down to track 8 (CC 19). The
selected track button is green; the others are dim white. In Pattern view the
Left and Right arrows select the track bank instead.

Press a pad to play its mapped note on the selected track; release to release
it. If several held pads map to the same note, it plays until the last of them
is released. Duplicate press or release messages are ignored. Notes use the
XY's normal live MIDI note path, so they sound on the selected instrument track
and record when that track is armed. Any note actively playing
on the selected track, whether from the XY or from the pad, turns its pad red.
If you change mode while holding a pad, releasing that pad still releases the
same mapped note.

When the selected track is a drum track, Keys mode replaces the grid with a
6-column by 4-row box of light-blue pads in the bottom-left corner. The 24 pads
play the 24 drum sample notes, MIDI 53 to 76. A drum pad flashes white while
its note plays. A 4-column by 3-row group of amber pads in the top-left corner
triggers the first 12 percussion punch-in FX (MIDI 53 to 64 on the punch-in FX
track). Hold a pad to run its effect and release it to stop; the pad pulses
amber while held.

The farthest right column (column 7) is a dim purple volume slider for the
drum pads. It has 8 pads from top to bottom:

| Pad from top | Volume |
| --- | --- |
| 1 (top) | +6 dB |
| 2 | +4 dB |
| 3 | +2 dB |
| 4 (default) | 0 dB (the sample's default volume) |
| 5 | -4 dB |
| 6 | -8 dB |
| 7 | -16 dB |
| 8 (bottom) | Off / muted |

Hold one or more drum pads, then press a pad in the volume slider to set the
volume of every held drum pad. The slider pad for the last held pad's volume is
bright purple; the others are dim purple. The level is saved in the project
with each drum key and plays on new hits.

A drum pad at the bottom (off) volume is red to show it is silenced (even when
its note plays), and its live hit sends no note. Hold only muted (red) drum
pads and tap the bottom slider pad again to return them all to the default
0 dB volume. Hold any pad that is not muted and tap the bottom slider pad to
mute all held pads. The rest of the grid is dark and plays nothing.

## Launch XY settings

On the COM screen, click encoder 4 to open the Launch XY menu. It uses the
same stock artwork and cursor boxes as the System and Devices menus:

- **Column 1, sections** (dark grey encoder): `enable`, `quantize` and
  `keys mode`. The stock outline box marks the selected section.
- **Enable and quantize**: no submenu. The light grey or white encoder changes
  the value directly; the key column is hidden and the value box shows it in
  black text in column 3. **Note:** the menu layout needs to be updated in
  future updates; the current menu keeps the earlier uncollapsed layout.
- **Keys mode settings** (mid grey encoder): `root note` then `scale` in column
  2, marked by the dark key box. The light grey or white encoder changes the
  selected value, shown in black text in the light value box in column 3. Turn
  right for the next value and left for the previous value. No asterisks are
  used, and unused rows are blank.

The values are:

- `enable`: Launch XY on or off. On by default. Off, pad notes, the top
  controls and CC 108 to 123 behave as stock. Turning it off releases held
  notes, resets page, mode and octave, and blanks the Launchpad LEDs.
- `quantize`: launch timing. Choices are `off`, `1/32`, `1/16`, `1/8`, `1/4`,
  `1/2`, `1 bar` and `pat end`. Default: `1/32`. `off` starts every launch at
  once, even while playing. Note divisions wait for the next boundary of that
  division in the transport clock. `pat end` waits for the track's current
  pattern to wrap and finish. A launch pressed while stopped starts at once.
- `root note`: Keys root pitch class `C` to `B`, or `brain`. Default: `C`.
- `scale`: Keys scale `chromatic`, `major`, `minor` or `brain`. Default:
  `chromatic`.

On a drum track the bottom-left 6x4 drum pads always play their chromatic
notes 53 to 76. They are not tonal and are not locked to the scale or Brain.

M1 or a second encoder 4 click closes the menu. Any other key, such as a track
or mode key, closes the menu and reaches stock, so it switches to that screen
and the menu disappears. While open, encoder turns drive sections, rows and
values and stock COM values cannot change. When closed, the stock COM and
System menus work as normal. The Brain choice reads the Brain track's stored
key and scale live (for example `brain D` and `brain dorian`).

`brain` follows the XY Brain track. Root `brain` uses the Brain's stored song
key. Scale `brain` uses the Brain's resolved mode from stock's parent scale and
family, with the same seven notes stock's Brain uses, so Keys mode plays the
same notes as the Brain. If the Brain is not available, root falls back to C
and scale falls back to chromatic.

Settings are saved in `user/launchpad.cfg` on the XY and load when the project
loads. Settings files from the earlier version 1 are read and migrated to launch
quantization `1/32`.

## Limits

- Keys mode selects tracks 1 to 8 only. Tracks 9 to 16 are available in
  Pattern view through the Right arrow track bank.
- The volume slider changes the stock drum keys' gain for all held drum pads.
  For a muted pad, live Launchpad hits are silenced; sequenced hits use the
  stored -30 dB level.
- While Launch XY is on, any MIDI input on channel 1 that sends a note in the
  grid range (11 to 88), or CC 91 to 97 with a nonzero value, is taken, not only
  the Launchpad. With Launch XY off, MIDI behaves as stock.
- The stock System > MIDI menu is fixed in stock UI code, so Launch XY stays on
  the COM encoder 4 trigger.

## Firmware pieces

The extension turns on the `pattern_cc` and `pattern_notes` build capabilities.

- `pattern_cc` queues launch and create requests from the MIDI task, applies
  launch quantization, pastes one 33-byte scene record on the controller path,
  clears the track mute, and persists the Launch XY settings.
- `pattern_notes` decodes the Launchpad notes and top controls. In Pattern view
  it silences pad notes, toggles mute, creates or queues patterns, and switches
  pages and track banks (tracks 1 to 8 or 9 to 16). In Keys mode it maps pad
  notes and releases to MIDI notes for stock's live note path on the selected
  track, shifts octaves with the arrows, detects drum tracks for the 6x4 drum
  pad box, 4x3 punch-in FX group and right-column volume slider, writes and
  publishes the drum key's level byte for the slider, keeps drum sample notes
  chromatic past stock's Brain map, and reads the Brain's root and scale. It
  also opens and drives the stock Launch XY selector from the COM screen.
- The Launchpad extension drives the USB host, sends Programmer mode, brightness
  and LED changes, and reads the page, mode, Keys pad state and grid for the
  LEDs. It never reads the pad's IN endpoint.
