# Launch XY

Launch XY turns a Launchpad Mini MK3, plugged into the OP-XY's USB-C port, into a
controller for the XY's patterns and notes. The XY hosts the pad directly. No
computer is in the chain.

The pad runs in Programmer mode, with brightness 40. Launch XY has five modes:

- **Pattern view** (Session button): launch and create patterns.
- **Performance page** (release Session while already in Pattern view): punch-in
  effects, tape keys and sends.
- **Scene mode** (the Drums button between Session and Keys, green scene
  button): all 64 pads become scenes 1 to 64; press a pad to select that scene.
- **Keys mode** (Keys button): play an isomorphic 8x8 note grid; press Keys again on an instrument track for the hybrid layout.
- **User settings mode** (User button): set root note, scale, launch
  quantization, new pattern length, scene launch quantization, scene order and
  Launch XY enable with the pads.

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
| Scene (Drums) | 96 |
| Keys | 97 |
| User | 98 |

Session switches mode when you release it. Releasing Session in Pattern view
opens the Performance page; releasing it in Performance returns to Pattern
view; releasing it from another mode selects Pattern view. Holding Session
0.5 s in Pattern view enters the Pattern delete view. The scene button (Drums)
selects Scene mode; it is green when active, like the other mode buttons. Keys
selects Keys mode. User selects User settings mode.
The active Session, Scene, Keys and User buttons are green; the other mode
buttons are dim white.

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
| Pulsing dim white | An empty pattern is playing now. |
| Light blue | The pattern on tracks 1 to 8 exists and has notes. |
| Purple | The pattern on tracks 9 to 16 exists and has notes. |
| Pulsing light blue or purple | The pattern is queued or playing now and keeps its colour. |
| Red | The track is muted: its whole grid column is red, including empty, missing and create pads. |
| Pulsing red | The pattern is queued or playing on a muted track. |
| Dim white | Press to create and launch the track's next pattern (when not muted). |

The dim white create pad sits just below the track's last pattern. If the last
pattern is on page 1, the create pad is on page 1; otherwise it is on page 2
(patterns 9 to 16). It does not appear when the track holds 16 patterns. A press
copies the last pattern into the next slot, clears its notes, sets its length
to the new pattern length setting (1 to 4 bars), raises the count, marks the
project changed and launches the new empty pattern.

To copy a pattern, hold down the pad of a used pattern and press an empty pad
in the same track. The empty pad can be an existing empty pattern or the create
pad below the last pattern; the copy fills it without launching or creating an
empty pattern first. Release the held source pad to end the copy chord. A
non-empty pad is not overwritten; it launches normally.

The Up arrow selects page 1 (patterns 1 to 8). The Down arrow selects page 2
(patterns 9 to 16). The active page's arrow is green; the other is dim white.
The page starts at page 1 when the pad connects. The Left and Right arrows
select the track bank as above.

Press a pad to launch that track's pattern. The XY screen does not change, the
transport does not stop, and a pattern the track does not hold is ignored. The
launch writes the current scene, so it saves with the project.

The active pattern is the last pattern you triggered on the pad for this
project, or the pattern currently playing on the XY's selected track. Pressing a
playing pad does not mute it.

In Pattern view the right column is the track column:

| Button from top | Colour | Function in Pattern view |
| --- | --- | --- |
| 1 | White | Bar 1 of the active pattern; press to set 1 bar |
| 2 | White | Bar 2 of the active pattern; press to set 2 bars |
| 3 | White | Bar 3 of the active pattern; press to set 3 bars |
| 4 | White | Bar 4 of the active pattern; press to set 4 bars |
| 5 | Green | Hold for the Send 1 (FX I) fader |
| 6 | Light blue | Hold for the Send 2 (FX II) fader |
| 7 | Amber | Hold for the mixer: track volume faders with mute pads on the bottom row. A tap does not change a mute |
| 8 (bottom) | Purple | Pattern select: hold and tap a pattern to select it without launching; a press closes a latched fader page. Holding Session 0.5 s enters the Pattern delete view |

