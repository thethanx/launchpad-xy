# Launchpad session

Plug a Launchpad Mini MK3 into the OP-XY's USB-C port. The XY hosts the pad
directly, with no computer in the chain.

## Mode 1: pattern launch

- Columns are tracks 1 to 8, left to right.
- Rows are patterns 1 to 8 on page 1, and patterns 9 to 16 on page 2, top to
  bottom.
- The Up arrow selects page 2 (patterns 9 to 16); the Down arrow selects page 1
  (patterns 1 to 8). The active page's arrow is green; the other is dim white.
  The page starts at page 1 each time the pad connects.
- A dark pad is a pattern the track does not hold. A press does nothing.
- Dim white is an empty pattern. Light blue is a pattern with notes. Pulsing
  green is the pattern playing now.
- Press a pad to launch that track's pattern at once. The XY screen does not
  change. The launch writes the current scene, so it saves with the project.
- Press the pad of the track's current pattern to toggle that track's mute in
  the current scene. While muted, that pad is red; press it again to unmute.
  A launch of another pattern on a muted track keeps the track muted.
- The XY does not play the pad as a MIDI note.

The pad is in Programmer mode, so each pad press arrives as a MIDI note (column
c, row r is note `(7 - r) * 10 + c + 11`, channel 1). The SDK's `pattern_notes` build capability turns that note into the same launch the
`pattern_cc` capability makes from CC 108 to 123: a pad at column c, row r acts as CC 108 + c
with value `page * 8 + r` (0 to 15), and the note is silenced. A pad for the
track's current pattern toggles stock's per-scene track mute instead. The top arrow
buttons send CC 91 (up) and CC 92 (down) on channel 1, which select page 2 and
page 1. The extension turns on both capabilities and only sends LED changes and
reads the page for the LEDs; it never reads the pad's IN endpoint.

Limits of this build: tracks 1 to 8 only (tracks 9 to 16 are not wired yet).
While `pattern_notes` is on, any MIDI input that delivers a channel 1 note-on
in the grid range (11 to 88) is taken, and any channel 1 CC 91 or CC 92 with a
nonzero value changes the page, not only the Launchpad.

Brightness is 40.

## Build and test

```sh
python sdk.py test --extension ../open-xy-personal/extensions/launchpad
```
