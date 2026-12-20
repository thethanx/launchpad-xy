# Launchpad session

Plug a Launchpad Mini MK3 into the OP-XY's USB-C port. The XY hosts the pad
directly, with no computer in the chain.

Launch XY has five modes, selected by the top row buttons:

- **Pattern view** (Session button): launch tracks' patterns with LED feedback.
- **Performance page** (release Session while already in Pattern view): the 24
  punch-in effects in the bottom three rows. Mode switches happen on release.
- **Scene mode** (the Drums button between Session and Keys, green when
  active): all 64 pads become scenes 1 to 64; press a pad to select that scene.
- **Keys mode** (Keys button): play the isomorphic note grid. On an instrument
  track, Keys starts on the keys page by default (6x6 grid with punch-in FX,
  pitch bend, arpeggiator and column 8 controls); press Keys again for expanded
  view, which hides the other controls and shows just the 8x8 grid. On a track
  whose machine is `loopview`, Keys mode shows the loopview control layout
  (sends, filter faders and filter choices, loop mutes). User settings chooses
  whether Keys starts on the keys page or in expanded view.
- **User settings mode** (User button): set root note, scale, launch
  quantization, new pattern length, scene launch quantization, scene order
  and Keys layout with the pads.

In User settings mode, the top two rows are root piano keys: row 2 has white
keys C to B, and the top row has C# above C and D# above D, then F#, G# and A#
above F, G and A (all sharps directly above their naturals), with `Brain` at
the far top-right. Keys outside the chosen key/scale are dimmed (dim white for
white keys, dim purple for black keys), so the chosen key and scale are easy to
see; chromatic dims nothing and an unresolved Brain lights only the saved root.
Row 3 has `chromatic` first, then the seven Brain mode scales (`major`,
`dorian`, `phrygian`, `lydian`, `mixolydian`, `minor`, `locrian`). In row 6,
launch quantization is at column 1 and cycles through `off` to `pattern` on
each press; new pattern length is at column 2 and cycles 1 to 8 bars (default
1); Keys layout is at row 6 column 7 and toggles keys page (default) or
expanded view; scene launch quantization is at column 4 and cycles the same
choices as launch quantization; scene order is at column 5 (`scenes
descending`, the default, or `scenes ascending`). A selection shows a short
popup such as `root note: C`, `scale: dorian`, `key/scale: brain`, `launch
quantization: 1/8`, `new pattern length: 2 bars`, `Keys layout: keys page`,
`Keys layout: expanded view` or `scene launch quantize: 1/4`. Quick presses
apply in order; leaving settings mode clears queued actions. Launch XY is on
by default. Its enable setting has no pad key now and is reserved for the COM
menu.
`Brain` is one setting that replaces both root and scale and follows the XY
Brain track's current root and scale. Selecting a root key or scale pad turns
Brain off. The `custom` pad sits directly below `Brain` (row 2 column 8): tap
it to use a custom scale, or hold it to edit the 12-note keyboard. While held,
the root note stays green, included notes pulse white and notes turned off
are dim red; press a note pad to turn it off or on, and the root cannot be
turned off. Notes that are off are left out of the scale. Selecting `custom`
while Brain is on starts from the Brain's last known key and mask.

## Pattern view

- Columns are tracks 1 to 8, left to right, or tracks 9 to 16 after pressing
  the Right arrow. The Left arrow returns to tracks 1 to 8. The active bank's
  arrow is green; the other is dim white. The bank starts on tracks 1 to 8.
- Rows are patterns 1 to 8 on page 1, and patterns 9 to 16 on page 2, top to
  bottom.
- The Up arrow selects page 1 (patterns 1 to 8); the Down arrow selects page 2
  (patterns 9 to 16). The active page's arrow is green; the other is dim white.
  The page starts at page 1 each time the pad connects.
- A dark pad is a pattern the track does not hold or an empty pattern. A press
  on a pattern the track does not hold does nothing. An empty pattern that is
  playing pulses dim white.
- Light blue is a pattern with notes on tracks 1 to 8; purple is a pattern
  with notes on tracks 9 to 16. On the XY's selected track column, the playing
  pattern is light blue-green (33, pulsing) and other pattern pads with notes
  are dim light blue-green (35). A queued or playing pattern keeps its colour
  and pulses. A muted track turns its whole grid column red, including empty,
  missing and create pads; a queued or playing pad pulses red.