The top four buttons always show the active pattern's loop length, with no
pad held: bars 1 to the pattern's length are white, and the bar playing now
pulses light blue. If there is no active pattern, they are dark. If the pattern
is one bar long, only the top button is lit and it pulses while the pattern
plays. If it is four bars long, the bar playing now pulses and the other bars
stay white. Press a bar button to set the active pattern's length; holding a
pattern pad and pressing a bar button, or holding a bar button and pressing a
pattern pad, still sets that pattern's length.

Hold the amber mixer button to bring up the mixer. Every track column becomes
a volume fader for the eight tracks in the current bank. The seven level rows
match the XY mixer's linear Q31 volume (0 to full scale) instead of the old dB
table:

- The seventh row from the top (just above the mute pad) is the lowest level.
- Each row up is an equal linear step.
- The top row is maximum volume.
- The XY default volume sits on the third row from the top, leaving two rows
  above it.
- The very bottom row toggles that track's mute: dim red when unmuted, bright
  red when muted.

Press a fader pad to set that track's volume. The rows below the level are dim
white and the current level is light blue. Press the bottom mute pad to mute or
unmute that track. Release the mixer button to return to the pattern pads; the
volumes stay set. A tap on the mixer button does not change any mute.
Mutes apply to the whole track: while a track is muted, its whole grid column
is red, including empty, missing and create pads (the queued or playing one
pulses red). A pattern change keeps the track muted; only the mute pad changes
the mute.

## Pattern delete view

Hold Session for 0.5 s while in Pattern view. Existing patterns with notes
turn bright red, existing empty patterns turn amber, and missing or create pads
stay dark. Tap a pattern pad to delete that pattern: later patterns on the
track shift down one slot, the track's count drops, and scene references are
remapped to the shifted pattern. Deleting the last remaining pattern leaves it
empty instead of removing the track's last slot. Releasing Session keeps the
delete view; pressing Session again leaves it without switching mode, and
changing to another mode also leaves it. While in delete view the right-column
controls are inert.

Tap the fifth button (Send 1, FX I, green), sixth button (Send 2, FX II,
light blue) or seventh button (mixer, amber) to latch its fader page on every
track column. Tap the same button again, tap another send/mixer button or press
the purple pattern select button to close or switch the page. Send faders use
the bottom pad for off and the top pad for 100%. Values sent on a latched page
are saved and persist after it closes. The mixer page makes each track column
a volume fader with the XY mixer's linear Q31 levels (seven even steps to
maximum, default on the third row from the top) with dim/bright red mute pads
on the bottom row.

Hold one of those three buttons for 0.5 s to turn every track column in the
current bank into a temporary fader. Change the levels while held; releasing
the button restores all previous values. The mixer's bottom row still toggles
that track's mute. The latched and temporary mixer pages use the same linear
levels.

Hold the purple bottom button (CC 19) and tap a pattern to select it without
launching it. The selected pattern's pad turns purple until a normal launch
clears the selection. The active pattern's bars stay visible as before.

Pattern deletion is in the Pattern delete view above.

## Scene mode

The Scene button (the Drums button between Session and Keys) is green when
active and is also the save modifier. In Scene mode all 64 pads are scenes 1 to
64: press a pad to select that scene on the XY. Hold the Scene button and tap
an empty scene pad to save the active scene there; hold Scene and tap Session
to save it to the next empty scene slot. Releasing Scene after a save returns
to Pattern view. The used current scene is green, other used or saved scenes
are purple, and unused scenes are dark. A scene stays dark until something is
saved to it, unless it is queued: a queued scene pad pulses (green when it is
the current scene, otherwise purple). The right column and arrows are dark.

While already in Scene mode, hold Scene for 0.5 s to enter the delete view:
every written scene pad turns red and pulses. Tap a scene pad to delete that
scene. Press Scene again to return to the regular Scene view; pressing another
mode button such as Keys also leaves the delete view.

By default scene order is descending: scene 1 is the top-left pad, scenes run
left to right across the row, and scene 64 is the bottom-right pad. A User
setting switches to ascending: scene 1 is the bottom-left pad, scenes run left
to right, and scene 64 is the top-right pad.

