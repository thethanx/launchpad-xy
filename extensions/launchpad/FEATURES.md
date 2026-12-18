# Launch XY features

Launch XY runs a Launchpad Mini MK3 from the OP-XY USB-C port. No computer is
needed. See [LAUNCH_XY.md](LAUNCH_XY.md) for the step-by-step guide.

## Top buttons

- **Session**: Pattern view. Hold 0.5 s for the Performance page.
- **Scene** (Drums button, purple): 64 scenes. Hold Scene and tap an empty
  scene to save the active scene there; hold Scene and tap Session to save it
  to the next empty scene.
- **Keys**: 8x8 note grid.
- **User**: root, scale, Brain, launch quantization, scene order and enable.
- **Arrows**: page and track bank in Pattern view; octave in Keys mode.

## Pattern view

- Columns are the current bank's tracks. Rows are the current page's patterns.
- Tap a pad to launch it. The dim white create pad copies the last pattern,
  clears it and launches it.
- Hold the purple bottom track-column button (CC 19) and tap a pattern to
  select it without launching it. The bars show the selected pattern's length
  and playing bar as before.
- Light blue: notes on tracks 1 to 8. Purple: notes on tracks 9 to 16. Pulsing:
  queued or playing. Dark: empty or missing. Muted track: red column; the mute
  stays on pattern change.
- Right column:
  - Top four: active pattern length, 1 to 4 bars (playing bar pulses).
  - Fifth and sixth (FX I green, FX II light blue) and seventh (amber mixer):
    tap one to latch its fader page on every track column. The page stays until
    the same button is tapped again, another send/mixer button is tapped, or the
    purple pattern select button is pressed. Values sent on the page are saved
    and persist when it closes.
  - While one of those three buttons is held (0.5 s), one temporary fader
    appears beside the active track: directly right of its column, or directly
    left for tracks 8 and 16. It changes that track live and restores the
    previous value on release. The mixer's bottom row still toggles that track's
    mute.
  - The mixer page makes each grid column a track volume fader (top maximum,
    third row 0 dB, seventh row -60 dB) with dim/bright red mute pads on the
    bottom row.
  - Bottom (purple, CC 19): pattern select hold modifier. A press closes a
    latched fader page.

## Scene mode

- All 64 pads are scenes 1 to 64. Green: used current scene. Purple: other
  used scenes. Dark: unused. A scene stays dark until something is saved to it.
- Holding the Scene button and tapping an empty scene saves the active scene to
  that pad. Holding Scene and tapping Session saves it to the next empty scene.
- Descending order (default) starts scene 1 at top-left. Ascending order starts
  scene 1 at bottom-left; toggle it in User settings.

## Keys mode

- Isomorphic 8x8 grid: bottom-left is the root; each row above starts on the
  fourth scale degree. Scales: chromatic, major, minor and the seven Brain
  modes. Brain follows the Brain track's root and scale.
- Right column selects tracks 1 to 8. Arrows shift the selected track's octave.
- Light blue: root. White: notes. Red: sounding note. Dark: out of range, or
  outside the Brain scale in chromatic mode.
- Drum track: bottom-left 6x4 plays 24 samples; top-left 6x2 triggers 12
  punch-in FX; right column sets the volume of held drum pads.
- Duplicate pad messages are ignored. A second pad on the same pitch is suppressed and does not keep the note alive; the pad that started the note always releases it.
- Launchpad notes keep their mapped pitch through the stock Brain map, so the
  release always reaches the note that started.

## Performance page

- Hold Session for 0.5 s to open Performance mode; tap Session (or another mode
  button) to leave it. The Session button is amber while it is open.
- The bottom three rows hold the 24 punch-in effects on the punch-in FX track:
  the 4x3 square on the bottom-left is the 12 drum effects, and the 4x3 square
  on the bottom-right is the 12 instrument effects. Pads run left to right, top
  row first. Hold a pad to run its effect; combinations work. Amber pads;
  pulsing amber while held.
- The three rows above are 24 chromatic keys for the tape track (track 14):
  MIDI 53 to 76, lowest at the bottom-left, left to right and row by row upward.
  Purple pads; pulsing purple while held; white while sounding.
- The top two rows set the FX I and FX II send levels of tracks 1 to 8: the
  lower row sets 30% and the top row sets 75%. Both sends of that track get the
  chosen level and stay saved. Green (30%) and light blue (75%) pads.

## User settings

- Pads set root, scale, Brain, launch quantization, Launch XY enable (green or
  red) and scene order (purple descending, light blue ascending). Saved in
  `user/launchpad.cfg`.

## Limits

- Keys mode uses tracks 1 to 8. Pattern view reaches tracks 9 to 16 with Right.
- When on, Launch XY captures channel 1 grid notes and CC 19 to 98 from any
  source. When off, only User (CC 98) is captured so settings can re-enable it.