- Just below the last pattern a track holds, a dim white pad creates the next
  pattern (a copy of the last pattern with its notes cleared, at the new pattern
  length) and launches it.
- Hold a used pattern pad and press an empty pad in the same track to copy the
  held pattern there without launching; the empty pad can be an existing empty
  pattern or the create pad for the next slot. Release the source to end the
  copy chord.
- Press a pad to launch that track's pattern. The XY screen does not change.
  The launch writes the current scene, so it saves with the project. A muted
  track stays muted when its pattern changes.
- The active pattern is the last pattern triggered on the pad for this
  project, or the current pattern of the XY's selected track. Selecting another
  track on the XY switches the active pattern to that track's current pattern.
- The purple bottom button (CC 19) is the Shift pad. Hold it while pressing
  another control to use its alternate function. With the Shift pad held, Bar 1 to 4
  set bars 5 to 8.
- In Pattern view the right column is the track column. The top four buttons
  always show the active pattern's length (bars 1 to 4, top is bar 1; bars 5 to
  8 show pink while playing). Release a bar button to set the length; a short
  press sets bars 1 to 4 and pressing with the Shift pad held adds 4 for bars 5 to 8;
  while the Shift pad is held with a bar, the bar pads turn pink to show the target high
  bars. The bar playing now pulses, and bars beyond the length are dark.
  Holding a pattern pad and pressing a bar button, or holding a bar button and
  pressing a pattern pad, still sets that pattern's length, including the
  Shift pad offset. The fifth and sixth buttons are the FX I (green) and FX II
  (light blue) send buttons, and the seventh is the amber mixer button.
  Pressing one immediately shows its temporary fader page on every track
  column. Release it without changing a value to latch the page; tap the same
  button again or tap another send/mixer button to close or switch it. Values
  sent on a latched page are saved and persist after it closes. If you change a
  value while holding the send/mixer button, release restores all previous
  values instead of latching. Send faders use rows 0 to 7 (bottom off, top
  100%). The mixer page makes each track column a volume fader with the XY
  mixer's linear Q31 levels (seven even steps to maximum; default on the third
  row from the top) with dim/bright red mute pads on the bottom row. Pressing a
  playing pad does not mute it.
- Pattern delete view: hold Session for 0.4 s in Pattern view. Existing patterns
  with notes turn bright red, existing empty patterns turn amber, and missing
  or create pads stay dark. Hold a pattern pad for 0.4 s and release it to
  delete that pattern; later patterns on the track shift down and scene
  references are remapped. Deleting the last remaining pattern empties it.
  Releasing Session keeps the delete view; pressing Session again leaves it
  without switching mode.

## Scene mode

- The green scene button between Session and Keys turns all 64 pads into
  scenes 1 to 64. Press a pad to select that scene.
- Hold the Scene button and tap an empty scene pad to save the active scene
  there. Hold Scene and tap Session to save it to the next empty scene slot.
  Releasing Scene after a save returns to Pattern view.
- In Scene mode, hold Scene for 0.4 s to enter the delete view: every written
  scene pad turns red and pulses. Tap a scene pad to delete that scene. Press
  Scene again to return to the regular Scene view; pressing another mode
  button such as Keys also leaves the delete view.
- By default scene 1 is the top-left pad and scenes run left to right to scene
  64 at the bottom-right. With scene order ascending, scene 1 is the
  bottom-left pad and scene 64 is the top-right pad.
- The used current scene is green and other used scenes are purple. Unused
  scenes stay dark until something is saved to them. A queued scene pad pulses
  like a queued pattern: green when current, purple otherwise.

## Performance page

- Press and release Session while already in Pattern view to open Performance
  mode. Press and release Session again, or press another mode button, to leave
  it. The Session button is amber while it is open.
- The bottom three rows hold the 24 punch-in effects on the punch-in FX track.
  The bottom-left 4x3 square has the 12 percussion effects (red); the
  bottom-right 4x3 square has the 12 melodic effects (amber). Hold a pad to run
  its effect; several held pads combine. Both pulse while held.
- The three rows above them are the 24 chromatic keys for the tape track (track
  14), MIDI 53 to 76, lowest at the bottom-left. Purple pads pulse while held
  and turn white while sounding.
- The top two rows preview the FX I and FX II sends of tracks 1 to 8. The
  lower row sets 40% (green) and the top row sets 80% (light blue). Pressing
  previews both sends of that track live and release restores the previous
  values.

## Keys mode

- Bottom-left pad is the root; pads move chromatically to the right. Each row
  above starts 5 semitones above the row below (a fourth).
