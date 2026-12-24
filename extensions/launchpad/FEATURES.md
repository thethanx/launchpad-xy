# Launch XY features

Launch XY runs a Launchpad Mini MK3 from the OP-XY USB-C port. No computer is
needed. See [LAUNCH_XY.md](LAUNCH_XY.md) for the full guide.

## Top buttons

- **Session**: Pattern view. Release in Pattern view for Performance page;
  release in Performance for Pattern view; release from another mode for
  Pattern view. Hold 0.4 s in Pattern view for the Pattern delete view.
- **Scene** (Drums button, green when active): 64 scenes. Hold Scene and tap
  an empty scene to save the active scene there; hold Scene and tap Session to
  save it to the next empty scene. Releasing Scene after a save returns to
  Pattern view. Hold Scene 0.4 s in Scene mode for the scene delete view.
- **Keys**: isomorphic note grid. Always starts on the keys page on an instrument
  track; press Keys a second time for expanded view (just the 8x8 grid). On a `loopview` track,
  shows sends, filter and loop mute controls.
- **User**: root, scale, Brain, custom scale, launch quantization, new pattern
  length 1 to 8, scene launch quantization and scene order.
- **Arrows**: page and track bank in Pattern view; octave of the active track
  in Keys mode; Left/Right switch the top-corner pages (arpeggiator, filter)
  in Drum Keys and keys page instrument Keys; Shift+Left/Right cycle
  column 8 views there; Send 1, Send 2 and Mixer are dark in Expanded view and
  loopview.

## Pattern view

- Columns are the current bank's tracks; rows are the current page's patterns.
- Tap a pad to launch it. With Shift held, only the next pattern pad turns
  red and creates and launches the next pattern: it copies the last pattern,
  clears its notes and sets the new pattern length. Pads after it are dark.
  Without Shift those pads are dark.
- Hold a used pattern pad, then press an empty pad in the same track (or the
  red Shift next-pattern pad) to copy it there without launching. A non-empty
  target launches normally.
- An existing empty pattern is dim white and pulses when it plays. A missing
  pattern is dark and does nothing.
- The red bottom button (CC 19) is the Shift pad. Hold it for alternate
  functions; with Shift held at the first bar tap, Bar 1 to 4 arm bars 5 to 8.
- Light blue: notes on tracks 1 to 8. Purple: tracks 9 to 16. On the selected
  track column the playing pattern is light blue-green (33, pulsing) and other
  patterns with notes are dim light blue-green (35). Pulsing: queued or
  playing. Existing empty patterns are dim white; missing patterns are dark.
  Muted track: red column; the mute stays on pattern change.
- Pattern delete view: hold Session 0.4 s. Existing patterns with notes are
  red, existing empty patterns amber, missing and create pads dark. Hold a pattern
  pad 0.4 s until it pulses, then release to delete it; later patterns shift
  down and scene references are remapped. Deleting the last pattern empties it.
  Releasing Session keeps the view; pressing Session again or another mode
  leaves it.
- Right column:
  - Top four: active pattern length 1 to 8 bars. Tap once to arm 1 to 4 bars
    (Shift held at that tap for 5 to 8 bars), then tap the pulsing pad again to
    confirm; another bar pad replaces the target. On the first tap every other
    bar pad is dark and only the target pad pulses red; while playing, the
    playing bar pulses and bars 5 to 8 show pink. Release or a pattern-pad press changes no length.
  - FX I (light pink), FX II (light blue) and mixer (amber): pressing one shows a
    temporary fader page on every track column, and the active page's button
    pulses in its colour. Release without changing a
    value to latch the page. The page stays until the same button is tapped
    again or another send/mixer button is tapped. Values on a latched page are
    saved and persist. Changing a value while holding restores all previous
    values on release and does not latch. The mixer's bottom row toggles that
    track's mute.
  - Mixer page: each column is a track volume fader with seven equal steps
    from near-zero to maximum (default volume on the third row from the top),
    and dim/bright red mute pads on the bottom row.
  - Bottom (red): Shift pad; does not close a latched fader page.

## Scene mode

- All 64 pads are scenes 1 to 64. Green: used current scene. Purple: other
  used scenes. Dark: unused (unless queued). A queued scene pulses like a
  queued pattern: green when current, purple otherwise. A scene stays dark
  until something is saved to it.
- Hold Scene and tap an empty scene to save the active scene there. Hold Scene
  and tap Session to save it to the next empty scene. Releasing Scene after a
  save returns to Pattern view.
- Hold Scene 0.4 s for the delete view: every written scene pad turns red and
  pulses. Tap a pad to delete that scene. Press Scene again to return; another
  mode button also leaves the delete view.
- Descending (default) starts scene 1 at top-left; ascending starts scene 1 at
  bottom-left.

## Performance page

- Open with Session release in Pattern view; leave with Session release again
  or another mode button. The Session button is amber while open.
- Bottom three rows: 24 punch-in effects (bottom-left 4x3 percussion, red;
  bottom-right 4x3 melodic, amber). Hold a pad to run its effect; release to
  stop. It pulses while held and is white while sounding.
- Next three rows: 24 tape-track keys (track 14, MIDI 53 to 76), purple,
  pulsing while held and white while sounding.
- Top two rows: FX I/FX II send previews for tracks 1 to 8 (lower row 40%,
  green; top row 80%, light blue). Pressing previews both sends live; releasing
  restores the previous values. The right column is dark.

## Keys mode

- Keys mode follows the XY's active track, tracks 1 to 16. Changing the active
  track on the XY changes the Keys track. The right column does not select a
  track.
