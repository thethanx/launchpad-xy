# Launchpad session

Plug a Launchpad Mini MK3 into the OP-XY's USB-C port. The XY hosts the pad
directly, with no computer in the chain.

Launch XY has four modes, selected by the top row buttons:

- **Pattern view** (Session button): launch tracks' patterns with LED feedback.
- **Scene mode** (the Drums button between Session and Keys, purple): all 64
  pads become scenes 1 to 64; press a pad to select that scene.
- **Keys mode** (Keys button): play an isomorphic 8x8 note grid.
- **User settings mode** (User button): set root note, scale, launch
  quantization, scene order and Launch XY enable with the pads.

In User settings mode, the top two rows are root piano keys: the second row has
white keys C to B, and the top row has black keys in one group of five, with
`Brain` at the far top-right. Row 3 has `chromatic` first, then the seven Brain
mode scales (`major`, `dorian`, `phrygian`, `lydian`, `mixolydian`, `minor`,
`locrian`), row 6 selects launch quantization (`off` to `pattern`), the
bottom-left pad toggles Launch XY on or off and the next pad toggles scene
order (`scenes descending`, the default, or `scenes ascending`). A selection shows a short popup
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
  and pulses. A muted track turns its whole grid column red, including empty,
  missing and create pads; a queued or playing pad pulses red.
- Just below the last pattern a track holds, a dim white pad creates the next
  pattern (a copy of the last pattern with its notes cleared) and launches it.
- Press a pad to launch that track's pattern. The XY screen does not change.
  The launch writes the current scene, so it saves with the project. A muted
  track stays muted when its pattern changes.
- The active pattern is the last pattern triggered on the pad for this
  project, or the current pattern of the XY's selected track.
- In Pattern view the right column is the track column. The top four buttons
  always show the active pattern's length (bars 1 to 4, top is bar 1); press
  one to set the active pattern's length. The bar playing now pulses light
  blue. Holding a pattern pad and pressing a bar button, or holding a bar
  button and pressing a pattern pad, still sets that pattern's length. The
  fifth and sixth buttons are the FX I (green) and FX II (light blue) send
  buttons: hold one to turn every track column into an 8-step temporary send
  fader (bottom off, top 100%) and press pads to set levels. The send level
  stays while held, across bar boundaries; releasing the send button restores
  all tracks' previous levels. The seventh button is the amber mixer button: hold it to turn each
  track column into a volume fader. The fader's top row is maximum volume, its
  third row is 0 dB, its seventh row is -60 dB. The bottom row toggles that
  track's mute: dim red when unmuted, bright red when muted. A tap does not
  change a mute; releasing the mixer returns to Pattern view. The bottom
  button is purple and saves scenes: tap it to
  turn the two bottom-row pads to its left into green confirm and red cancel,
  and press confirm to save the current snapshot to the lowest free scene; hold
  it to show the scene screen and press any pad to save the current snapshot to
  that scene. Pressing a playing pad does not mute it. There is no delete
  pattern button or function.

## Scene mode

- The purple scene button between Session and Keys turns all 64 pads into
  scenes 1 to 64. Press a pad to select that scene.
- By default scene 1 is the top-left pad and scenes run left to right to scene
  64 at the bottom-right. With scene order ascending, scene 1 is the
  bottom-left pad and scene 64 is the top-right pad.
- The used current scene is green and other used scenes are purple. Unused
  scenes stay dark until something is saved to them.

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
  the XY Brain's current scale are bright white and other notes are off, so you
  can see which notes are in the scale. Any note actively playing on the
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