- With scale `major` or `minor`, pads move by scale degrees: one pad right is
  the next scale degree, and each row starts on the 4th scale degree above the
  root (3 scale degrees up), so root C starts the row above on F.
- Each track keeps its own Keys octave. Up and Down arrows transpose the
  Keys track by one octave per press. Track 3 starts one octave down;
  tracks 1, 2 and 4 to 8 start at the normal octave.
- In drum and keys page instrument Keys mode, Left and Right arrows cycle what
  column 8 does: pattern bars (default), general volume, FX I send volume,
  FX II send volume, patterns 1 to 8, patterns 9 to 16, then back to bars.
  Patterns 9 to 16 is skipped when the track has no notes in those patterns.
  Expanded view ignores Left and Right; changing track, toggling the Keys
  layout or leaving Keys mode returns column 8 to bars. In these views the
  Left and Right arrows show the current view's colour (white bars, light blue
  volume, green FX I, purple FX II, amber patterns 1 to 8, pink patterns 9 to
  16); the keys and drum pads keep their normal colours.
- Column 8 fader views: the current level row is light blue for volume and
  FX II (green for FX I), rows below are dim white and rows above dark; press
  a row to set the stored level. In the volume view the bottom pad toggles
  track mute (dim red unmuted, red muted). Pattern views use the Pattern view
  pad colours: pressing a pad launches that pattern, and the create pad for
  the next slot creates and selects it.
- Root note: any pitch class `C` to `B`. Scale: `chromatic`, `major`, `minor`,
  the seven Brain mode names or `custom`. `Brain` is one setting that replaces
  both root and scale and follows the XY Brain track's current root and scale.
  Selecting a root key or scale pad turns Brain off. `custom` is directly below
  `Brain`: hold it to show the 12-note edit keyboard (root green, on notes
  pulsing white, off notes dim red) and press note pads to toggle them; the
  root stays on. Selecting `custom` from Brain starts from the Brain's last
  known key. If Brain has no resolved scale, the saved root is kept and only
  root pitch-class pads light.
- The right column selects the Keys track: the top button (CC 89) is track 1,
  and the bottom button (CC 19) is track 8. The selected button is green and
  follows the Keys track. The Keys track is remembered across mode changes and
  is independent of the XY's selected track, so selecting another track on the
  XY does not change it; the XY can stay on one instrument while the pad plays
  another instrument track.
- Press a pad to play its note on the Keys track; release to release it.
  If several held pads map to the same note, it plays until the last of them is
  released. Duplicate press or release messages are ignored. Notes use the XY's
  normal live MIDI note path and record when the track is armed. Root notes
  are light blue and other notes are white. With scale `chromatic`, notes in
  the XY Brain's current scale are bright white and other notes are off, so you
  can see which notes are in the scale. Any note actively playing on the
  Keys track, from the XY or from the pad, turns its pad green; while recording
  is active (armed or Record held), playing notes turn red instead.
- Loopview machine track: when the Keys track's machine is `loopview`,
  Keys mode replaces the note grid with a control layout. Columns 7 and 8 are
  the FX I (green) and FX II (light blue) send faders, and columns 5 and 6 are
  the filter cutoff (amber) and resonance (pink) faders. Each fader uses all
  eight rows: the current level row is its colour, rows below are dim white and
  rows above are dark; press a row to set that level. The top two rows of
  columns 1 to 4 hold the filter on/off pad (top-left, green when on, dim white
  off) and the five filter choices: SVF, ladder and z lowpass on the top row,
  z hipass and dynamic on the row below. The selected filter is light blue and
  the others dim white. Selecting a filter does not turn the filter on. The
  bottom row of columns 1 to 4 mutes or unmutes loops 1 to 4: bright red when
  muted, dim red when the loop exists and is unmuted, dark when there is no
  loop. The other cells on the left are dark and do nothing. Changing to
  another Keys track or leaving Keys mode returns the normal Keys grid.