- Up/Down shift the active track's octave by 12 semitones per press. Each
  track keeps its own octave; track 3 starts one octave down.
- Right column keeps the Pattern view controls for the active track: the top
  four show and set its current pattern length in two taps (tap once to arm 1
  to 4 bars, or Shift held at that tap for 5 to 8 bars; tap the pulsing pad
  again to confirm); FX I (light pink), FX II
  (light blue) and mixer (amber) switch column 8 to that fader view for the
  active track (tap toggles or switches, hold previews live and restores on
  release) and the active button pulses in its colour; the bottom red
  button is Shift. Shift acts as the create
  modifier in column 8 pattern views. In Expanded view and loopview, Send 1,
  Send 2 and Mixer are dark and do nothing; bars and Shift stay active.
- Keys page (always the starting layout on instrument tracks; press Keys a second time for Expanded view): 6x6 note grid bottom-left; the top
  corner switches with Left/Right between the Arpeggiator page (default) and
  the Filter page, and the arrows show the page colour (purple, light blue).
  There are no top-left pattern bar pads. Column 7 row 4 is the red Undo pad
  (bright red when undo is available, dim red when not; hold 0.4 s until it
  pulses, then release to undo the last recorded playing), and rows 5 and 6 are
  dim amber Clear notes and Clear parameters (hold 0.4 s until the pad pulses,
  then tap the same pad again to clear or the other Clear pad to cancel), active
  on the keys page and the drum page. The Arpeggiator page is a 2x4
  grid in columns 1 to 4 for the active XY track: column 1 row 1 toggle,
  column 1 row 2 Hold, column 2 rows 1/2 rate up/down, column 3 rows 1/2 type
  up/down and column 4 rows 1/2 range up/down (purple when on, dim white when
  off). The Filter page has row 1 columns 1 to 7 for On/off, filter type left,
  type right, Frequency, Resonance, Envelope and Key; row 2 columns 1 to 7 are
  a seven-pad horizontal fader for the selected target. Column 7 rows 7 and 8
  are pitch bend up/down on an instrument track (green, pulsing while held;
  600 cents/s ramp to +/-200 cents), and the green drum velocity modifiers on a
  drum track; column 8 is the active column 8 view (pattern launch by
  default). Press Keys a second time for expanded view.
- Expanded view hides the extra controls and shows just the 8x8 note grid.
- Root notes are light blue; other notes white. With `chromatic`, notes outside
  the Brain scale are dim/off. A playing note is green; while recording it is
  red.
- Drum Keys: 6x4 light-blue drum pads bottom-left (MIDI 53 to 76); the same
  Arpeggiator and Filter top-corner pages as Keys page, with the red Undo pad at column 7 row 4 (bright red
  when undo is available, dim red when not; hold 0.4 s, then release to undo
  the last recorded playing) and dim amber Clear notes and Clear parameters in
  column 7 rows 5 and 6 (hold 0.4 s to arm, then tap the same pad to clear or
  the other pad to cancel); column 8 as the active column
  8 view (pattern launch by default). Drum keys
  without a sample stay dark and silent. A playing drum pad flashes white.
  Hold the Shift pad and tap a drum pad to mute it; tap a muted pad while
  holding Shift to unmute. Muting sets that drum pitch's pad level to muted
  (-30 dB) and blocks live hits; unmuting restores the saved level, or 0 dB
  after a project reload. Column 7 rows 7 and 8 are the green velocity
  modifiers: drum hits normally send velocity 96; hold the upper pad to add 48
  (127 at the default), or the lower pad to subtract 48 (48 at the default),
  clamped to 1 to 127; both held gives the normal 96.
- Loopview track: columns 7/8 FX I (light pink) / FX II (light blue) sends, columns 5/6 filter cutoff and
  resonance, top two rows of columns 1 to 4 filter on/off and five filters,
  bottom row loop 1 to 4 mute. Other cells are dark.
- Column 8 views (Shift+Left/Right cycle): pattern launch (default: patterns 1
  to 8, then patterns 9 to 16 when that page has notes), velocity, volume,
  send 1, send 2. A right-column send or mixer tap selects that view for the
  active track and makes that button pulse in its colour; holding the button
  previews live values and restores them on
  release. The velocity view gives rows 0 to 7 as 16, 32, 48, 64, 80, 96, 112 and 127.
  Keys notes default to row 7 (127); drum hits have their own level, defaulting
  to row 5 (96). The current row is light blue-green. In fader views rows set level and the volume bottom row toggles track
  mute; in pattern views pads launch existing patterns or, on the single red
  next-pattern pad while Shift is held, create and launch the next pattern.
  Without Shift the next slot is dark and inert. Pattern views use Pattern
  view colours: light blue with notes, dim white existing empty, red only on
  the next pattern pad, pulsing while playing. Changing the XY active track,
  toggling Keys view or leaving Keys resets column 8 to pattern launch, the
  top corner to the arpeggiator page and the filter target to Frequency.

## User settings and saving

- Row 6: launch quantization (col 1), new pattern length (col 2), scene launch
  quantization (col 4), scene order (col 5). Col 7 is dark.
- Rows 2 and 3: root piano keys, Brain and custom scale; chromatic, major,
  dorian, phrygian, lydian, mixolydian, minor, locrian.
- Key and scale save per project in the project companion (`open-xy.launchpad`)
  when the build includes `pattern_cc`. A project without that section uses the
  saved defaults in `user/launchpad.cfg`. Changing a setting in User mode also
  saves the config defaults.
- Launch XY is on by default. Its enable setting has no pad key and is reserved
  for the COM menu.
