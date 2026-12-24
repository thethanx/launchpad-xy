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
- **Keys mode** (Keys button): play the isomorphic note grid. On an instrument
  track, Keys always starts on the keys page; press Keys a second time for
  expanded view, which hides the other controls and shows just the 8x8 grid. On
  a `loopview` machine track, Keys mode shows the loopview control layout (send
  and filter faders, filter controls, loop mutes).
- **User settings mode** (User button): set root note, scale, launch
  quantization, new pattern length, scene launch quantization and scene order
  with the pads.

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
0.4 s in Pattern view enters the Pattern delete view. The scene button (Drums)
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
| Dark | The track does not hold this pattern, or it is a slot below the last existing pattern while Shift is not held. A press on a missing pattern does nothing. |
| Dim white | The pattern exists and is empty. It pulses while it plays. |
| Light blue | The pattern on tracks 1 to 8 exists and has notes (other track columns). |
| Purple | The pattern on tracks 9 to 16 exists and has notes (other track columns). |
| Pulsing light blue or purple | The pattern is queued or playing now and keeps its colour. |
| Light blue-green | The playing pattern in the XY's selected track column. It pulses while it plays. An empty pattern playing there pulses light blue-green. |
| Dim light blue-green | Another pattern with notes in the XY's selected track column. It pulses when queued. |
| Red | The track is muted: its whole grid column is red, including empty, missing and create pads. |
| Pulsing red | The pattern is queued or playing on a muted track. |
| Red (Shift held) | The next pattern pad only. Press it to create and launch the next pattern. |

Hold the Shift pad to show the create pad. Only the pad for the next pattern
turns red. If the last pattern is on page 1, the create pad is on page 1;
otherwise it is on page 2 (patterns 9 to 16). It does not appear when the track
holds 16 patterns. A press on the create pad copies the last pattern into the
next slot, clears its notes, sets its length to the new pattern length setting
(1 to 8 bars), raises the count, marks the project changed and launches the new
empty pattern. All pads after the next pattern pad stay dark and inert.

To copy a pattern, hold down the pad of a used pattern and press an empty pad
in the same track. The empty pad can be an existing empty pattern or the red
Shift next-pattern pad; the copy fills it without launching or creating an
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
project, or the pattern currently playing on the XY's selected track. Selecting
another track on the XY switches the active pattern to that track's current
pattern. Pressing a playing pad does not mute it.

In Pattern view the right column is the track column:

| Button from top | Colour | Function in Pattern view |
| --- | --- | --- |
| 1 | White / pink | Arm bar 1 of the active pattern; tap again to confirm 1 bar, or tap with Shift held first to arm 5 bars |
| 2 | White / pink | Arm bar 2; tap again to confirm 2 bars, or arm 6 bars with Shift held at the first tap |
| 3 | White / pink | Arm bar 3; tap again to confirm 3 bars, or arm 7 bars with Shift held at the first tap |
| 4 | White / pink | Arm bar 4; tap again to confirm 4 bars, or arm 8 bars with Shift held at the first tap |
| 5 | Light pink, pulsing when active | Send 1 (FX I) fader button. Press to show its fader page; release without a change latches it. Pulses while its page is active |
| 6 | Light blue, pulsing when active | Send 2 (FX II) fader button. Press to show its fader page; release without a change latches it. Pulses while its page is active |
| 7 | Amber, pulsing when active | Mixer button: track volume faders with mute pads on the bottom row. A tap does not change a mute. Pulses while its page is active |
| 8 (bottom) | Red | Shift pad: hold it while tapping a bar button to arm bars 5 to 8, or another control for its alternate function. Holding Session 0.4 s enters the Pattern delete view |

The top four buttons always show the active pattern's loop length, with no
pad held: bars 1 to 4 are white with the bar playing now pulsing light blue.
While a bar from 5 to 8 plays, the four pads show bars 5 to 8 in pink, with the
playing bar pulsing pink; bars beyond the length are dark. If there is no
active pattern, they are dark. If the pattern is one bar long, only the top
button is lit and it pulses while the pattern plays. If it is four bars long,
the bar playing now pulses and the other bars stay white.