- Keys page (default instrument Keys mode): User settings row 6 column 7 chooses whether Keys mode starts on the keys page or in expanded view; press Keys again while already in Keys mode on
  an instrument track to toggle it. The keys page is the default. The isomorphic grid is 6x6 in the bottom left;
  the top-left 6x2 holds the 12 melodic punch-in FX (MIDI 65 to 76) in amber;
  column 7 rows 0 and 1 are green pitch bend pads (bottom bends down, the pad
  above bends up; pulsing while held; 600 cents/s ramp to +/-200 cents and
  back); column 7 row 8 toggles the arpeggiator (dim white off, green on) and
  rows 7/6/5 cycle encoder options 1/2/3 (speed, pattern, range; dim white off,
  light blue on); column 8's eight pads follow the selected column 8 view:
  active pattern bars by default (white for bars 1 to 4, pink for bars 5 to 8,
  the playing bar pulses, dark beyond length; press to set length), or the
  volume, send or pattern view chosen with Left/Right. Press Keys again to
  return to expanded view (just the 8x8 grid, with no other controls). Leaving
  Keys mode clears the temporary toggle so the next Keys press uses the saved
  Keys layout (keys page by default); a drum track keeps its drum layout.
- On a drum track, Keys mode shows a 6x4 box of light-blue pads in the bottom
  left for the 24 drum sample notes (MIDI 53 to 76), and a 6x2 group of amber
  pads in the top left for the first 12 percussion punch-in FX. A drum key
  without a sample stays dark and silent. A drum pad flashes white while its
  note plays. Hold a punch-in pad to run its effect; it pulses amber while
  held.
- The old right-column volume fader is removed from the drum page. The
  bottom pad of column 7 is a red mute modifier. Hold it and
  tap a drum pad to save that pad's level and mute it (set it to off/-30 dB);
  hold it and tap a muted drum pad to restore the level it had before muting.
  A muted pad is red, silent, and does not play until restored.
- The drum page also carries the keys page controls: column 7's top pad toggles
  the arpeggiator with its three option pads below, and column 8's eight pads
  follow the selected column 8 view: active pattern bars by default (white for
  bars 1 to 4, pink for bars 5 to 8; the playing bar pulses; dark beyond the
  pattern length; tapping a bar pad sets length), or the volume, send or
  pattern view chosen with Left/Right.

The pad is in Programmer mode, so each pad press arrives as a MIDI note (column
c, row r is note `(7 - r) * 10 + c + 11`, channel 1). The SDK's
`pattern_notes` build capability turns those into launches or mapped key notes,
and the extension only sends LED changes and never reads the pad's IN endpoint.

Limits of this build: Keys mode selects tracks 1 to 8 only; tracks 9 to 16 are
available in Pattern view through the Right arrow bank. While `pattern_notes`
is on, any MIDI input that delivers a channel 1 note-on in the grid range (11
to 88) is taken, and channel 1 CC 19 to 98 with a nonzero value changes the
track, page, bank or mode, not only the Launchpad.

Brightness is 40. See [LAUNCH_XY.md](LAUNCH_XY.md) for the full guide.

## Stuck-note probe

This build includes the Keys-mode stuck-note probe (user ask: diagnose the
remaining stuck-note bug). While Launch XY is on, the firmware writes a rolling
text log to `user/keys_probe.txt` on the OP-XY. It records raw USB-MIDI
packets, parsed incoming MIDI messages (status/channel), the note on/off
handling path (input/output note, returned track, held state, active-map and
sounding-table flags), Brain map calls, and periodic snapshots with the held
pads and per-track counts from stock's note gate map and sounding-note table.

When a stuck note happens (for example on channel 5), stop playback and copy
`user/keys_probe.txt` off the device. The last note events and the snapshot
lines show which track still has a note in `mapTr`/`tblTr` and whether the
release reached the same note/track that started it.

**Keep the stuck-note probe.** It is a permanent diagnostic in this build, not
a temporary test. Keep these parts in place:
- the `#if defined(__bfin__)` `probe` block in `pattern_notes.cpp`, including its
  `probe::` calls in `brain_note`, `note_on`/`note_off`, `settings_poll`,
  `sdk_pattern_notes_midi_in` and `sdk_pattern_notes_usb_midi`;
- the MIDI-in hook: `sdk_pattern_notes_midi_in_hook` and
  `sdk_pattern_notes_midi_in` in `pattern_notes_hooks.s`, plus its `8d579cfe`
  profile patch entry (`Probe only: log every incoming MIDI message...`);
- the USB-MIDI hook `sdk_pattern_notes_usb_midi` and its `8c06a5a0` profile
  entry, which also drops cable-1 USB-MIDI duplicates and keeps its
  `filter_usb_midi_packets` call and cable-1 filter tests.

Copy `user/keys_probe.txt` off the device after a stuck note. The next run
overwrites it.

## Build and test

```sh
python sdk.py test --extension ../open-xy-personal/extensions/launchpad
```
