# Launch XY features

Launch XY runs a Launchpad Mini MK3 from the OP-XY USB-C port. No computer is
needed. See [LAUNCH_XY.md](LAUNCH_XY.md) for the step-by-step guide.

## Top buttons

- **Session**: Pattern view. Pressing Session switches mode on release:
  releasing it in Pattern view opens the Performance page, releasing it in
  Performance returns to Pattern view, and releasing it from another mode
  selects Pattern view. Hold Session 0.5 s in Pattern view for the Pattern
  delete view.
- **Scene** (Drums button, green when active): 64 scenes. Hold Scene and tap
  an empty scene to save the active scene there; hold Scene and tap Session to
  save it to the next empty scene. Releasing Scene after a save returns to
  Pattern view. In Scene mode, hold Scene 0.5 s for the scene delete view.
- **Keys**: 8x8 note grid.
- **User**: root, scale, Brain, launch quantization, new pattern length 1 to 8,
  scene launch quantization, scene order and enable.
- **Arrows**: page and track bank in Pattern view; octave in Keys mode.

## Pattern view

- Columns are the current bank's tracks. Rows are the current page's patterns.
- Tap a pad to launch it. The dim white create pad copies the last pattern,
  clears it and launches it at the new pattern length setting.
- Hold a used pattern pad, then press an empty pad in the same track (an
  existing empty pattern, or the create pad for the next slot), to copy the
  held pattern into it without launching. Release the source pad to end the
  copy chord; a non-empty target launches normally.
- An empty pattern that is playing pulses dim white.
- Hold the purple bottom track-column button (CC 19) and tap a pattern to
  select it without launching it. The selected pattern's pad turns purple
  until a normal launch clears the selection. The bars show the selected
  pattern's length and playing bar as before.
- Light blue: notes on tracks 1 to 8. Purple: notes on tracks 9 to 16. Pulsing:
  queued or playing (an empty playing pattern pulses dim white). Dark: empty
  or missing. Muted track: red column; the mute stays on pattern change.
- Pattern delete view: hold Session 0.5 s in Pattern view. Existing patterns
  with notes show bright red, existing empty patterns amber, and missing/create
  pads dark. Tap a pattern pad to delete it; later patterns on the track shift
  down and scene references are remapped. Deleting the last remaining pattern
  empties it. Releasing Session keeps the delete view; pressing Session again
  or another mode button leaves it.
- Right column:
  - Top four: active pattern length, 1 to 8 bars (short release 1 to 4, long
    press 5 to 8; playing bar pulses; bars 5 to 8 show pink).
  - Fifth and sixth (FX I green, FX II light blue) and seventh (amber mixer):
    tap one to latch its fader page on every track column. The page stays until
    the same button is tapped again, another send/mixer button is tapped, or the
    purple pattern select button is pressed. Values sent on the page are saved
    and persist when it closes.
  - While one of those three buttons is held (0.5 s), every track column in
    the current bank becomes a temporary fader. It changes each track live and
    restores all previous values on release. The mixer's bottom row still
    toggles that track's mute.
  - The mixer page makes each grid column a track volume fader with the XY
    mixer's linear Q31 levels: seven equal steps from near-zero to maximum,
    with the default volume on the third row from the top, and dim/bright red
    mute pads on the bottom row.
  - Bottom (purple, CC 19): pattern select hold modifier. A press closes a
    latched fader page.

## Scene mode

- All 64 pads are scenes 1 to 64. Green: used current scene. Purple: other
  used scenes. Dark: unused (unless queued). A queued scene pad pulses: green
  when current, purple otherwise. A scene stays dark until something is saved
  to it.
- Holding the Scene button and tapping an empty scene saves the active scene to
  that pad. Holding Scene and tapping Session saves it to the next empty scene.
  Releasing Scene after a save returns to Pattern view.
- In Scene mode, hold Scene for 0.5 s to enter the delete view: every written
  scene pad turns red and pulses. Tap a scene pad to delete that scene. Press
  Scene again to return to the regular Scene view; pressing another mode
  button such as Keys also leaves the delete view.
- Descending order (default) starts scene 1 at top-left. Ascending order starts
  scene 1 at bottom-left; toggle it in User settings.

## Keys mode