A bar button sets the active pattern's length in two taps. The first tap arms
the target: every other bar pad stays dark, and only the target pad pulses red
(for targets 1 to 4, or targets 5 to 8 when the Shift pad is held at that first
tap). Tap the same pulsing
pad again to confirm and set the length. Tap another bar button to replace the
armed target. Release changes no length, and pressing a pattern pad while a
target is armed launches it normally without changing its length. The pending
target clears when the active pattern changes, when the mode, track or layout
changes, or when a delete view opens. Holding a pattern pad and pressing a bar
button still arms that pattern's length target only; the pattern's own length
changes when you tap the same bar pad again.

Press the amber mixer button to bring up the mixer preview at once (releasing without a change latches it). The button pulses amber while the mixer page is active. Every track column becomes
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

Hold Session for 0.4 s while in Pattern view. Existing patterns with notes
turn bright red, existing empty patterns turn amber, and missing or create pads
stay dark. Hold a pattern pad for 0.4 s; that pad starts to pulse once the
delete is armed. Release it to delete that pattern: later patterns on the track
shift down one slot, the track's count drops, and scene references are remapped
to the shifted pattern. Deleting the last remaining pattern leaves it empty
instead of removing the track's last slot. Releasing Session keeps the delete
view; pressing Session again leaves it without switching mode, and changing to
another mode also leaves it. While in delete view the right-column controls are
inert.

Press the fifth button (Send 1, FX I, light pink), sixth button (Send 2, FX II,
light blue) or seventh button (mixer, amber) to immediately show its temporary
fader page on every track column, and that button pulses in its colour while its
page is active. Release it without changing a value to latch
the page. Tap the same button again or tap another send/mixer button to close
or switch the page. Send faders use
the bottom pad for off and the top pad for 100%. Values sent on a latched page
are saved and persist after it closes. If you change a level while the button
is held, release restores all previous values instead of latching the page.
The mixer page makes each track column a volume fader with the XY mixer's
linear Q31 levels (seven even steps to maximum, default on the third row from
the top) with dim/bright red mute pads on the bottom row. Changing a level
while the mixer button is held previews live and restores on release; the
mixer's bottom row still toggles that track's mute.

The red bottom button (CC 19) is the Shift pad. Hold it while pressing
another control for its alternate function. Hold the Shift pad at the first tap
of a bar button to arm bars 5 to 8. Pressing the Shift pad does not close a
latched fader page and does nothing by itself.

In Keys mode the right column keeps these controls for the XY's active track.
The bar buttons show and set the active track's current pattern length in two
taps: tap once to arm 1 to 4 bars (hold Shift at that tap for 5 to 8 bars), then
tap the pulsing pad again to confirm. Send 1, Send 2
and Mixer switch grid column 8 to that fader view for the active track instead
of showing all tracks: tap again to close it, tap another to switch, or hold the
button and press column 8 pads to change the live value only. Release restores
the live value and the previous column 8 view. The active send or mixer button
pulses in its colour. In Expanded view and loopview
Keys, column 8 has no fader view, so Send 1, Send 2 and Mixer are dark and do
nothing; the bars and Shift pad still work. Shift pad at the first bar tap arms
bars 5 to 8, and holding Shift shows the next-pattern create pad in column 8
pattern views.

Pattern deletion is in the Pattern delete view above.

## Scene mode

The Scene button (the Drums button between Session and Keys) is green when
active and is also the save modifier. In Scene mode all 64 pads are scenes 1 to
64: press a pad to select that scene on the XY. Hold the Scene button and tap
an empty scene pad to save the active scene there; hold Scene and tap Session
to save it to the next empty scene slot. Releasing Scene after a save returns
to Pattern view. The used current scene is green, other used or saved scenes
are purple, and unused scenes are dark. A scene stays dark until something is
saved to it, unless it is queued: a queued scene pad pulses like a queued
pattern (green when it is the current scene, otherwise purple). The right column and arrows are dark.

While already in Scene mode, hold Scene for 0.4 s to enter the delete view:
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

The top two rows preview the FX I and FX II sends of tracks 1 to 8. Each
column is one track, from track 1 on the left to track 8 on the right. The
lower row sets both sends to 40% (green); the top row sets both sends to 80%
(light blue). The preview changes the live sends while held and release
restores the previous values.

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

