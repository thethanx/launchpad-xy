# Launchpad session

Plug a Launchpad Mini MK3 into the OP-XY's USB-C port. The XY hosts the pad
directly, with no computer in the chain.

Launch XY has three modes, selected by the top row buttons:

- **Pattern view** (Session button): launch tracks' patterns with LED feedback.
- **Keys mode** (Keys button): play an isomorphic 8x8 note grid.
- **User settings mode** (User button): set root note, scale, launch
  quantization and Launch XY enable with the pads.

In User settings mode, the top two rows are root piano keys: the second row has
white keys C to B, and the top row has black keys in one group of five, with
`Brain` at the far top-right. Row 3 has `chromatic` first, then the seven Brain
mode scales (`major`, `dorian`, `phrygian`, `lydian`, `mixolydian`, `minor`,
`locrian`), row 6 selects launch quantization (`off` to `pattern`) and the
bottom-left pad toggles Launch XY on or off. A selection shows a short popup
such as `root note: C`, `scale: dorian`, `key/scale: brain` or
`launch quantization: 1/8`. Quick presses apply in order; leaving settings mode
clears queued actions. The enable pad toggles Launch XY after settings load.
`Brain` is one setting that replaces both root and scale and follows the XY
Brain track's current root and scale. Selecting a root key or scale pad turns
Brain off.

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
  on a pattern the track does not hold does nothing.
- Light blue is a pattern with notes on tracks 1 to 8; purple is a pattern
  with notes on tracks 9 to 16. A queued or playing pattern keeps its colour
  and pulses. A muted track turns all its existing pattern pads amber; a
  queued or playing one pulses amber.
- Just below the last pattern a track holds, a dim white pad creates the next
  pattern (a copy of the last pattern with its notes cleared) and launches it.
- Press a pad to launch that track's pattern. The XY screen does not change.
  The launch writes the current scene, so it saves with the project. A muted
  track stays muted when its pattern changes.
- In Pattern view the right column has its own controls. The top four buttons
  set a pattern to 1 to 4 bars (top is bar 1) and are off unless you hold a
  pattern pad. While you hold a pattern pad they show its length: hold a
  pattern pad and press a bar button, or hold a bar button and press a pattern
  pad. If that pattern is playing, the bar playing now pulses white. The sixth
  button is amber: hold it and press a pattern pad to mute or unmute that
  track in the current scene. The bottom button is red: hold it and press a
  pattern pad to delete that pattern (the last pattern cannot be deleted).
  Pressing a playing pad does not mute it.

## Keys mode

- Bottom-left pad is the root; pads move chromatically to the right. Each row
  above starts 5 semitones above the row below (a fourth).
- With scale `major` or `minor`, pads move by scale degrees: one pad right is
  the next scale degree, and each row starts on the 4th scale degree above the
  root (3 scale degrees up), so root C starts the row above on F.
- Each track keeps its own Keys octave. Up and Down arrows transpose the
  selected track by one octave per press. Track 3 starts one octave down;
  tracks 1, 2 and 4 to 8 start at the normal octave.
- Root note: any pitch class `C` to `B`. Scale: `chromatic`, `major`, `minor`,
  or the seven Brain mode names. `Brain` is one setting that replaces both root
  and scale and follows the XY Brain track's current root and scale. Selecting
  a root key or scale pad turns Brain off. If Brain is not available, it falls
  back to root C and chromatic scale.
- The right column selects the track in Keys mode: the top button (CC 89) is
  track 1, and the bottom button (CC 19) is track 8. The selected button is
  green.
- Press a pad to play its note on the selected track; release to release it.
  If several held pads map to the same note, it plays until the last of them is
  released. Duplicate press or release messages are ignored. Notes use the XY's
  normal live MIDI note path and record when the track is armed. Root notes
  are light blue and other notes are white. With scale `chromatic`, notes in
  the XY Brain's current scale are bright white and other notes are dim white,
  so you can see which notes are in the scale. Any note actively playing on the
  selected track, from the XY or from the pad, turns its pad red.
- On a drum track, Keys mode shows a 6x4 box of light-blue pads in the bottom
  left for the 24 drum sample notes (MIDI 53 to 76), and a 6x2 group of amber
  pads in the top left for the first 12 percussion punch-in FX. A drum pad
  flashes white while its note plays. Hold a punch-in pad to run its effect;
  it pulses amber while held.
- The rightmost column on a drum track is a dim purple volume slider. Hold one
  or more drum pads and tap a slider pad to set all their volumes: top is
  +6 dB, the fourth pad down is 0 dB (default), and the bottom is off/muted. A
  muted drum pad is red (even when its note plays); hold only muted pads and
  tap the bottom again to return them all to 0 dB. The slider shows the last
  held pad's volume position in bright purple.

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

## Build and test

```sh
python sdk.py test --extension ../open-xy-personal/extensions/launchpad
```
