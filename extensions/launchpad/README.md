# Launchpad session

Plug a Launchpad Mini MK3 into the OP-XY's USB-C port. The XY hosts the pad
directly, with no computer in the chain.

## Mode 1: pattern launch

- Columns are tracks 1 to 8, left to right.
- Rows are patterns 1 to 8, top to bottom.
- A dark pad is a pattern the track does not hold. A press does nothing.
- Dim white is an empty pattern. Green is a pattern with notes. Pulsing green
  is the pattern playing now.
- Press a pad to launch that track's pattern at once. The XY screen does not
  change. The launch writes the current scene, so it saves with the project.
- The XY does not play the pad as a MIDI note.

The pad is in Programmer mode, so each pad press arrives as a MIDI note (column
c, row r is note `(7 - r) * 10 + c + 11`, channel 1). The SDK's `pattern_notes`
build capability turns that note into the same launch the `pattern_cc`
capability makes from CC 108 to 123: a pad at column c, row r acts as CC 108 + c
with value r (0 to 7), and the note is silenced. The extension turns on both
capabilities and only sends LED changes; it never reads the pad's IN endpoint.

Limits of this build: only patterns 1 to 8 on tracks 1 to 8 are shown and
launched (page 2 is not wired yet). While `pattern_notes` is on, any MIDI input
delivering a channel 1 note-on in the grid range (11 to 88) is taken, not only
the Launchpad.

Brightness is 40.

## Build and test

```sh
python sdk.py test --extension ../open-xy-personal/extensions/launchpad
```