Each track keeps its own Keys octave. Up and Down arrows transpose the active
track by one octave per press (12 semitones). Track 3 starts one octave down;
the other tracks start at the normal octave. Notes that fall outside MIDI 0 to
127 turn dark.

In drum and keys page instrument Keys mode, Left and Right arrows switch the
top-corner page in rows 1 and 2: arpeggiator controls (default) and filter
controls, then back to arpeggiator controls. Shift+Left/Right
cycles the column 8 views. There are no top-left pattern bar pads. The column 8 views in order
are pattern launch (patterns 1 to 8, then patterns 9 to 16 when that page has
notes), velocity, general volume, FX I send volume and FX II send volume, then
back to pattern launch. Patterns 9 to 16 is skipped when the track has no
notes in patterns 9 to 16. Expanded view ignores Left and Right and darkens
Send 1, Send 2 and Mixer in the right column. Changing the XY active track,
toggling between keys page and expanded view, or leaving Keys mode returns the
top corner to the arpeggiator page and column 8 to pattern launch. The Left and
Right arrows show the top-corner page colour: purple for arpeggiator and light
blue for filter. Outside a top-corner page the arrows are dark. The
keys and drum pads keep their normal colours.

- Velocity: rows 0 to 7 set the velocity sent for notes on the Keys track in
  Keys mode, from 16 on the bottom row to 127 on the top row (default 127).
  The current row is light blue-green, rows below dim white and rows above
  dark.
- General volume: rows 1 to 7 set the track's stored volume (light blue current
  level, rows below dim white, rows above dark). The bottom pad toggles track
  mute: dim red when unmuted, bright red when muted.
- FX I and FX II send volume: rows 1 to 8 set the track's stored send level,
  bottom row off to top row 100%. The current level is light pink for FX I and light
  blue for FX II; rows below are dim white and rows above dark.
- Patterns 1 to 8 and patterns 9 to 16: the top pad is the first pattern of the
  page and the bottom pad is the eighth (pattern 1 or 9 to pattern 8 or 16).
  Pads use the Pattern view colours: light blue for a pattern with notes,
  pulsing while queued or playing; dim white for an existing empty pattern,
  pulsing while it plays; red only on the next pattern pad; dark for missing
  pads. Press an existing pattern pad to launch that pattern. Hold Shift to
  make the next pattern pad red, then press it to create and launch the next
  pattern; without Shift the next slot and later pads stay dark and do nothing.

Pad colours:

| Colour | Meaning |
| --- | --- |
| Light blue | Root pitch class |
| White | Another note in the grid, or a drum pad while its note plays |
| Off | With scale `chromatic`: a note outside the XY Brain's current scale |
| Green / Red | Note actively playing on the Keys track / playing while recording is active |
| Light blue | Drum pad on a drum track (6x4 box, bottom left) |
| Green | Keys page pitch bend pad, or drum page velocity modifier pad; pulsing while held |
| Dim amber | Clear notes / Clear parameters pads (column 7 rows 5 and 6 on Keys page and drum page); pulses while the 0.4 s hold is armed |
| Red / Dim red | Undo pad above the Clear pads (column 7 row 4 on Keys page and drum page): red when undo is available, dim red when not; pulses while the 0.4 s hold is armed |
| Purple / Dim white | Arpeggiator toggle and Hold pads on / off |
| Purple / Dim white | Arpeggiator rate, type and range option pads while arp on / off |
| Green / Dim white | Filter on/off pad on / off on the filter page |
| Light blue / Dim white | Filter type left and right pads while filter on / off |
| Amber / Pink / Green / Light blue | Selected filter fader target Frequency / Resonance / Envelope / Key |
| Red / Pulsing red | Armed length target: only the target bar pad is lit, pulsing red (bars 1 to 4 or 5 to 8); all other bar pads dark |
| Red | Performance percussion punch-in FX pad (melodic pads stay amber) |
| Red | Shift next-pattern create pad (Pattern view); or Column 8 next-pattern pad |
| Dim white | Existing empty pattern (Pattern view and Column 8 pattern views) |
| Dark | Note outside the grid, drum box, pitch bend pads, missing pattern or MIDI 0 to 127 |

