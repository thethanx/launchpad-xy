# Launch XY

Launch XY turns a Launchpad Mini MK3, plugged into the OP-XY's USB-C port, into a
controller for the XY's patterns and notes. The XY hosts the pad directly. No
computer is in the chain.

The pad runs in Programmer mode, with brightness 40. Launch XY has three modes:

- **Pattern view** (Session button): launch and create patterns.
- **Keys mode** (Keys button): play an isomorphic 8x8 note grid.
- **User settings mode** (User button): set root note, scale, launch
  quantization and Launch XY enable with the pads.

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

Session selects Pattern view. Keys selects Keys mode. User selects User settings
mode. The active mode button is green; the other two are dim white.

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
| Dark | The track does not hold this pattern, or the pattern is empty. A press on a pattern the track does not hold does nothing. |
| Light blue | The pattern on tracks 1 to 8 exists and has notes. |
| Purple | The pattern on tracks 9 to 16 exists and has notes. |
| Pulsing light blue or purple | The pattern is queued or playing now and keeps its colour. |
| Amber | The pattern's track is muted. All existing patterns on a muted track are amber. |
| Pulsing amber | The pattern is queued or playing on a muted track. |
| Dim white | Press to create and launch the track's next pattern. |

The dim white create pad sits just below the track's last pattern. If the last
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

Pressing a playing pad does not mute it. In Pattern view the right column has
its own controls:

| Button from top | Colour | Function in Pattern view |
| --- | --- | --- |
| 1 | Off | Bar 1 length; white when a pattern pad is held |
| 2 | Off | Bar 2 length; white when a pattern pad is held |
| 3 | Off | Bar 3 length; white when a pattern pad is held |
| 4 | Off | Bar 4 length; white when a pattern pad is held |
| 5 | Dark | None |
| 6 | Amber | Hold to mute or unmute a pressed pattern's track |
| 7 | Dark | None |
| 8 (bottom) | Red | Hold to delete a pressed pattern |

The top four buttons are off unless you hold a pattern pad. While you hold a
pattern pad, they show that pattern's loop length: bars 1 to the pattern's
length are white, and the bar playing now pulses white. If the pattern is one
bar long, only the top button is lit and it pulses while the pattern plays.
If the pattern is four bars long, the bar playing now pulses and the other bars
stay white.

To set a pattern's length, hold a pattern pad and press a bar button (or hold
a bar button and press a pattern pad). To mute or unmute a track in the current
scene, hold the amber button and press a pattern pad. Mutes apply to the whole
track: while a track is muted, all its existing pattern pads are amber (the
queued or playing one pulses amber). A pattern change keeps the track muted;
only the amber mute control changes the mute. To delete a pattern, hold the red
bottom button and press the pattern pad. The last pattern on a track cannot be
deleted. Deleting a pattern shifts later patterns down and updates the scenes.

## Keys mode

The grid is isomorphic. The bottom-left pad is the root; pads move to the right
from there. Each row above starts 4 scale degrees above the row below it, so
pitch classes repeat across the grid.

With scale set to `chromatic`, each pad is one semitone above its left
neighbour. For root C the bottom row is C, C#, D, D#, E, F, F#, G, and the row
above starts on F. The root pad is light blue. Notes in the XY Brain's current
scale are bright white and other notes are dim white. If the Brain scale is not
available, the other notes stay white.

With scale set to `major`, `dorian`, `phrygian`, `lydian`, `mixolydian`, `minor` or
`locrian`, pads move by scale degrees: one pad right is the next scale degree,
and one row up is 3 scale degrees, so each row starts on the 4th scale degree
above the root. For root C, the row above starts on F. The root is the
bottom-left pad, and scale notes wrap into higher octaves across the grid.

Each track keeps its own Keys octave. Up and Down arrows transpose the selected
track by one octave per press (12 semitones). Track 3 starts one octave down;
tracks 1, 2 and 4 to 8 start at the normal octave. Notes that fall outside MIDI
0 to 127 turn dark.

Pad colours:

| Colour | Meaning |
| --- | --- |
| Light blue | Root pitch class |
| White | Another note in the grid, or a drum pad while its note plays |
| Dim white | With scale `chromatic`: a note outside the XY Brain's current scale |
| Red | Note actively playing on the selected track |
| Light blue | Drum pad on a drum track (6x4 box, bottom left) |
| Amber | Punch-in FX pad on a drum track (6x2 group, top left) |
| Pulsing amber | Punch-in FX pad held (effect active) |
| Dark | Note outside the grid, drum box, punch-in group or MIDI 0 to 127 |

The right column selects the track in Keys mode: the top button (CC 89) is
track 1, and each button below is the next track down to track 8 (CC 19). The
selected track button is green; the others are dim white. In Pattern view the
right column sets length, mute and delete, and the Left and Right arrows select
the track bank instead.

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
its note plays. A 6-column by 2-row group of amber pads in the top-left corner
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

## User settings mode

Press the User button to open the pad settings grid. Pad rows are counted from
the top:

| Row | Pads |
| --- | --- |
| 1 (top) | Black keys in one group of five: `C#` and `D#` (columns 2 and 3), `F#`, `G#` and `A#` (columns 4 to 6), `Brain` (column 8, far top-right); columns 1 and 7 are dark gaps |
| 2 | White keys `C D E F G A B` in columns 1 to 7; column 8 is dark |
| 3 | `chromatic` first, then `major`, `dorian`, `phrygian`, `lydian`, `mixolydian`, `minor`, `locrian` in columns 1 to 8 |
| 4 | Dark |
| 6 | Launch quantization `off`, `1/32`, `1/16`, `1/8`, `1/4`, `1/2`, `1 bar`, `pattern` in columns 1 to 8 |
| 8 (bottom) | Launch XY enable toggle at column 1; other pads dark |

Press a white or black key to set the root note and turn Brain off. Press a
scale pad to set the scale and turn Brain off. Press `Brain` to turn Brain on;
it replaces both root and scale with the Brain's current root and scale. Press a
quantization pad to set the launch timing. Press the bottom-left pad to turn
Launch XY on or off.

Colours: the selected root key, scale pad and quantization pad are green; the
`Brain` pad is green when Brain is on. While Brain is on, the root and scale
pads are not selected. White keys are white, black keys purple, scale pads
light blue, quantization pads dim white, `Brain` amber, and the enable pad green
when on or red when off. All other pads are dark.

Each selection shows a centered popup on the XY screen for about 2 seconds, such as
`root note: C`, `scale: dorian`, `key/scale: brain`, `launch quantization: 1/8`
or `launch XY: off`. Quick presses apply in order; leaving settings mode clears
queued actions. The enable pad toggles Launch XY after settings load.

Launch quantization choices are `off`, `1/32` (default), `1/16`, `1/8`, `1/4`,
`1/2`, `1 bar` and `pattern`. `off` starts every launch at once, even while
playing. Note divisions wait for the next boundary of that division in the
transport clock. `pattern` waits for the track's current pattern to wrap and
finish. A launch pressed while stopped starts at once.

Root note choices are `C` to `B`. Scale choices are `chromatic`, `major`,
`dorian`, `phrygian`, `lydian`, `mixolydian`, `minor` and `locrian`. `Brain` is one
separate setting that replaces both root and scale. Default: root `C`, scale
`chromatic`, Brain off.

Turning Launch XY off releases held notes, resets page, bank and the per-track
Keys octaves (track 3 starts one octave down again), and keeps the settings
panel lit so the enable pad can turn it on again. Other
modes blank the Launchpad LEDs while Launch XY is off, except the User button
stays dim white so settings can be opened again. The right-column track LEDs
are dark in settings mode. On a drum track the
bottom-left 6x4 drum pads always play their chromatic notes 53 to 76. They are
not tonal and are not locked to the scale or Brain.

Brain follows the XY Brain track. When Brain is on, both root and scale follow
the Brain's stored song key and resolved mode from stock's parent scale and
family, with the same seven notes stock's Brain uses, so Keys mode plays the
same notes as the Brain. Selecting a root key or scale pad turns Brain off and
uses the manual root and scale. If the Brain is not available, Brain falls back
to root C and chromatic scale.

Settings are saved in `user/launchpad.cfg` on the XY and load when the project
loads. Version 2 files migrate old Brain root/scale values to the Brain setting.
Version 1 files are read and migrated to launch quantization `1/32`.

## Limits

- Keys mode selects tracks 1 to 8 only. Tracks 9 to 16 are available in
  Pattern view through the Right arrow track bank.
- The volume slider changes the stock drum keys' gain for all held drum pads.
  For a muted pad, live Launchpad hits are silenced; sequenced hits use the
  stored -30 dB level.
- While Launch XY is on, any MIDI input on channel 1 that sends a note in the
  grid range (11 to 88), or CC 91 to 98 with a nonzero value, is taken, not only
  the Launchpad. With Launch XY off, MIDI behaves as stock, except User (CC 98)
  can still open settings mode to re-enable Launch XY.
- Launch XY settings are on the Launchpad's User button, not in the XY's COM or
  System menus.

## Firmware pieces

The extension turns on the `pattern_cc` and `pattern_notes` build capabilities.

- `pattern_cc` queues launch, create, delete and length requests from the MIDI
  task, applies launch quantization, pastes one 33-byte scene record on the
  controller path, keeps the track mute across pattern changes, and persists
  the Launch XY settings.
- `pattern_notes` decodes the Launchpad notes and top controls. In Pattern view
  it silences pad notes, creates, deletes, mutes or sets pattern length, and
  switches pages and track banks (tracks 1 to 8 or 9 to 16). In Keys mode it
  maps pad notes and releases to MIDI notes for stock's live note path on the
  selected track, shifts that track's octave with the arrows, detects drum
  tracks for the 6x4 drum pad box, 6x2 punch-in FX group and right-column
  volume slider, writes
  and publishes the drum key's level byte for the slider, keeps drum sample
  notes chromatic past stock's Brain map, and reads the Brain's root and scale.
  In
  User settings mode it maps piano root keys, scales, Brain, quantization and
  enable pads, and applies queued settings on the controller path with stock
  popups.
- The Launchpad extension drives the USB host, sends Programmer mode, brightness
  and LED changes, and reads the page, mode, Keys or User pad state and grid for
  the LEDs. It never reads the pad's IN endpoint.
