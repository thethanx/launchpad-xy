# Launchpad session

Plug a Launchpad Mini MK3 into the OP-XY USB-C port. The XY hosts the pad
directly, with no computer.

Launch XY has five modes, selected by the top row buttons:

- **Pattern view** (Session): launch tracks' patterns with LED feedback.
- **Performance page** (release Session while already in Pattern view): the 24
  punch-in effects in the bottom three rows. Mode switches happen on release.
- **Scene mode** (the Drums button between Session and Keys, green when
  active): all 64 pads become scenes 1 to 64; press a pad to select that scene.
- **Keys mode** (Keys): play the isomorphic note grid. On an instrument track,
  Keys always starts on the keys page (6x6 grid with top-corner arpeggiator and
  filter pages, pitch bend, drum velocity and column 8 controls); press Keys a
  second time for expanded view (just the 8x8 grid). On a
  `loopview` track, Keys shows the loopview controls (sends, filter, loop
  mutes).
- **User settings mode** (User): set root note, scale, launch quantization,
  new pattern length, scene launch quantization and scene order.

In User settings mode, the top two rows are root piano keys: row 2 has white
keys C to B, and the top row has C# above C and D# above D, then F#, G# and A#
above F, G and A, with `Brain` at the far top-right. Keys outside the chosen
key/scale are dimmed (dim white for white keys, dim purple for black keys).
Chromatic dims nothing; an unresolved Brain lights only the saved root.
Row 3 has `chromatic` first, then the seven Brain mode scales (`major`,
`dorian`, `phrygian`, `lydian`, `mixolydian`, `minor`, `locrian`). Row 6 has
launch quantization (column 1, cycles `off` to `pattern`), new pattern length
(column 2, 1 to 8 bars, default 1), scene launch quantization (column 4) and
scene order (column 5: `scenes descending` default or `scenes ascending`). Pad
7 of row 6 (the old Keys layout setting) is dark. A selection shows a short
popup such as `root note: C`, `scale: dorian` or `scene launch quantize: 1/4`. Quick presses apply in order; leaving settings
mode clears queued actions. Launch XY is on by default; its enable setting has
no pad key and is reserved for the COM menu.

`Brain` is one setting that replaces both root and scale and follows the XY
Brain track. Selecting a root key or scale pad turns Brain off. The `custom`
pad sits below `Brain` (row 2, column 8): tap to use a custom scale, or hold to
edit the 12-note keyboard. While held, the root stays green, included notes
pulse white and notes turned off are dim red; press a note pad to turn it off
or on. The root cannot be turned off. Selecting `custom` while Brain is on
starts from the Brain's last known key and mask.

Key and scale save with the project in its companion (`open-xy.launchpad`) when
the build includes `pattern_cc`. A project without that section uses the saved
defaults from `user/launchpad.cfg`. Changing key or scale in User settings also
updates those defaults.

## Pattern view

- Columns are tracks 1 to 8, or tracks 9 to 16 with the Right arrow. The Left
  arrow returns to tracks 1 to 8. The active bank arrow is green; the other is
  dim white. The bank starts on tracks 1 to 8.
- Rows are patterns 1 to 8 on page 1, or 9 to 16 on page 2. Up selects page 1
  and Down selects page 2; the active page arrow is green. Page starts at 1.
- An existing empty pattern is dim white and pulses when it plays. A missing
  pattern is dark and does nothing. With Shift held, only the next pattern pad
  turns red and creates and launches the next pattern; pads after it stay dark.
- Light blue is a pattern with notes on tracks 1 to 8; purple for tracks 9 to
  16. On the XY's selected track column the playing pattern is light blue-green
  (33, pulsing) and other patterns with notes are dim light blue-green (35). A
  muted track turns its whole grid column red, including empty and missing
  pads; a queued or playing pad pulses.
- There is no always-visible create pad. Hold Shift to turn only the next
  pattern pad red; tap it to create and launch the next pattern (a copy of the
  last pattern with notes cleared, at the new pattern length).
- Hold a used pattern pad and press an existing empty pad (or the red Shift
  next-pattern pad) in the same track to copy the held pattern there without
  launching. Release the source to end the copy.
- Press a pad to launch that track's pattern. The XY screen does not change.
  The launch writes the current scene, so it saves with the project. A muted
  track stays muted when its pattern changes.
- The active pattern is the last pattern triggered here, or the selected
  track's current pattern. Selecting another track on the XY follows that
  track's current pattern.
- Hold Session 0.4 s for the Pattern delete view: patterns with notes are
  bright red, empty patterns amber, missing pads dark. Hold a pattern pad 0.4 s
  until it pulses, then release to delete it; later patterns shift down and
  scene references are remapped. Deleting the last pattern empties it. Releasing
  Session keeps the delete view; pressing Session again leaves it.
- The red bottom button (CC 19) is the Shift pad. Hold it while pressing
  another control for its alternate function. With Shift held at the first bar
  tap, bar buttons 1 to 4 arm bars 5 to 8.