Keys mode follows the XY's active track, tracks 1 to 16. Changing the active
track on the XY changes the Keys track; the right column does not select a
track. The right column keeps the Pattern view controls for the active track:
the top four buttons show and set its current pattern length in two taps (arm,
then tap the pulsing pad again to confirm), Send 1 and Send 2
open the FX I and FX II fader in grid column 8 for the active track, the Mixer
button opens its volume fader and mute pads there, and the red bottom button
is the Shift pad. The active send or mixer button pulses in its colour. Tap a
send or mixer button again to close its column 8 view,
or tap another to switch. Hold the button and press column 8 pads to change the
live value only; release restores it and the previous column 8 view. In Scene
mode the right column is dark.

Press a pad to play its mapped note on the Keys track; release to release
it. If several held pads map to the same note, it plays until the last of them
is released. Duplicate press or release messages are ignored. Notes use the
XY's normal live MIDI note path, so they sound on the Keys track
and record when that track is armed. Any note actively playing
on the Keys track, whether from the XY or from the pad, turns its pad green;
while recording is active (armed or Record held), playing notes turn red to
show recording is happening. If you change mode while holding a pad, releasing
that pad still releases the same mapped note.

### Loopview machine Keys mode

When the Keys track's machine is `loopview`, Keys mode replaces the note
grid with a control layout. Send 1, Send 2 and Mixer in the right column are
dark and do nothing here; the bar buttons and Shift pad still work.

- Columns 7 and 8 are the FX I and FX II send faders for that track. Column 7
  is light pink (FX I) and column 8 is light blue (FX II).
- Columns 5 and 6 are the filter cutoff (amber) and resonance (pink) faders.
- Each fader uses all eight rows. The current level row is the role colour,
  rows below it are dim white, and rows above it are dark. Press a row to set
  that level.
- The top two rows of columns 1 to 4 hold the filter controls. The top-left pad
  (row 8, column 1) turns the filter on and off: green when on, dim white when
  off. The other five pads select one of the five filters: SVF, ladder and
  z lowpass on the top row, z hipass and dynamic on the row below. The selected
  filter is light blue and the others are dim white. Selecting a filter does
  not change the filter's on/off state.
- The bottom row of columns 1 to 4 mutes and unmutes loops 1 to 4, left to
  right. A muted loop is bright red, an existing unmuted loop is dim red, and
  a button with no loop is dark and does nothing.
- The other pads on the left side are dark and do nothing.

Changing the XY active track or leaving Keys mode (including the active track
no longer using the loopview machine) returns the normal Keys grid.

When the active track is a drum track, Keys mode places a 6-column by 4-row box
of light-blue pads in the bottom four rows (rows 5 to 8) of columns 1 to 6. The
24 pads play the 24 drum sample notes, MIDI 53 to 76. A drum key whose kit has
no sample for that note stays dark and silent. A drum pad flashes white while
its note plays.

The drum page also has the same top-corner pages as the keys page:

- Left and Right change the top-corner page: arpeggiator controls (default)
  and filter controls. Shift+Left/Right changes column 8.
- Column 7 row 4 is the red Undo pad: bright red when undo is available, dim red when not; hold 0.4 s until it pulses and release to undo the last recorded playing. Column 7 rows 5 and 6 are dim amber Clear notes and Clear parameters pads on both top-corner pages. Hold 0.4 s until the pad pulses, then release. Press the
  same pad again to clear; press the other Clear pad to cancel.
- Arpeggiator page: a 2x4 grid in columns 1 to 4. Column 1 row 1 is the toggle
  and column 1 row 2 is Hold; column 2 rows 1/2 are rate up/down, column 3 rows
  1/2 are type up/down and column 4 rows 1/2 are range up/down. These controls
  follow the active XY track. Option pads are purple while the arpeggiator is
  on and dim white while off; presses do nothing while off except the toggle.
- Filter page: row 1 columns 1 to 7 are On/off, filter type left, filter type
  right, Frequency, Resonance, Envelope and Key; row 2 columns 1 to 7 are a
  seven-pad horizontal fader for the selected target. Column 8 keeps the
  active column 8 view.
