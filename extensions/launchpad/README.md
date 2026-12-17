# Launchpad session

Plug a Launchpad Mini MK3 into the OP-XY's USB-C port. The XY hosts the pad
directly, with no computer in the chain.

Launch XY has two modes, selected by the top row buttons:

- **Pattern view** (Session button): launch tracks' patterns with LED feedback.
- **Keys mode** (Keys button): play an isomorphic 8x8 note grid.

On the COM screen, click encoder 4 to open the Launch XY options menu on COM's
four rows: Launch XY on/off, quantize, root note and scale. The dark grey
encoder scrolls rows and submenu choices. The light grey encoder opens a
submenu (turn right), confirms a choice (turn right in a submenu), or goes back
one level (turn left). Encoder 4 click also opens or confirms. Press M1 to go
back one level; it is the only M key the menu uses. Submenus show four choices
at a time, with `*` beside the saved choice. `brain` follows the XY Brain
track's current root and scale.

## Pattern view

- Columns are tracks 1 to 8, left to right.
- Rows are patterns 1 to 8 on page 1, and patterns 9 to 16 on page 2, top to
  bottom.
- The Up arrow selects page 2 (patterns 9 to 16); the Down arrow selects page 1
  (patterns 1 to 8). The active page's arrow is green; the other is dim white.
  The page starts at page 1 each time the pad connects.
- A dark pad is a pattern the track does not hold. A press does nothing.
- Dim white is an empty pattern. Light blue is a pattern with notes. Pulsing
  green is a pattern waiting for its launch. Solid green is the pattern playing
  now.
- Just below the last pattern a track holds, a dim red pad creates the next
  pattern (a copy of the last pattern with its notes cleared) and launches it.
- Press a pad to launch that track's pattern. The XY screen does not change.
  The launch writes the current scene, so it saves with the project.
- Press the pad of the track's current pattern to toggle that track's mute in
  the current scene. While muted, that pad is red; press it again to unmute.
  A launch of another pattern on a muted track keeps the track muted.

## Keys mode

- Bottom-left pad is the root; pads move chromatically to the right. Each row
  above starts 5 semitones above the row below (a fourth).
- With scale `major` or `minor`, pads move by scale degrees: one pad right is
  the next scale degree, and each row starts on the 4th scale degree above the
  root (3 scale degrees up), so root C starts the row above on F.
- Up and Down arrows transpose Keys mode by one octave per press.
- Root note: any pitch class `C` to `B`, or `brain` to use the XY Brain's root.
  Scale: `chromatic`, `major`, `minor`, or `brain` to use the Brain's scale.
  If `brain` is not available, root falls back to C and scale to chromatic.
- The right column selects the track: the top button (CC 89) is track 1, and
  the bottom button (CC 19) is track 8. The selected button is green.
- Press a pad to play its note on the selected track; release to release it.
  Notes use the XY's normal live MIDI note path and record when the track is
  armed. Root notes are green and other notes are white.
- On a drum track, Keys mode shows a 6x4 box of light-blue pads in the bottom
  left for the 24 drum sample notes (MIDI 53 to 76), and a 4x3 group of amber
  pads in the top left for the first 12 percussion punch-in FX. Hold a punch-in
  pad to run its effect; it pulses amber while held.

The pad is in Programmer mode, so each pad press arrives as a MIDI note (column
c, row r is note `(7 - r) * 10 + c + 11`, channel 1). The SDK's
`pattern_notes` build capability turns those into launches or mapped key notes,
and the extension only sends LED changes and never reads the pad's IN endpoint.

Limits of this build: Pattern view shows tracks 1 to 8 only (tracks 9 to 16 are
not wired yet). While `pattern_notes` is on, any MIDI input that delivers a
channel 1 note-on in the grid range (11 to 88) is taken, and channel 1 CC 19 to
97 with a nonzero value changes the track, page or mode, not only the Launchpad.

Brightness is 40. See [LAUNCH_XY.md](LAUNCH_XY.md) for the full guide.

## Build and test

```sh
python sdk.py test --extension ../open-xy-personal/extensions/launchpad
```
