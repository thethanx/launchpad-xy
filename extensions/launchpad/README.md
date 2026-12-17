# Launchpad session

Plug a Launchpad Mini MK3 into the OP-XY's USB-C port. The XY hosts the pad
directly, with no computer in the chain.

## Mode 1: pattern launch

- Columns are tracks 1 to 8, left to right.
- Rows are patterns 1 to 8, top to bottom. The up and down arrows show patterns
  9 to 16.
- A dark pad is a pattern the track does not hold. A press does nothing.
- Dim white is an empty pattern. Green is a pattern with notes. Pulsing green
  is the pattern playing now.
- Press a pad to launch that track's pattern. With quantize on it starts at the
  next 4/4 bar line; while stopped it starts at once.
- User turns quantize on and off. It is on at every power-up and unplug.
- The XY screen does not change. The launch writes the current scene, so it
  saves with the project.

The extension needs the SDK's `launch_pattern` action and the grid and transport
fields in `Context`. The pad is in Programmer mode; brightness is 40.

## Build and test

Build with the SDK that has the `launch_pattern` action:

```sh
python sdk.py test --extension ../open-xy-personal/extensions/launchpad
```