- Column 8: the selected column 8 view, pattern launch by default.
- Rows 3 and 4 of columns 1 to 6 are dark and play nothing.

Hold the Shift pad and tap a drum pad to mute it: that drum pad's saved level
is set to muted (-30 dB) in the track's pad settings, and live hits are blocked.
Hold Shift and tap a muted drum pad again to restore the saved level, or 0 dB
after a project reload. The drum pad turns red while muted. The pad level does
not change the sample volume.

Column 7 rows 7 and 8 are the two green velocity modifiers. A drum hit normally
sends velocity 96. Hold the upper pad (row 7) while you press a drum pad to add
48 to that hit's velocity (127 at the default), or the lower pad (row 8) to
subtract 48 (48 at the default). The result is clamped to 1 to 127, and holding
both gives the normal velocity. The column 8 velocity view sets the drum hit
level separately; its default drum row is row 5 (96). The modifiers pulse while held and do not send pitch bend.

### Keys page and expanded view

Keys mode always starts an instrument track on the keys page. Press Keys a
second time while Keys mode is open to switch to expanded view; press Keys
again to switch back. Expanded view hides the other controls and shows only the
8x8 isomorphic grid. Leaving Keys mode clears the toggle, so the next Keys
press starts on the keys page again, and changing to another instrument track
also returns to the keys page. A drum track keeps its drum layout.

- Columns 1 to 6, bottom six rows (rows 3 to 8): the 6x6 isomorphic note grid,
  still starting at the bottom-left with the same root, scale and octave.
- Column 7 row 4 is the red Undo pad (bright red when undo is available, dim red when not; hold 0.4 s until it pulses and release to undo). Column 7 rows 5 and 6 are dim amber Clear notes and Clear parameters pads on both top-corner pages. Hold 0.4 s until the pad pulses, then release. Press the
  same pad again to clear; press the other Clear pad to cancel. Clear notes
  removes every note from the Keys track's current pattern and keeps parameter
  locks. Clear parameters zeroes step locks, masks, union mask, slide and the lock-derived
  automation lists, and keeps notes. Both mark the project changed and publish the track.
- Top-corner pages, rows 1 and 2 columns 1 to 7: Left and Right switch
  arpeggiator controls (default) and filter controls; the arrows show the page
  colour (arpeggiator purple, filter light blue). There are no top-left pattern
  bar pads. On the arpeggiator page, column 1 row 1 is the toggle (dim white
  off, purple on), column 1 row 2 is Hold (purple when the arp is on and Hold
  is on, dim white otherwise), column 2 rows 1/2 are rate up/down, column 3
  rows 1/2 are type up/down and column 4 rows 1/2 are range up/down. Option
  pads are purple while the arp is on and dim white while off; pressing them
  while off does nothing, and Hold does nothing while off. Each option press
  steps one choice with wrap. On the filter page, row 1 columns 1 to 7 are
  On/off, filter type left, filter type right, Frequency, Resonance, Envelope
  and Key; row 2 columns 1 to 7 are a seven-pad horizontal fader for the
  selected target.
- Column 7 rows 7 and 8: pitch bend for the active track on an instrument
  track (green drum velocity modifiers on a drum track). Row 7 bends up and
  row 8 bends down. Both are green and pulse while held. The bend ramps at 600
  cents a second to +/-200 cents, re-sends held pressure slowly, and ramps back
  to centre on release; changing the XY active track clears the old track at
  once.
- Column 8, all eight pads: the selected column 8 view. The default is pattern
  launch. Shift+Left/Right cycles the other views: patterns 9 to 16 (skipped
  when empty), velocity, general volume, FX I send volume and FX II send
  volume, then back to pattern launch.
- The old hybrid volume slider is removed; use the column 8 volume view, the
  Pattern view mixer faders, or Shift + drum pad for drum mute.

## User settings mode

Press the User button to open the pad settings grid. Pad rows are counted from
the top:

| Row | Pads |
| --- | --- |
| 1 (top) | Black keys above their naturals: `C#` above `C` (column 1), `D#` above `D` (column 2), a gap at column 3, `F#`, `G#` and `A#` above `F`, `G` and `A` (columns 4 to 6), a gap at column 7, `Brain` (column 8, far top-right) |
| 2 | White keys `C D E F G A B` in columns 1 to 7; `custom` in column 8 (directly below `Brain`) |
| 3 | `chromatic` first, then `major`, `dorian`, `phrygian`, `lydian`, `mixolydian`, `minor`, `locrian` in columns 1 to 8 |
| 4 | Dark |
| 5 | Dark |
| 6 | Launch quantization cycle button at column 1; new pattern length cycle button at column 2; scene launch quantization cycle button at column 4; scene order toggle at column 5; other pads dark |
| 7 | Dark |
| 8 (bottom) | Dark (the old Launch XY enable toggle is removed) |

Keys outside the chosen key/scale are dimmed on the root keyboard (dim white
for white keys, dim purple for black keys), so you can see which notes are in
the selected key and scale. Chromatic dims nothing; an unresolved Brain lights
only the saved root. Press a white or black key to set the root note and turn
Brain off. Press a scale pad to set the scale and turn Brain off. Press `Brain` to turn Brain on;
it replaces both root and scale with the Brain's current root and scale. Press
the `custom` pad (row 2 column 8) to select the custom scale; if Brain was on,
it copies the last known Brain key and mask. Hold the `custom` pad to turn the
12-note keyboard white and pulsing: the root stays green, notes included in the
scale pulse white, and notes turned off show dim red. While holding it, press
a note pad to turn that note off or on; the root cannot be turned off. Notes
that are off are left out of the Keys scale. Release the `custom` pad to end
the edit. Press
the launch quantization button to cycle through the launch timing choices.
Press the new pattern length button next to it to cycle 1 to 8 bars; new
patterns created in Pattern view start at that length (default 1 bar). Press
the scene launch quantization button (row 6 column 4) to cycle through the
scene launch timing choices. Press the pad next to
scene launch quantization (row 6 column 5) to toggle scene order between
`scenes descending` and `scenes ascending`. There is no Launchpad key that
turns Launch XY on or off; the enable setting is reserved for the COM menu.

Colours: the selected root key, scale pad, launch quantization button and
scene launch quantization button are green when active; the `Brain` pad is
green when Brain is on. While Brain is on, the root and scale pads are not
selected. White keys are white, black keys purple, scale pads light blue,
quantization buttons dim white when off, `Brain` amber, the new pattern length
pad green for 1 bar, light blue for 2, purple for 3, amber for 4, pink for 5,
bright pink for 6, bright magenta for 7 and bright orange for 8, and the scene
order pad purple for descending or light blue for ascending. All other pads are
dark.

Each selection shows a centered popup on the XY screen for about 2 seconds, such as
`root note: C`, `scale: dorian`, `key/scale: brain`, `launch quantization: 1/8`,
`scene launch quantize: 1/4`, `new pattern length: 2 bars`, `scenes: descending`
or `scenes: ascending`.
Quick presses apply in order; leaving settings mode clears queued actions.
Launch XY is on by default. Its enable setting has no pad key now and is
reserved for the COM menu.

Launch quantization and scene launch quantization choices are `off`, `1/32`
(default), `1/16`, `1/8`, `1/4`, `1/2`, `1 bar` and `pattern`. Each press cycles
to the next choice. `off` starts every launch at once, even while playing. Note
divisions wait for the next boundary of that division in the transport clock.
`pattern` waits for the track's current pattern to wrap and finish. A launch
pressed while stopped starts at once. Scene launches use the scene launch
quantization setting.

Root note choices are `C` to `B`. Scale choices are `chromatic`, `major`,
`minor`, `dorian`, `phrygian`, `lydian`, `mixolydian`, `locrian` and `custom`.
`Brain` is one separate setting that replaces both root and scale. Custom
stores a 12-note mask relative to the root (the root is always in it; all 12
notes are on by default). Default: root `C`, scale `chromatic`, Brain off.

If Launch XY is off in the saved settings, it releases held notes, resets page,
bank and the per-track Keys octaves (track 3 starts one octave down again).
Other modes blank the Launchpad LEDs while Launch XY is off, except the User
settings mode stays visible. No pad key turns Launch XY back on now. The right-column track LEDs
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

