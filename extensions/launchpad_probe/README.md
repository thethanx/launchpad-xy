# Launchpad probe

Probes 1 to 4, 7 and 8 of [`notes/launchpad-probe-run.md`](../../notes/launchpad-probe-run.md).
It adds one USB host driver for a Novation pad and writes what it finds to the
device's log, tagged `usb_host_ext`.

It does **not** launch patterns, light the grid or pass MIDI through. Those need
the SDK change in [`notes/upstream-proposal.md`](../../notes/upstream-proposal.md).

## What it does

1. At host start up, adds a driver for Novation's vendor ID `0x1235`, any
   product. It logs `ready vendor=1235 product=0`.
2. On each device the stack tries, logs `probe vid= pid= ... pwr=`, then `cur=`
   and `if=` for the interface being tried. `pwr` is in 2 mA units: `250` is
   500 mA.
3. On interface 0 only, reads the configuration descriptor, logs `cfg` and one
   `ep` line per endpoint, then claims the interface and logs `claim`.
   Every other interface is declined.
4. Every 8 controller updates, one 64-byte interrupt read with a 5 ms timeout.
   Every read with bytes writes an `in` line with up to 12 of them, so each
   press has its own line. An empty read writes one line, then stays quiet.
5. Every 512 controller updates, the brightness message with value 64, logged as
   `brightness`.
6. If the pad goes away, `remove` logs the counts.

## Constants to set

| Constant | Default | Set it from |
| --- | --- | --- |
| `kProduct` | `0` (any Novation product) | probe 1's `pid` line |
| `kInEndpoint`, `kOutEndpoint` | `0x81`, `0x01` | probe 2's `ep` lines |
| `kInType`, `kOutType` | `3` (interrupt) | probe 2's `type` |
| `kInLength` | `64` | a multiple of probe 2's `size` |
| `kBrightness` | `64` | probe 8's meter reading |

## Read it

Stock's log file closes about 5.3 s after power-on, so **plug the pad in, then
power on, then pull the log**. A line written after the close never reaches the
disk.

```sh
python3 tools/pull_log.py --tail 80
```

The log's own `usb host: hook ran, drivers=1` line says the driver was added.

## Test

```sh
../open-xy/sdk.py test --extension extensions/launchpad_probe
```

The test drives `descriptor.hpp` with a configuration shaped like a Launchpad
Mini MK3's. It needs no device.