## Performance page

Press and release Session while already in Pattern view to open Performance
mode. Press and release Session again or press any other mode button to leave
it. The Session button is amber while it is open.

The bottom three rows hold the 24 punch-in effects on the punch-in FX track:

- Bottom-left 4x3 square: the 12 drum (percussion) effects.
- Bottom-right 4x3 square: the 12 instrument (melodic) effects.

Each square runs left to right, top row first. Hold a pad to run its effect and
release it to stop; several held pads combine. Percussion pads are red and
melodic pads are amber; both pulse while held.

The three rows above the punch-in effects are the 24 chromatic keys for the
tape track (track 14), MIDI 53 to 76. The bottom-left pad is the lowest note;
pads rise left to right and row by row upward. They are purple, pulse while
held, and turn white while sounding.

The top two rows set the FX I and FX II sends of tracks 1 to 8. Each column is
one track, from track 1 on the left to track 8 on the right. The lower row sets
both sends to 30% (green); the top row sets both sends to 75% (light blue).
The new levels stay saved after the press.

## Keys mode
The grid is isomorphic. The bottom-left pad is the root; pads move to the right
from there. Each row above starts 4 scale degrees above the row below it, so
pitch classes repeat across the grid.

With scale set to `chromatic`, each pad is one semitone above its left
neighbour. For root C the bottom row is C, C#, D, D#, E, F, F#, G, and the row
above starts on F. The root pad is light blue. Notes in the XY Brain's current
scale are bright white and other notes are off. If Brain has no defined scale,
the saved root note is kept and only the root pitch-class pads are lit light
blue; all other pads are off.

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
| Off | With scale `chromatic`: a note outside the XY Brain's current scale |
| Red | Note actively playing on the selected track |
| Light blue | Drum pad on a drum track (6x4 box, bottom left) |
| Amber | Punch-in FX pad on a drum track or hybrid instrument Keys mode (6x2 group, top left) |
| Pulsing amber | Punch-in FX pad held (effect active) |
| Green | Hybrid pitch bend pad; pulsing while held |
| Red | Drum page mute modifier pad (bottom-right) |
| Green / Dim white | Hybrid arpeggiator toggle on / off |
| Light blue / Dim white | Hybrid arpeggiator option while arp on / off |
| White / Pulsing light blue | Hybrid pattern bar / playing bar; dark beyond length |
| Red | Performance percussion punch-in FX pad (melodic pads stay amber) |
| Pulsing dim white | Empty pattern playing now |
| Dark | Note outside the grid, drum box, punch-in group, pitch bend pads or MIDI 0 to 127 |

The right column selects the track in Keys mode: the top button (CC 89) is
track 1, and each button below is the next track down to track 8 (CC 19). The
selected track button is green; the others are dim white. In Pattern view the
right column shows the active pattern's length, the green and light blue send
buttons, the amber mixer button and the purple pattern select button, and the
Left and Right arrows select the track bank instead. In Scene mode the right
column is dark.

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
play the 24 drum sample notes, MIDI 53 to 76. A drum key whose kit has no sample
for that note stays dark and silent. A drum pad flashes white while its note
plays. A 6-column by 2-row group of amber pads in the top-left corner triggers
the first 12 percussion punch-in FX (MIDI 53 to 64 on the punch-in FX track).
Hold a pad to run its effect and release it to stop; the pad pulses amber while
held.

The old right-column volume slider is removed from the drum page. The
bottom-right pad (column 8, bottom row) is a red mute modifier. Hold it and tap
a drum pad to temporarily mute that pad: its current level is saved and its
volume is set to off/muted (-30 dB). The pad turns red and its live hit sends
no note. Hold the red pad and tap a muted drum pad again to restore the level
it had before muting (0 dB if no level was saved).