Settings are saved in `user/launchpad.cfg` on the XY. The saved Keys layout byte
is legacy; every config version loads on the keys page. Key and scale
also save per project in the project companion (`open-xy.launchpad`, version 1)
when the build includes `pattern_cc`. A project without that section uses the
saved config defaults, and changing key or scale in User settings updates those
defaults. Other saved settings: launch quantization, new pattern length, scene
launch quantization, scene order, Brain flag, custom scale mask and enable
(default on). Old files migrate: version 8 and 7 custom mask all 12 notes; version 6 adds new pattern length; version 5 adds scene
launch quantization; version 4 and older use scene launch quantization `1/32`;
version 3 and older use scene order descending; version 2 maps old Brain
root/scale values to the Brain setting; version 1 uses launch quantization
`1/32`.

## Limits

- Keys mode follows the XY's active track, tracks 1 to 16. The right column
  does not select a track.
- On the drum page, hold the Shift pad and tap a drum pad to mute it: that
  pad's level is set to muted (-30 dB) and live hits are blocked. Tap it again
  while holding Shift to restore the saved level, or 0 dB after a project
  reload. Hold the green velocity modifiers in column 7 rows 7 and 8 to add or
  subtract 48 from a drum hit (default 96 becomes 127 up or 48 down; clamped to
  1 to 127).
  Drum keys without a sample are dark and silent in Keys mode.
- While Launch XY is on, any MIDI input on channel 1 that sends a note in the
  grid range (11 to 88), or CC 91 to 98 with a nonzero value, is taken, not only
  the Launchpad. With Launch XY off, MIDI behaves as stock, except User (CC 98)
  can still open settings mode.
- Launch XY settings are on the Launchpad's User button, not in the XY's COM or
  System menus. The Launch XY enable setting has no Launchpad key now and is
  reserved for the COM menu.

## Firmware pieces

The extension turns on the `pattern_cc` and `pattern_notes` build capabilities.

- `pattern_cc` queues launch, create, copy, length and scene requests from the
  MIDI task, applies launch and scene launch quantization, pastes one 33-byte
  scene record on the controller path, keeps the track mute across pattern
  changes, and persists the Launch XY settings including scene order, scene
  launch quantization and new pattern length. New patterns get the selected
  length; copying fills an empty slot with the source pattern.
- `pattern_notes` decodes the Launchpad notes and top controls. In Pattern view
  it silences pad notes, creates, sets track volume and mute with the mixer
  faders, sets pattern length, saves and deletes scenes, shows the temporary
  all-column send and mixer previews and switches pages and track banks (tracks
  1 to 8 or 9 to 16). In Scene mode it selects scenes, saves snapshots and
  handles the scene delete view. In
  Keys mode it
  follows the XY's active track, maps pad notes and releases to MIDI notes for
  stock's live note path on that track, shifts its octave with the arrows,
  keeps the right-column bars, sends, mixer and Shift controls for that track
  (sends and mixer switch column 8 to its fader, with hold previews), shows the
  loopview control layout (send and filter faders, filter on/off and choices,
  loop mutes) on a   loopview machine track, detects drum tracks for the 6x4
  drum pad box, the same top-corner arpeggiator and filter pages, Clear pads,
  two-tap pattern length, Undo and Clear pads, Shift + drum pad mute and the green
  velocity modifiers, leaves drum keys without samples dark and silent,
  mutes a drum pitch by writing its pad level to muted (-30 dB) and restoring
  the saved level on unmute, keeps drum sample notes chromatic past stock's
  Brain map, and reads the Brain's root and scale. On
  instrument tracks it starts on the keys page (press Keys again for expanded
  view) with the top-corner arpeggiator and filter pages, dim
  amber Clear notes and Clear parameters pads in column 7 rows 5 and 6 with the
  red Undo pad at row 4, ramped pitch
  bend and column 8 views.
  In User settings
  mode it maps piano root keys, scales, Brain, custom scale editing,
  quantization, new pattern length and scene settings pads,
  and applies queued settings on the controller path with stock popups.
- The Launchpad extension drives the USB host, sends Programmer mode, brightness
  and LED changes, and reads the page, mode, Keys or User pad state and grid for
  the LEDs. It never reads the pad's IN endpoint.
