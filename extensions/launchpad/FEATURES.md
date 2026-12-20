# Launch XY features

Launch XY runs a Launchpad Mini MK3 from the OP-XY USB-C port. No computer is
needed. See [LAUNCH_XY.md](LAUNCH_XY.md) for the step-by-step guide.

## Top buttons

- **Session**: Pattern view. Pressing Session switches mode on release:
  releasing it in Pattern view opens the Performance page, releasing it in
  Performance returns to Pattern view, and releasing it from another mode
  selects Pattern view. Hold Session 0.4 s in Pattern view for the Pattern
  delete view.
- **Scene** (Drums button, green when active): 64 scenes. Hold Scene and tap
  an empty scene to save the active scene there; hold Scene and tap Session to
  save it to the next empty scene. Releasing Scene after a save returns to
  Pattern view. In Scene mode, hold Scene 0.4 s for the scene delete view.
- **Keys**: isomorphic note grid; starts on the keys page (default) and toggles to expanded view (just the 8x8 grid); on a `loopview` machine track, sends, filter and loop mute controls.
- **User**: root, scale, Brain, custom scale, launch quantization, new pattern
  length 1 to 8, scene launch quantization, scene order and Keys layout.
- **Arrows**: page and track bank in Pattern view; octave in Keys mode; Left/Right cycle column 8 views in drum and keys page instrument Keys mode.

## Pattern view

- Columns are the current bank's tracks. Rows are the current page's patterns.
- Tap a pad to launch it. The dim white create pad copies the last pattern,
  clears it and launches it at the new pattern length setting.
- Hold a used pattern pad, then press an empty pad in the same track (an
  existing empty pattern, or the create pad for the next slot), to copy the
  held pattern into it without launching. Release the source pad to end the
  copy chord; a non-empty target launches normally.
- An empty pattern that is playing pulses dim white.
- The purple bottom track-column button (CC 19) is the generic Shift pad.
  Hold it while pressing another control for its alternate function. With
  the Shift pad held, Bar 1 to 4 set bars 5 to 8.
- Light blue: notes on tracks 1 to 8. Purple: notes on tracks 9 to 16. On the
  XY's selected track column, the playing pattern is light blue-green (33,
  pulsing) and other pattern pads with notes are dim light blue-green (35).
  Pulsing: queued or playing (an empty playing pattern off the selected column
  pulses dim white; on the selected column it pulses light blue-green). Dark:
  empty or missing. Muted track: red column; the mute stays on pattern change.
- Pattern delete view: hold Session 0.4 s in Pattern view. Existing patterns
  with notes show bright red, existing empty patterns amber, and missing/create
  pads dark. Hold a pattern pad 0.4 s and release it to delete it; later
  patterns on the track shift down and scene references are remapped. Deleting
  the last remaining pattern empties it. Releasing Session keeps the delete
  view; pressing Session again or another mode button leaves it.
- Right column:
  - Top four: active pattern length, 1 to 8 bars (short release 1 to 4; hold
    the Shift pad and press 1 to 4 for 5 to 8; playing bar pulses; bars 5 to 8 show
    pink). While the Shift pad is held with a bar, the pads turn pink to show the target high
    bars.
  - Fifth and sixth (FX I green, FX II light blue) and seventh (amber mixer):
    pressing one immediately shows a temporary fader page on every track column.
    Release without changing a value to latch the page. The page stays until
    the same button is tapped again or another send/mixer button is tapped.
    Values sent on the page are saved and persist when it closes. Changing a
    value while holding the button restores all previous values on release and
    does not latch. The mixer's bottom row still toggles that track's mute.
  - The mixer page makes each grid column a track volume fader with the XY
    mixer's linear Q31 levels: seven equal steps from near-zero to maximum,
    with the default volume on the third row from the top, and dim/bright red
    mute pads on the bottom row.
  - Bottom (purple, CC 19): generic Shift pad. Hold it while pressing another
    control for its alternate function; Shift pad + Bar 1 to 4 sets bars 5 to 8.
    Pressing the Shift pad does not close a latched fader page.

## Scene mode

- All 64 pads are scenes 1 to 64. Green: used current scene. Purple: other
  used scenes. Dark: unused (unless queued). A queued scene pad pulses like a
  queued pattern: green when current, purple otherwise. A scene stays dark
  until something is saved to it.
- Holding the Scene button and tapping an empty scene saves the active scene to
  that pad. Holding Scene and tapping Session saves it to the next empty scene.
  Releasing Scene after a save returns to Pattern view.
- In Scene mode, hold Scene for 0.4 s to enter the delete view: every written
  scene pad turns red and pulses. Tap a scene pad to delete that scene. Press
  Scene again to return to the regular Scene view; pressing another mode
  button such as Keys also leaves the delete view.
- Descending order (default) starts scene 1 at top-left. Ascending order starts
  scene 1 at bottom-left; toggle it in User settings.

## Keys mode

- Isomorphic 8x8 grid: bottom-left is the root; each row above starts on the
  fourth scale degree. Scales: chromatic, major, minor, the seven Brain modes
  and custom. Brain follows the Brain track's root and scale. The custom pad
  is directly below Brain: tap it to select custom, or hold it to edit the
  12-note keyboard (root stays green and on, included notes pulse white, off
  notes are dim red; press a note pad to toggle it). Selecting custom from
  Brain starts from the Brain's last known key. On the normal settings
  keyboard, keys outside the chosen key/scale are dimmed (dim white for white
  keys, dim purple for black keys); chromatic dims nothing and an unresolved
  Brain lights only the saved root. The black keys are above their naturals:
  C# above C and D# above D, then F#, G# and A# above F, G and A.