The drum page also has the hybrid pattern and arpeggiator controls in the right
two columns: column 7's top pad toggles the arpeggiator with its three option
pads below it, and column 8's top four pads are the active pattern's bars 1 to
4 (white, playing bar pulses light blue, dark beyond length; press to set the
active pattern's length). The rest of the grid is dark and plays nothing.

### Hybrid instrument Keys mode

On an instrument track, press Keys while Keys mode is already open to toggle
the hybrid layout; press Keys again to return to the full 8x8 grid. Leaving
Keys mode clears the hybrid setting, so the next Keys press starts on the full
grid. A drum track keeps its drum layout.

- Columns 1 to 6, bottom six rows: the 6x6 isomorphic note grid, still
  starting at the bottom-left with the same root, scale and octave.
- Columns 1 to 6, top two rows: the 12 melodic punch-in FX (MIDI 65 to 76 on
  the punch-in FX track), row by row from the top. Amber, pulsing while held;
  hold a pad to run its effect and release it to stop.
- Column 7 (bottom two pads): pitch bend for the selected track. The bottom
  pad bends down and the pad above it bends up. Both are green and pulse while
  held. The bend ramps at 600 cents a second to +/-200 cents (full strip
  pressure), re-sends held pressure slowly, and ramps back to centre on
  release; changing track clears the old track at once.
- Column 7, row 8 (top pad): the arpeggiator on/off button. Dim white when off,
  green when on. Turning it on selects the arpeggio player for the track (with
  stock's default speed and range if it was another player) and turns it on.
- Column 7, rows 7, 6 and 5 (under the arp button): three option pads that
  cycle the arpeggiator's first, second and third encoder options: speed,
  pattern and range. Dim white while the arpeggiator is off, light blue while
  on. Pressing one while off does nothing.
- Column 8, top four pads: the active pattern's bars 1 to 4, like the top four
  buttons in Pattern view. White for bars in the pattern's length, light blue
  pulsing for the bar playing now, dark beyond the length. Press one to set the
  active pattern's length. The bottom four pads of column 8 are dark.
- The old hybrid volume slider is removed; use the Pattern view mixer faders,
  or the drum page's red mute modifier for drum pads.

## User settings mode

Press the User button to open the pad settings grid. Pad rows are counted from
the top:

| Row | Pads |
| --- | --- |
| 1 (top) | Black keys in one group of five: `C#` and `D#` (columns 2 and 3), `F#`, `G#` and `A#` (columns 4 to 6), `Brain` (column 8, far top-right); columns 1 and 7 are dark gaps |
| 2 | White keys `C D E F G A B` in columns 1 to 7; column 8 is dark |
| 3 | `chromatic` first, then `major`, `dorian`, `phrygian`, `lydian`, `mixolydian`, `minor`, `locrian` in columns 1 to 8 |
| 4 | Dark |
| 5 | Dark |
| 6 | Launch quantization cycle button at column 1; new pattern length cycle button at column 2; scene launch quantization cycle button at column 4; scene order toggle at column 5; other pads dark |
| 7 | Dark |
| 8 (bottom) | Launch XY enable toggle at column 1; other pads dark |

Press a white or black key to set the root note and turn Brain off. Press a
scale pad to set the scale and turn Brain off. Press `Brain` to turn Brain on;
it replaces both root and scale with the Brain's current root and scale. Press
the launch quantization button to cycle through the launch timing choices.
Press the new pattern length button next to it to cycle 1, 2, 3 and 4 bars; new
patterns created in Pattern view start at that length (default 1 bar). Press
the scene launch quantization button (row 6 column 4) to cycle through the
scene launch timing choices. Press the bottom-left pad to turn Launch XY on or
or off. Press the pad next to scene launch quantization (row 6 column 5) to
toggle scene order between `scenes descending` and `scenes ascending`.

Colours: the selected root key, scale pad, launch quantization button and
scene launch quantization button are green when active; the `Brain` pad is
green when Brain is on. While Brain is on, the root and scale pads are not
selected. White keys are white, black keys purple, scale pads light blue,
quantization buttons dim white when off, `Brain` amber, the new pattern length
pad green for 1 bar, light blue for 2, purple for 3 and amber for 4, the enable
pad green when on or red when off, and the scene order pad purple for descending
or light blue for ascending. All other pads are dark.

Each selection shows a centered popup on the XY screen for about 2 seconds, such as
`root note: C`, `scale: dorian`, `key/scale: brain`, `launch quantization: 1/8`,
`scene launch quantize: 1/4`, `new pattern length: 2 bars`, `scenes:
descending`, `scenes: ascending` or `launch XY: off`. Quick presses apply in
order; leaving settings mode clears queued actions. The enable pad toggles
Launch XY after settings load.

Launch quantization and scene launch quantization choices are `off`, `1/32`
(default), `1/16`, `1/8`, `1/4`, `1/2`, `1 bar` and `pattern`. Each press cycles
to the next choice. `off` starts every launch at once, even while playing. Note
divisions wait for the next boundary of that division in the transport clock.
`pattern` waits for the track's current pattern to wrap and finish. A launch
pressed while stopped starts at once. Scene launches use the scene launch
quantization setting.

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
uses the manual root and scale. If the Brain scale is not available, the saved
root note is kept and only the root pitch-class pads are lit; other pads stay
dark.

Settings are saved in `user/launchpad.cfg` on the XY and load when the project
loads. Version 6 files include the new pattern length (default 1 bar); version
5 files load with new pattern length 1 bar. Version 5 includes scene launch
quantization; version 4 and older files load with scene launch quantization
`1/32`. Version 3 files load with scene order descending; version 2 files
migrate old Brain root/scale values to the Brain setting. Version 1 files are
read and migrated to launch quantization `1/32`.

## Limits

- Keys mode selects tracks 1 to 8 only. Tracks 9 to 16 are available in
  Pattern view through the Right arrow track bank.
- On the drum page, the bottom-right red mute pad changes a tapped drum pad's
  stock level byte: muting saves the previous level and sets -30 dB; tapping
  the muted pad with the red pad held restores the saved level. For a muted
  pad, live hits are silenced; sequenced hits use the stored -30 dB level.
  Drum keys without a sample are dark and silent in Keys mode.
- While Launch XY is on, any MIDI input on channel 1 that sends a note in the
  grid range (11 to 88), or CC 91 to 98 with a nonzero value, is taken, not only
  the Launchpad. With Launch XY off, MIDI behaves as stock, except User (CC 98)
  can still open settings mode to re-enable Launch XY.
- Launch XY settings are on the Launchpad's User button, not in the XY's COM or
  System menus.

## Firmware pieces

The extension turns on the `pattern_cc` and `pattern_notes` build capabilities.

- `pattern_cc` queues launch, create, copy, length and scene requests from the
  MIDI task, applies launch and scene launch quantization, pastes one 33-byte
  scene record on the controller path, keeps the track mute across pattern
  changes, and persists the Launch XY settings including scene order, scene
  launch quantization and new pattern length. New patterns get the selected
  length; copying fills an empty slot with the source pattern.
- `pattern_notes` decodes the Launchpad notes and top controls. In Pattern view
  it silences pad notes, creates, sets track volume and mute with the held-mixer
  faders, sets pattern length, saves and deletes scenes, holds the temporary
  all-column send and mixer faders and switches pages and track banks (tracks
  1 to 8 or 9 to 16). In Scene mode it selects scenes, saves snapshots and
  handles the scene delete view. In
  Keys mode it
  maps pad notes and releases to MIDI notes for stock's live note path on the
  selected track, shifts that track's octave with the arrows, detects drum
  tracks for the 6x4 drum pad box, 6x2 punch-in FX group, red mute modifier and
  hybrid arp/bar controls, leaves drum keys without samples dark and silent,
  saves and restores drum key level bytes for the red mute modifier, keeps drum
  sample notes chromatic past stock's Brain map, and reads the Brain's root and
  scale. On
  instrument tracks it provides the hybrid layout with arpeggiator pads, pattern
  bar pads and ramped pitch bend. In User settings mode it maps piano root keys,
  scales, Brain, quantization, new pattern length, scene settings and enable
  pads, and applies queued settings on the controller path with stock popups.
- The Launchpad extension drives the USB host, sends Programmer mode, brightness
  and LED changes, and reads the page, mode, Keys or User pad state and grid for
  the LEDs. It never reads the pad's IN endpoint.