- In Pattern view the right column is the track column. The top four buttons
  show the active pattern's length (bars 1 to 4, top is bar 1; bars 5 to 8 are
  pink while playing) and set it in two taps: tap once to arm the target (every
  other bar pad stays dark and only the target pad pulses red), then tap the
  same pulsing pad again to confirm. Tap another bar pad to arm a
  different target; release changes no length, and pressing a pattern pad
  while a target is armed launches it normally without changing its length.
  The fifth and
  sixth buttons are the FX I (light pink) and FX II (light blue) send buttons; the
  seventh is the amber mixer button. Pressing one shows its temporary fader
  page on every track column, and the active page's button pulses in its
  colour. Release without changing a value to latch the
  page; tap it again or another send/mixer button to close or switch it.
  Values sent on a latched page are saved. Changing a value while holding
  restores the previous values on release and does not latch. The mixer's
  bottom row toggles that track's mute; pressing the mixer button alone does
  not change a mute.

## Scene mode

- All 64 pads are scenes 1 to 64: green for the used current scene, purple for
  other used scenes, dark for unused. A queued scene pulses (green when
  current, purple otherwise). A scene stays dark until something is saved to it.
- Hold Scene and tap an empty scene to save the active scene there. Hold Scene
  and tap Session to save it to the next empty scene. Releasing Scene after a
  save returns to Pattern view.
- Hold Scene 0.4 s in Scene mode for the delete view: every written scene pad
  turns red and pulses. Tap a scene pad to delete it. Press Scene again to
  return; another mode button also leaves the delete view.
- Descending order (default) starts scene 1 at top-left; ascending starts
  scene 1 at bottom-left.

## Performance page

- Press and release Session in Pattern view to open it; press and release
  Session again, or press another mode button, to leave. The Session button is
  amber while open.
- Bottom three rows: the 24 punch-in effects on the punch-in FX track. The
  bottom-left 4x3 group is the 12 percussion effects (red); the bottom-right
  4x3 group is the 12 melodic effects (amber). Hold a pad to run its effect;
  release to stop. The pad pulses while held and is white while sounding.
- Next three rows: 24 tape-track keys (track 13, MIDI 53 to 76), purple,
  pulsing while held and white while sounding.
- Top two rows: FX I/FX II send previews for tracks 1 to 8 (lower row 40%,
  green; top row 80%, light blue). Pressing a pad previews both sends live;
  releasing restores the previous values.
- The right column is dark.

## Keys mode

- Keys mode follows the XY's active (selected) track, tracks 1 to 16. Changing
  the active track on the XY changes the Keys track. The right column does not
  select a track.
- Up/Down shift the active track's octave by 12 semitones per press. Each
  track keeps its own octave; track 3 starts one octave down.
- The right column keeps its Pattern view controls for the active track. The
  top four buttons show and set the active track's current pattern length in
  two taps: tap once to arm 1 to 4 bars (hold Shift at that tap for 5 to 8
  bars), then tap the pulsing pad again to confirm. Send 1 (FX I), Send 2
  (FX II) and Mixer switch grid column 8 to that
  fader for the active track; tap again to close or tap another to switch, and
  the active send or mixer button pulses in its colour. Hold
  a send or mixer button and press column 8 pads to change the live value only;
  release restores it and returns to the previous column 8 view. In Expanded
  view and loopview Keys page, column 8 is not a fader view, so Send 1, Send 2
  and Mixer are dark and do nothing. The bottom button is the Shift pad; hold
  it with Left/Right to change the column 8 view.
- Keys page (always the starting layout on instrument tracks) has the 6x6 note grid bottom-left. Press Keys a second time in Keys mode for Expanded view.
  The top corner in rows 1 and 2 switches with Left/Right between two pages:
  the arpeggiator page (default) and the filter page; the arrows show the page
  colour (purple for arpeggiator, light blue for filter). There are no top-left
  pattern bar pads. The Arpeggiator page is a 2x4 grid in columns 1 to 4 for the
  active XY track: column 1 row 1 toggle, column 1 row 2 Hold, column 2 rows
  1/2 rate up/down, column 3 rows 1/2 type up/down and column 4 rows 1/2 range
  up/down (toggle purple when on, Hold purple when on with the arp on, option
  pads purple while the arp is on, dim white when off; presses do nothing while
  the arp is off except the toggle). The Filter page uses row 1 columns 1 to 7
  for On/off, filter type left, filter type right, Frequency, Resonance,
  Envelope and Key; row 2 columns 1 to 7 are a seven-pad horizontal fader for
  the selected target. Column 7 rows 5 and 6 are dim amber Clear notes and
  Clear parameters pads on both the keys page and the drum page (hold 0.4 s
  until the pad pulses, then release; press the same pad again to clear or the
  other Clear pad to cancel; Clear notes keeps locks, Clear parameters keeps
  notes). The red Undo pad sits above them at row 4: it is bright red when undo
  is available and dim red when not, and a 0.4 s long press then release undoes
  the last recorded playing.
  Column 7 rows 7 and 8 are pitch bend up/down on an instrument track (green,
  pulsing while held; 600 cents/s ramp to +/-200 cents), and the green drum
  velocity modifiers on a drum track. Column 8
  is the active column 8 view, pattern launch by default. Press Keys a second
  time for expanded view.
