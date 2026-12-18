# Launch XY features

Launch XY runs a Launchpad Mini MK3 from the OP-XY USB-C port. No computer is
needed. See [LAUNCH_XY.md](LAUNCH_XY.md) for the step-by-step guide.

## Top buttons

- **Session**: Pattern view.
- **Scene** (Drums button, purple): 64 scenes.
- **Keys**: 8x8 note grid.
- **User**: root, scale, Brain, launch quantization, scene order and enable.
- **Arrows**: page and track bank in Pattern view; octave in Keys mode.

## Pattern view

- Columns are the current bank's tracks. Rows are the current page's patterns.
- Tap a pad to launch it. The dim white create pad copies the last pattern,
  clears it and launches it.
- Light blue: notes on tracks 1 to 8. Purple: notes on tracks 9 to 16. Pulsing:
  queued or playing. Dark: empty or missing. Muted track: red column; the mute
  stays on pattern change.
- Right column:
  - Top four: active pattern length, 1 to 4 bars (playing bar pulses).
  - Fifth and sixth: hold for FX I (green) or FX II (light blue) send faders.
    Send faders keep their level while held, across bar boundaries; release
    restores the previous level.
  - Seventh (amber): hold for the mixer. Grid columns become track volume
    faders (top maximum, third row 0 dB, seventh row -60 dB). The bottom row
    toggles mute: dim red when unmuted, bright red when muted. A tap does not
    change any mute.
  - Bottom (purple): tap for green confirm and red cancel to save the scene to
    the lowest free scene; hold for the scene picker, then press a scene pad.

## Scene mode

- All 64 pads are scenes 1 to 64. Green: used current scene. Purple: other
  used scenes. Dark: unused. A scene stays dark until something is saved to it.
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
- Duplicate pad messages are ignored; shared notes release on the last pad up.

## User settings

- Pads set root, scale, Brain, launch quantization, Launch XY enable (green or
  red) and scene order (purple descending, light blue ascending). Saved in
  `user/launchpad.cfg`.

## Limits

- Keys mode uses tracks 1 to 8. Pattern view reaches tracks 9 to 16 with Right.
- When on, Launch XY captures channel 1 grid notes and CC 19 to 98 from any
  source. When off, only User (CC 98) is captured so settings can re-enable it.