- Right column selects the Keys track 1 to 8. The Keys track is independent of the XY's selected track and is remembered across mode changes and XY track changes, so two instruments can play at once. Up and Down shift the Keys track's octave.
- Column 8 views (drum and keys page instrument Keys mode): Left and Right cycle
  pattern bars (default), general volume, FX I send volume, FX II send volume,
  patterns 1 to 8 and patterns 9 to 16, wrapping. Patterns 9 to 16 is skipped
  when the track has no notes in those patterns. Expanded view ignores
  Left/Right. Volume faders use light blue for the level, green for FX I and
  light blue for FX II; rows below the level are dim white, rows above dark,
  and the volume bottom pad toggles track mute. Pattern pages launch the
  pressed pattern and create the next pattern on the create pad. Changing
  track, toggling the Keys layout or leaving Keys mode returns to bars. In
  these views the Left and Right arrows show the current view's colour: white
  bars, light blue volume, green FX I, purple FX II, amber patterns 1 to 8 and
  pink patterns 9 to 16. The keys and drum pads keep their normal colours.
- Loopview machine track: when the Keys track's machine is `loopview`,
  Keys mode shows a control layout instead of notes. Columns 7 and 8 are the
  FX I and FX II send faders; columns 5 and 6 are the filter cutoff and
  resonance faders. All eight rows of each fader are active, with the current
  level marked in the role colour and lower rows dim white. The top two rows of
  columns 1 to 4 hold filter on/off (top-left) and the five filter choices
  (SVF, ladder, z lowpass, z hipass, dynamic); the selected filter is light
  blue. The bottom row of columns 1 to 4 mutes or unmutes loops 1 to 4 (red
  muted, dim red existing/unmuted, dark absent). Other left-side pads are dark.
  Changing Keys track or leaving Keys mode returns the normal grid.
- Light blue: root. White: notes. Green: sounding note; red while recording
  is active (armed or Record held). Dark: out of range, or outside the Brain
  scale in chromatic mode. With Brain on but no resolved scale, the saved root
  is kept and only root pitch-class pads are lit.
- Drum track: bottom-left 6x4 plays 24 samples (keys without a sample are dark
  and silent); top-left 6x2 triggers 12 punch-in FX. The old right-column
  volume fader is gone. The bottom pad of column 7 is a red
  mute modifier: hold it and tap a drum pad to save that pad's level and mute
  it (off/-30 dB); hold it and tap a muted pad to restore its saved level. A
  muted pad is red, silent and does not play. The drum page also has the
  arpeggiator toggle and options in column 7 and the selected column 8 view
  (pattern bars by default, bars 5 to 8 pink; Left/Right cycle volume, sends
  and pattern pages).
- Keys page (default) and expanded view: User settings row 6 column 7 chooses
  whether Keys mode starts on the keys page or in expanded view; press Keys
  again while already in Keys mode to toggle it. The keys page is the default
  and uses a 6x6 grid at the bottom-left; the top-left
  6x2 holds the 12 melodic punch-in FX (MIDI 65 to 76); column 7 rows 0 and 1
  are pitch bend (bottom down, upper up; green, pulsing while held; ramps at
  600 cents/s to +/-200 cents and back); column 7 row 8 is the arpeggiator
  on/off button (dim white off, green on) with three option pads below it in
  rows 7/6/5 for encoder options 1/2/3 (speed, pattern, range; dim white off,
  light blue on); column 8's eight pads follow the selected column 8 view:
  active pattern bars by default (white for bars 1 to 4, pink for bars 5 to 8,
  the playing bar pulses, dark beyond length; press to set length), or the
  volume, send or pattern view chosen with Left/Right. Press Keys again to
  return to expanded view (just the 8x8 grid);
  leaving Keys mode clears the temporary toggle and the next Keys press uses
  the saved Keys layout (keys page by default); a drum track keeps its drum
  layout.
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
- The top two rows preview the FX I and FX II send levels of tracks 1 to 8:
  the lower row sets 40% and the top row sets 80%. Pressing previews both sends
  of that track live and release restores the previous values. Green (40%) and
  light blue (80%) pads.

## User settings

- Pads set root, scale, Brain, custom scale (row 2 column 8, directly below
  Brain), launch quantization, new pattern length, scene launch quantization,
  scene order (purple descending, light blue ascending) and Keys layout
  (row 6 column 7: green keys page by default, light blue expanded view).
  Root key black pads are C# above C and D# above D, then F#, G# and A# above
  F, G and A; keys outside the chosen key/scale are dimmed. Holding the custom
  pad lets you toggle the 12-note keyboard on and off. Launch quantization
  (row 6 column 1), new pattern length (row 6 column 2), scene launch
  quantization (row 6 column 4), scene order (row 6 column 5) and Keys layout
  (row 6 column 7) each cycle or toggle on press. New pattern length is 1 to 8
  bars (default 1) and applies to new patterns.
  Saved in `user/launchpad.cfg` version 8. The first
  group holds launch quantization, scene launch quantization and scene order;
  Keys layout is at row 6 column 7, and the remaining pads are empty for
  future settings. Launch XY is on by default. Its enable setting has no pad
  key now and is reserved for the COM menu.

## Limits

- Keys mode uses instrument tracks 1 to 8. The Keys track is separate from the XY's selected track. Pattern view reaches tracks 9 to 16 with Right.
- When on, Launch XY captures channel 1 grid notes and CC 19 to 98 from any
  source. When off in the saved settings, only User (CC 98) is captured.