- Expanded view hides the extra controls and shows just the 8x8 note grid.
- Root notes are light blue; other notes are white. With scale `chromatic`,
  notes outside the XY Brain's current scale are dim/off. An actively playing
  note turns green; while recording it turns red.
- On a drum track, Keys shows a 6x4 light-blue drum box bottom-left for MIDI
  53 to 76 and the same top-corner Arpeggiator and Filter pages as the
  keys page; the dim amber Clear notes and Clear parameters pads stay in column 7
  rows 5 and 6 (hold 0.4 s to arm, then tap the same pad to clear or the other
  pad to cancel), with the red Undo pad at row 4.
  Drum keys without a sample stay dark and silent. A playing drum pad flashes
  white. Hold the Shift pad and tap a drum pad to mute it, or tap a muted pad
  with Shift held to unmute it. Muting sets the
  drum pitch's pad level to muted (-30 dB) and blocks live hits; unmuting
  restores the saved level, or 0 dB after a project reload. Column 7 rows 7
  and 8 are the two green velocity modifiers: drum hits normally send velocity
  96; hold the upper pad to add 48 (127 at the default), or the lower pad to
  subtract 48 (48 at the default), clamped to 1 to 127; both held gives the
  normal 96. The drum page also has the column 8 view.
- On a `loopview` track, columns 7/8 are FX I (light pink) / FX II (light blue) send faders, columns 5/6
  are filter cutoff (amber) and resonance (pink), the top two rows of columns
  1 to 4 are filter on/off and the five filters, and the bottom row mutes loops
  1 to 4. Other cells are dark. Changing track or leaving Keys returns to the
  normal grid.

Column 8 views (in Drum Keys and Keys page instrument mode; Shift+Left/Right
cycle): pattern launch (default: patterns 1 to 8, then patterns 9 to 16 when
that page has notes), velocity, volume, send 1, send 2. Plain Left/Right switch
the top-corner pages (arpeggiator, filter). Tapping a right-column send or
mixer button selects its column 8 view for the active track and makes that
button pulse in its colour; holding it
previews live values and restores them on release. In the velocity view, rows
0 to 7 give 16, 32, 48, 64, 80, 96, 112 and 127. Keys notes default to row 7
(127); drum hits have their own level, defaulting to row 5 (96). The current
row is light blue-green. In the volume and send fader
views, rows set the level; the volume bottom row toggles track mute (dim red
unmuted, red muted). In pattern views, pads use Pattern view colours: light
blue with notes (pulsing while queued or playing), dim white existing empty
(pulsing while playing), red only on the next pattern pad while Shift is held.
The top pad is the first pattern of the page. Hold the Shift pad to show the
red next-pattern pad; tap it to create and launch the next pattern. Without
Shift, pads after the last existing pattern are dark and inert. Changing the XY
active track, toggling Keys page/expanded view or leaving Keys mode resets
column 8 to pattern launch, the top-corner page to the arpeggiator page and the
filter target to Frequency. Expanded view and loopview ignore Left/Right and
darken Send 1, Send 2 and Mixer; their bars and Shift pad stay active.

## Pad details

The pad runs in Programmer mode, brightness 40. Each pad press is MIDI note
`(7 - row) * 10 + column + 11` on channel 1; the extension only sends LED
changes and never reads the pad's IN endpoint. Top buttons and the right column
use channel 1 CCs 19 to 98. Keys view follows the XY's active track across all
16 tracks. While `pattern_notes` is on, any channel 1 input that sends a grid
note or a nonzero CC 19 to 98 is taken, not only the Launchpad.

## Stuck-note probe

This build keeps the Keys-mode stuck-note probe. While Launch XY is on, it
writes a rolling text log to `user/keys_probe.txt` on the OP-XY: USB-MIDI
packets, parsed messages, note handling, Brain map calls and periodic
snapshots of held pads and per-track counts. After a stuck note, stop playback
and copy the log off the device. The next run overwrites it.

Keep the probe: the `#if defined(__bfin__)` block and `probe::` calls in
`pattern_notes.cpp`; `sdk_pattern_notes_midi_in_hook` and
`sdk_pattern_notes_midi_in` in `pattern_notes_hooks.s` with its `8d579cfe`
profile entry; and `sdk_pattern_notes_usb_midi` with its `8c06a5a0` entry.

## Build and test

```sh
python sdk.py test --extension ../open-xy-personal/extensions/launchpad
```

See [LAUNCH_XY.md](LAUNCH_XY.md) for the full guide and [GUIDE.md](GUIDE.md)
for the illustrated guide.