- Isomorphic 8x8 grid: bottom-left is the root; each row above starts on the
  fourth scale degree. Scales: chromatic, major, minor and the seven Brain
  modes. Brain follows the Brain track's root and scale.
- Right column selects tracks 1 to 8. Arrows shift the selected track's octave.
- Light blue: root. White: notes. Red: sounding note. Dark: out of range, or
  outside the Brain scale in chromatic mode. With Brain on but no resolved
  scale, the saved root is kept and only root pitch-class pads are lit.
- Drum track: bottom-left 6x4 plays 24 samples (keys without a sample are dark
  and silent); top-left 6x2 triggers 12 punch-in FX. The old right-column
  volume fader is gone. The bottom pad of column 7 is a red
  mute modifier: hold it and tap a drum pad to save that pad's level and mute
  it (off/-30 dB); hold it and tap a muted pad to restore its saved level. A
  muted pad is red, silent and does not play. The drum page also has the
  arpeggiator toggle and options in column 7 and the active pattern's eight bar
  pads in column 8 (bars 5 to 8 pink).
- Instrument track hybrid: User settings row 6 column 7 chooses whether
  Keys mode starts full or hybrid; press Keys again while already in Keys mode
  to toggle it. The isomorphic grid shrinks to 6x6 at the bottom-left; the top-left
  6x2 holds the 12 melodic punch-in FX (MIDI 65 to 76); column 7 rows 0 and 1
  are pitch bend (bottom down, upper up; green, pulsing while held; ramps at
  600 cents/s to +/-200 cents and back); column 7 row 8 is the arpeggiator
  on/off button (dim white off, green on) with three option pads below it in
  rows 7/6/5 for encoder options 1/2/3 (speed, pattern, range; dim white off,
  light blue on); column 8's eight pads are the active pattern's bars 1 to 8
  (white for bars 1 to 4, pink for bars 5 to 8, the playing bar pulses, dark
  beyond length; press to set length). Press Keys again to return to 8x8;
  leaving Keys mode clears the temporary toggle and the next Keys press uses
  the saved default; a drum track keeps its drum layout.
- Duplicate pad messages are ignored. A second pad on the same pitch is suppressed and does not keep the note alive; the pad that started the note always releases it.
- Launchpad notes keep their mapped pitch through the stock Brain map, so the
  release always reaches the note that started.

## Performance page

- Press and release Session while already in Pattern view to open Performance
  mode; press and release Session again (or press another mode button) to
  leave it. The Session button is amber while it is open.
- The bottom three rows hold the 24 punch-in effects on the punch-in FX track:
  the 4x3 square on the bottom-left is the 12 percussion effects (red), and
  the 4x3 square on the bottom-right is the 12 melodic effects (amber). Pads
  run left to right, top row first. Hold a pad to run its effect; combinations
  work. Both pulse while held.
- The three rows above are 24 chromatic keys for the tape track (track 14):
  MIDI 53 to 76, lowest at the bottom-left, left to right and row by row upward.
  Purple pads; pulsing purple while held; white while sounding.
- The top two rows set the FX I and FX II send levels of tracks 1 to 8: the
  lower row sets 30% and the top row sets 75%. Both sends of that track get the
  chosen level and stay saved. Green (30%) and light blue (75%) pads.

## User settings

- Pads set root, scale, Brain, launch quantization, new pattern length,
  scene launch quantization, Launch XY enable (green or red) and scene order
  (purple descending, light blue ascending), and default key mode (row 6 column
  7: light blue full, green hybrid). Launch quantization (row 6 column
  1), new pattern length (row 6 column 2), scene launch quantization (row 6
  column 4), scene order (row 6 column 5) and default key mode (row 6 column
  7) each cycle or toggle on press. New pattern length is 1 to 8 bars (default
  1) and applies to new patterns.
  Saved in `user/launchpad.cfg` version 7. The first
  group holds launch quantization, scene launch quantization, scene order and
  enable; default key mode is at row 6 column 7, and the remaining pads are
  empty for future settings.

## Limits

- Keys mode uses tracks 1 to 8. Pattern view reaches tracks 9 to 16 with Right.
- When on, Launch XY captures channel 1 grid notes and CC 19 to 98 from any
  source. When off, only User (CC 98) is captured so settings can re-enable it.
