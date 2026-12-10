# Live pitch bend extension: current state

Rewritten 9 Dec 2026 to hold only what is checked. Each fact names the address,
file or command that shows it. Guesses and withdrawn routes are at the end.

Status: no SDK source changed. Worktree `open-xy-personal/worktrees/pitch-bend`
(branch `pitch-bend`, from `origin/staging` 8f34babd). **Plan, in order: (0) a Shift
double-tap latch that takes keys 53/54 from stock at the shared key site, (1) silence
word 47, (2) scale the 64 increments at `0x11902c00` by the cents ratio** (about 130
instructions a voice a block, 0.02 % of a 580,352-cycle block). The cheaper add at
`0x8d518130` waits for a device read of `0x84eab118`, because its unit is unknown.
Part 0 cannot be an extension today: an extension sees a queued key only after
stock handled it and cannot consume a stock control.

## The feature

While a note plays, Shift + `+` or Shift + `-` bends the track by a set range.
Double-tap Shift latches that mode on, so `+` and `-` bend without holding Shift.

Decided with the owner:

- The bend moves the whole track, so held and sequenced notes follow.
- The stock pad is silenced while the extension owns the bend.

## What the SDK has today (8f34babd)

| Need | State |
| --- | --- |
| Write a bend | No action. `Actions` = `insert_notes`, `notify`, `replace_notes`, `checkpoint` (`sdk/include/opxy/extension.hpp`) |
| Shift + key gesture | Impossible. `keys` has only `metronome = 1`, `record = 50`, `minus = 53`, `plus = 54`, `none = 256` (`extension.hpp:31-34`), and `docs/extensions.md` keeps Shift on stock dispatch |
| Double-tap Shift | Impossible. No event delivers a Shift press |
| Keep a user range | Extensions have no saved state |
| Silence the stock pad | Possible through its amount word; see below |

Claims do take chords: `metronome_checkpoint` is key 1 with `chords: [50, 53, 54]`
(`profiles/extensions.json:5`), and `tooling/extensions.py:61-65` accepts chord
keys below 56 except 26..49. So `53` (`-`) and `54` (`+`) are legal chord keys.
The Shift half is not available to an extension: no key number and no press event (see
[The two blockers](#the-two-blockers)). No upstream ask is open; the personal build takes the
keys in the SDK's own router instead.

## Verified facts

How to check any row: `python3 tools/stock_image.py dis <addr> <len>` or
`dump <addr> <len>` reads the stock image the recipe names; `app.dis` in
`/tmp/opxy-re` is the flat disassembly used for searches. The image's app window
is `0x8c000000`..`0x8dffffff`, 1,861,260 stored bytes.

### The track's live words

| Fact | Evidence |
| --- | --- |
| A track has 58 live words at `g_project + 0x4080`, `g_project` at `86bd027c` | `docs/abi-1.2.1.md:939-946` |
| `8d5acea8(project, track, index, value)` is the **live** set: `0x4080 + track*0xe8 + index*4`, then `8d5acd9c` publishes. It stores nothing | dis `8d5acea8` |
| `8d5acf28` is the **base** set: `8d58781c` and the stored project value too. Bound as `stock::set_parameter` | `sdk/platform/opxy-1.2.1/stock.hpp:97`; dis `8d5acf28` |
| `0x8d568ea8` names the words from index 42 by indexing the pointer table `0x8406e640` with `index - 42`; words **46 = pitchbend target**, **47 = pitchbend amount**, 50 = tuning, 52 = transpose | `dump 0x8406e640 0x40`, then `dump` each pointer |
| The preset keeps `bendrange` 8191 and `modulation.pitchbend` amount 16384, target 0 | `tooling/default_preset.json` |
| Shift's live state is the byte at `0x0803be1c`, read by the leaf `8d51f184` | dis `8d51f184`; `stock.hpp:101` |
| Held notes: per-track 128-pitch map `86bda258`, read `8d5b7d10` | `docs/abi-1.2.1.md:736-741` |

The word **names** are verified. That the pad's reading reaches pitch through the
46/47 pair is **not** verified; see [Open questions](#open-questions).

### The assigned pitch bend value is the preset's `engine.bendrange`

| Fact | Evidence |
| --- | --- |
| Stock's preset keys are a string pool in the image, and `bendrange` is one of them, directly after `engine`: `... version, engine, bendrange, volume, transpose, detune, width, tuning.scale, tuning.root, highpass, modulation, modwheel, target, amount, aftertouch, pitchbend, velocity ...` | `strings bend` finds `bendrange` at `0x8403a39c`; `dump 0x8403a330 0x140` shows the neighbours |
| There is a second pool with the same keys, from a second preset version, at `0x84040bb4`: `... mtime, engine, bendrange, playmode, poly, volume, params, envelope ...` | `dump 0x84040b40 0x100` |
| The harness's copy of stock's default preset has exactly that key: `"engine": {"bendrange": 8191, "volume": 16384, "transpose": 0, ...}` | `tooling/default_preset.json:3` |
| **No live track word holds a range.** The 16 words from 42 are: modwheel target/amount, aftertouch target/amount, **pitchbend target**, **pitchbend amount**, velocity sens, portamento type, tuning, width, transpose, tuning root, high pass, velocity target/amount, detune | `words 42` over the table at `0x8406e640` |

The bend range is therefore a **preset (engine) field, not one of the track's live
words**. Each track holds its own preset, so the value is per track in practice,
but it reaches the track through the preset, not through the 58-word table.

What this does **not** establish:

1. **The unit of 8191.** In the same preset `volume` is 16384 and `modulation.*.amount`
   is 16384. If 16384 is unity, `bendrange` 8191 is about 0.5 of something, and the
   same default would be 2 semitones only if that something is 4 semitones. A Q15
   reading gives 0.9999. Neither is proven.
2. **Where the running firmware reads it.** No stored pointer to either pool string
   exists (a scan of every stored payload finds none), so the parser reaches the
   keys another way. The reader of the `engine.bendrange` field is not traced yet.
3. **Whether the pad's own bend already uses it.** That would show the mapping
   directly, but the pad's chain is still untraced ([Open questions](#open-questions)).

So part 0's 200-cent stand-in stays in the code, and the note says why. The next
step is to trace the preset parser to the field's offset, which gives both the
unit and the live address the ramp should read.

### The pad and its calibration

| Fact | Evidence |
| --- | --- |
| The pad's page strings: `pitchbend.svg` at `0x84057f38`, and `fader1`, `fader2`, `stick`, `leftmax`, `rightmax`, `press left`, `press right`, `l: %d`, `r: %d` across `0x84057f30`..`0x84057fe0` | `strings pitchbend`, `strings leftmax` |
| The page's builder is `0x8d54d584` | dis `0x8d54d584` |
| The calibration record is `0x84eb59e8`. Its initialiser `8d548150` writes `+0x4 = 1024`, `+0x8 = 2048`, `+0xc = 512`, `+0x10 = 3216`, `+0x14 = 6432`, `+0x18 = 1608`, `+0x1c = 166886` (`0x28c26`), and zeroes `+0x0` and `+0x20` | dis `8d548150` |
| A second initialiser, `8c08d048`, writes the same eight values to `0x0801d808`. Two copies of the calibration exist | dis `8c08d048` |
| Neither copy has a reader. Every 32-bit immediate in the 1,861,260 bytes finds only the initialisers, and no stored word holds a pointer to either record | full scan of `app.dis`, and of every stored payload |
| `0x84eb5a60` is the page's **screen object**, not a value: the builder passes `[P4 + 0x20]` to the row lookup `0x8d520308` at `0x8d54d5ae` | dis `0x8d54d5ae`, `0x8d520308` |
| `0x8d548a54` and `0x8d548d5c` are page getters: each tests a flag byte (`0x84eb5a6c`, `0x84eb5af0`) and returns a pointer (`0x84eb5a74`, `0x84eb5af8`) | dis both |

Teenage Engineering's own guide describes the control: a pressure-sensitive strip
at the bottom left, left half bends down, right half up, and Shift + an
anticlockwise turn of the amount knob turns pitch bend off
(`teenage.engineering/guides/op-xy`, hardware overview and how-to 22.9). That is
external evidence, not from the image.

### What reaches the audio board

The GUI sends packets with id bytes. The senders sit in one run:

| Sender | Id | What it is |
| --- | --- | --- |
| `0x8d4dc534` | `0xc3` | One held note's pitch. Stores four bytes at `SP+0x1c`..`0x1f`; caller `8d58c532`; the pitch it carries is wrapped to one octave by `8d58c418`. Whole semitones only |
| `0x8d4dc584` | `0xa7` | Live-note release; callers `8d594ad8`, `8d597d6e` |
| `0x8d4dc674` | `0xb7` | Stop cleanup ping; caller `8d597d8c` |
| `0x8d4dc6a8` | `0xc9` | Project publication; caller `8d5989da` (`docs/abi-1.2.1.md:2777-2780`) |
| `0x8c08c7d4` | `0x83` | Controller sensor state: posts at `0x8c08c8fa` with the buffer at `0x8400afcc` in `R2` |
| `0x8d4dca04` | `0xc1` | Two bytes and one 32-bit word; **no caller and no stored pointer found** |

The pad's chain into `0x83`, in order:

- `8c088caa` returns `[object + 0x14] >> 10`, a 7-bit reading. The objects are
  `0x0801d7a8`, `0x0801d7c0`, `0x0801d7d8`, 24 bytes apart.
- `8c08c7d4` reads them, clears the bytes at `0x8400afcc +0`, `+1`, `+4`, `+5`,
  writes `reading + 128` at `+2` and `+6`, and posts id `0x83`. Four callers:
  `8c08ca8c`, `8c08cab2`, `8c08cad8`, `8c08cb46`.
- Its switch tables at `0x8400b088` (classes 0..3) and `0x8400b098` (0..5) store
  signed codes `-127`, `-128`, `-121`, `-120`, `-119`.
- A debug line prints a pitch bend number: `8c08ce48` loads the string
  `pitch bend` (`0x8400b0d4`) and `%d` (`0x8400b0e0`), reached from the wrapper
  `8c08d038` at `8c08d03c`, which has no caller of its own.

**Verified negative:** no traced message carries a per-track bend in cents. `0x83`
carries the sensor bytes, and nothing reads it into word 46 or 47 in the image
scan done here.

### The cents channel is a scale, not a bend

`0xc1` looks like a bend channel and is not one:

| Fact | Evidence |
| --- | --- |
| The dispatcher `8d5b1678` indexes the table at `0x840ab554` with `id - 0xa1`, for ids up to `0xc5` (guard `R2 = 0x25`) | dis `8d5b1678` |
| Case 32 is at `0x840ab5d4`, holding `0x8d5b1b98`: **id `0xC1`** | `dump 0x840ab554 0x94` |
| That case reads `B[P5+2]`, `B[P5+3]`, `[P5+4]` and calls `8d5be970(track, index, word)` | dis `8d5b1b98` |
| `8d5be970` stores at `0x86bdd830 + track*48 + index*4` and sets the byte at `0x86bdac70 + track` | dis `8d5be970` (`R6 = 0x30`) |
| The table is 8 tracks x 48 bytes = `0x180`, ending exactly at the note table `0x86bdd9b0` | arithmetic on the constants above |
| `8d5c0a70(track, note, x)` forms `0x86bdd830 + track*48` and calls `8d5c09d6(record, note, x)` | dis `8d5c0a70` |
| `8d5c09d6` reads `record + class*4`, where `class = (note - x + 84) mod 12` (divide-by-12 idiom on `0x2AAAAAAB`), and takes the base pitch from `0x86bdd9b0 + (x+60)*4`, adding `100 * class` cents | dis `8d5c09d6` |
| The 128-entry note table is rebuilt by the loop at `8d5c0b1c`, which is why a changed degree sets the dirty byte | dis `8d5c0b1c` |

So the twelve words are the cents offset of each semitone class in the track's
scale, and the `0xc1` index is the degree. **No index carries pitch bend.**

## The mode switch: double-tap Shift

Stock's behaviour, as the owner describes it on the device: `+`/`-` transpose the
**keyboard** up and down an octave, and **Shift + `+`/`-` transpose the recorded
track** up and down an octave. The SDK docs say the same of the unmodified keys in
other words: "the -/+ keys alone keep changing the track's octave" and `lowest_key`
follows it (`docs/api.md:2449-2450`). So the two keys have two stock jobs, and the
Shift form of the second one is not in the docs; the owner's reading is the record.

Requested: both stock jobs stay the default, and a **quick double tap of Shift**
switches `+`/`-` to a temporary **pitch bend**: held, they ramp the pitch of the
sounding notes in cents, up to the pitch bend value the track is assigned, and they
return to the drawn pitch when let go.

### What the SDK and stock give us (verified)

| Fact | Evidence |
| --- | --- |
| Stock's queued key dispatch is the call to `8c0b5d58` at `8c0b6184`. The SDK patches that 12-byte span (original `ffe3eafd00da0208783c0000`) and sends `queued_control` | `profiles/opxy-1.2.1.json:2263-2279`; `docs/abi-1.2.1.md:452-453` |
| The patch site is shared: `sdk_extensions_key_queue` for an extension, `sdk_buttons_key_queue` when a player declares `shiftButtons` | profile `symbols`; `sdk/platform/opxy-1.2.1/player_buttons.cpp:1-16` |
| `-` and `+` are queued keys **53 and 54** | `sdk/include/opxy/extension.hpp:31`; `player_buttons.cpp:39` |
| A unit can **take** a key from stock: `player_buttons.cpp` takes 53/54 when Shift is held (`8d51f184`), key input is enabled (byte `08023c48`), the GUI screen is the player page's mode 8, and a player declares the button. Stock then receives neither the press, its repeats, nor its release | `player_buttons.cpp:30-91`; `docs/abi-1.2.1.md:2858-2872` |
| An extension **cannot** take a key today: `queued_control` arrives "after stock handled it", and "Observers cannot transform live input or consume stock controls" | `sdk/include/opxy/extension.hpp:126-127` and the `Hooks` comment at `queued_control` |
| Shift has no key number and no press event: `keys` has `metronome`, `record`, `minus`, `plus` only | `sdk/include/opxy/extension.hpp:30-34` |
| Shift's live state exists and is readable: the byte at `0x0803be1c`, read by the leaf `8d51f184` (23 callers) | dis both |
| The controller-update hook site is `0x8c0baaf0`, in the GUI's main loop, so a poll of the Shift bit there is fast enough for a double tap | `docs/abi-1.2.1.md:452-457` |

### The two blockers

1. **No way to divert a key.** An extension sees 53/54 after stock has already
   changed the octave. To stop that, the key must be taken before dispatch, which
   today only the `player_buttons` unit does, and only on the player page.
2. **No Shift press event.** A double tap needs press edges. Shift never enters the
   key queue, so the edges must be counted by polling `0x0803be1c`.

Neither is available to an extension, and no upstream ask is open, so the personal build uses
Route 1 below.

### The two routes

| | Route 1: our own build capability | Route 2: an SDK change |
| --- | --- | --- |
| Intercept `+`/`-` | Our code goes **inside the SDK's own key unit**, not beside it. The span at `0x8c0b6184` is already replaced by the SDK's entry (`sdk_extensions_key_queue`, or `sdk_buttons_key_queue` when a player declares `shiftButtons`), and that entry calls the router `sdk_extensions_key`, which forwards to stock's dispatcher `8c0b5d58`. The take belongs in that router, before the forward: when the latch is on, take 53/54 like `player_buttons.cpp` does; when off, forward unchanged | A claim that owns 53/54 on performance screens, or a documented "take" that an extension may use |
| Double tap | Poll `0x0803be1c` on the controller-update hook `0x8c0baaf0`; two presses with no other key between, within a window, toggle the latch | `keys::shift`, delivered as a queued control |
| Ships without upstream | Yes, in this personal firmware | Only after an accepted PR |
| Cost | No new fixed site: the 12 bytes at `0x8c0b6184` stay the SDK's. Work is a new key unit (or a branch in the router `sdk_extensions_key`) and its selection in the profile's `symbols` | None to us; the site stays stock's |
| Risk | A build for 1.2.1 only, and the router is stock's own code path, so a change there must not delay the forward | A deferral rule for Shift must be agreed with the maintainers |

**Recommendation: Route 1 for this firmware.** Route 1 needs no permission and no key
number, and the diversion shape is already proven by `player_buttons.cpp`. Route 2 would be
the long-term home, but it needs an accepted upstream change and no ask is open, so this
build owns the patch.

What Route 1 still must settle before code:

1. **Where in the router the take goes.** The 12-byte site stays as the SDK has it.
   The take is a new branch in `sdk_extensions_key` (`extension_stock.cpp:217-220`)
   before `control_router.route` forwards to stock `8c0b5d58`, or a new unit that the
   profile's `symbols` selects. It needs a build selection, not new bytes at the site.
2. **The double-tap window.** A controller update is one per GUI loop; a 300 ms
   window needs that loop's rate. Not measured here.
3. **What "bend mode" shows.** The OP-XY has no spare screen; the cheapest signal is
   the bend moving, or a `notify` popup on each toggle (`notify` needs the action).
4. **The bend itself**, per the plan below.

## Part 0 as written

Status: written, host-tested, **not built, not on a device**. Worktree
`open-xy-personal/worktrees/pitch-bend`, branch `pitch-bend`.

| Piece | Where |
| --- | --- |
| Latch and take | `sdk/platform/opxy-1.2.1/bend_latch.hpp`, `bend_latch.cpp` (new) |
| Two call sites | `extension_stock.cpp`: `bend::tick()` in `sdk_extensions_controller_update` before stock's call, so this update's keys see the new latch; `if (bend::take(event)) return;` at the top of `sdk_extensions_key` |
| Unit registration | `tooling/native.py`: `bend_latch`, `bend_pitch`, `bend_pitch_hooks` in `SDK_UNITS`, all three `UNIT_SERVICES[...] = 'bend_keys'` |
| Host test | `tests/fixtures/bend_latch_service.cpp`, run against a host double of `stock.hpp` |

The rules as written:

1. **A tap is a Shift press shorter than 250 ms.** A longer press is a hold and
   cancels a pending tap, so a long hold plus a quick tap does not toggle.
2. **Two taps whose releases are within 300 ms toggle the latch.** A third tap
   starts a new pair, so it does not undo the last toggle.
3. **The take is a press of key 53 or 54 while the latch is set.** The first press
   decides the route and its repeats and release follow it, so a release still
   goes to the same place if the latch clears mid-hold. This is `player_buttons.cpp`'s
   rule, with the latch instead of the player page.
4. **Nothing else changes.** Any other key, and 53/54 while the latch is off, go on
   to `control_router.route` exactly as before. The unit is linked only with the
   `bend_keys` capability; every other collection calls `kit_absent` at its two sites.
5. **The latch holds no pitch.** It changes the keys' job and nothing else. The bend
   is momentary: the per-key route says whether a taken key is down now, and the
   release is what returns the pitch. There is no latched bend value anywhere in
   the unit.
6. **The bend ramps in cents.** `bend::cents()` moves at 600 cents a second while a
   taken key is held, stops at the range, and glides back to 0 when no key is down.
   The range and the speed are stand-ins: the assigned pitch bend value is not yet
   located (see [Open questions](#open-questions)), so part 0 uses 200 cents, and
   part 2 replaces both with the track's value and the block's own ramp.

What was checked, and how:

- The unit compiles with `-Wall -Werror` against the real `stock.hpp`, and
  `extension_stock.cpp` parses with the two new calls, both with the host compiler.
- `bend_latch_service.cpp` builds and passes: taps too far apart do not latch; two
  taps do; a repeat and the release are taken; a hold does not complete a pair; a
  taken press keeps its release when the latch clears; other keys are never taken;
  holding `-` bends 6 cents in 10 ms and stops at -200; the release glides back to
  0 with the latch still on; `+` bends the other way; nothing bends while the latch
  is off.
- The device compiler on this Mac fails on any unit (it hands host assembly to the
  Blackfin assembler), so **this code has not been compiled for the OP-XY**.
- The SDK's Python checks need Python 3.10 or later; this Mac has 3.9.6, so
  `native.py` was only parsed, not imported.

Not connected yet, and part of the same feature: `bend::cents()` is computed but
no audio code reads it. Part 2 turns it into the per-voice pitch change and replaces
the stand-in range with the track's assigned pitch bend value.

## What installs it: the `bend_keys` capability

The bend is behind its own extension now, not the plain extensions service.

| Piece | Where |
| --- | --- |
| Capability | `bend_keys` in `profiles/extensions.json`: `{"build": true}` |
| Its service | `profiles/opxy-1.2.1.json` `services.bend_keys = ["bend_keys"]`, which is what the registry check requires of every build capability an extension declares |
| Units | `bend_latch`, `bend_pitch`, `bend_pitch_hooks`, all `UNIT_SERVICES[...] = 'bend_keys'` |
| The render site | The hook record at `0x8d518820` now has `service: bend_keys`, so it is patched only in a build with the capability |
| The two router calls | `extension_stock.cpp` calls `sdk_bend_latch_take` and `sdk_bend_latch_tick` directly: a build without the capability resolves both symbols to `kit_absent`, whose 0 says "not taken" and "no tick" |
| Their fallback | `tooling/native.py` `service_fallbacks`: `fallbacks['bend_keys']`, keyed on the capability the units lose, since a fallback under `extensions` would apply only in a build that has no extensions service to call them |
| The extension | `open-xy-personal/extensions/bend_keys/extension.json`, outside the SDK checkout: a settings extension of capabilities only, no claims, actions or code. The SDK's own `extensions/` folder holds only `cpu`, which its release kit ships (`extensions/README.md`), and `tests/test_cpu_capabilities.py` and `tests/test_release.py` both check that it holds nothing else |

So a build without `bend_keys` has no latch, no key take, stock's bytes at
`0x8d518820`, and two calls to `kit_absent` (a `R0 = 0; RTS`) where the bend would be.

**One limit to know:** the key take lives in the extensions' key router, so a build
with `bend_keys` but no code extension at all has no router to take the keys in. The
take then does nothing. The render hook still runs, but `cents()` stays 0. Removing
that limit needs the key site's symbol to be selectable by `bend_keys` too, as
`control_keys` selects between `sdk_buttons_key_queue` and `sdk_extensions_key_queue`.

### The increments buffer is read by the render, not written

This decides where a bend can go, and it corrects an earlier reading of the render.

| Fact | Evidence |
| --- | --- |
| Only **two** code sites in the whole image name `0x11902c00`: `0x8d518a32` (the voice render) and `0x8d51b434` (the drum renderer). No stored payload holds a pointer to it | scan of every immediate, and of every stored payload, for `0x11902c00` |
| The render **reads** it: `R2 = 0x11902c00` → `[FP-0x28]` → `P1` → `I0 = P1` → `R3 = [I0 ++ M0]` with `M0 = 0x20`, i.e. 64 words read 32 bytes at a time | `0x8d518a32`..`0x8d518a5c` |
| The render's `P5` is its **output** buffer, the call's third argument: `P5 = R2` at the entry, restored to `[FP-0x20]` before the sample loop | `0x8d518828`, `0x8d518a62` |
| The loop's `[P5++] = R0` writes samples, not increments: the same slot is read back first, `R7 = R3 + R7 (S) || R3 = [P5]`, so it accumulates into the output | `0x8d518b78`, `0x8d518b88` |
| The only writer found is the **drum** renderer: `[P1++] = R2` with `R2 = R1 >>> 0x10` | `0x8d51b434`..`0x8d51b448` |

### The other writer is in L1 code, and it filters the buffer

The earlier scans missed it because they covered only the app window
(`0x8c000000`..`0x8dffffff`). The image also stores **48 KB of L1 code at
`0x11a00000`** (a stored block of `0xc000` bytes), and that is where the buffer's
other writer lives:

| Fact | Evidence |
| --- | --- |
| L1 code names `0x11902c00` at `0x11a043a2`, `0x11a043be` and `0x11a078f0` | disassembly of the stored block at `0x11a00000` |
| `0x11a043a2`..`0x11a043d6` **reads and rewrites** the buffer in place: `P1 = 0x11902c00`, `R2 = [P1++]`, `R1 = [P1++]`, `R2 = R2 + R3 (S)`, then `P0 = 0x11902c00` and `[P0++] = R2` | dis `0x11a04398`..`0x11a043de` |
| It mixes the buffer with a second array it reads through `P5` (`R0 = [P5++]`, `R7 * R0 (T)`), so it is an interpolation or smoothing pass, not a fresh computation from pitch | same |
| `0x11a078f0` only reads: `I1 = 0x11902c00` with `M0 = 0x100` | dis `0x11a078ec`..`0x11a078f8` |

**What this means for the entry hook:** the only other writer is a **linear filter**
over the same 64 words. A linear filter of a scaled buffer is the scaled filter of
the original, so a bend applied at the render's entry survives it: the pass cannot
recompute the pitch and throw the bend away. The bend is at worst smoothed along
with the rest of the block, which is what the pass does to every value anyway.

Still open: the order of that pass against the render, and where the second array it
mixes in comes from. Neither changes the conclusion above, because both orders keep
a linear scale.

**Answers to the two questions:**

1. **Does anything rewrite the 64 increments after `8d518820` returns?** Nothing
   can, by that address: the render never writes the buffer, it consumes it, and the
   only other site that names the address is the drum path. So the exit is the wrong
   end for a bend: samples are already computed there. The scale has to run before
   the render reads the buffer. **Who fills it for a synth voice is still not found**;
   no code site and no stored pointer names the address for that path, so the writer
   reaches it another way (a computed pointer, or a copy from a per-voice record).
2. **Is that exit always reached by a call?** Yes. `0x8d518820` appears exactly once
   in the image as stored data, at `0x84050a40` (its method-table entry), and in no
   code; the function has `LINK 0x3c` and a single `RTS`. So stock reaches it through
   the table, by a call, never by a jump. The trampoline's stack arithmetic was
   therefore sound; it was simply at the wrong end of the function.

### The `engine.bendrange` reader: not found, and what that rules out

The ramp still uses part 0's 200-cent stand-in. The reader was not traced, and an
address is **not** known, so none is written here. What the search did establish:

| Finding | Evidence |
| --- | --- |
| The key name has exactly **two** copies in the image. Resource pool: `0x8403a39c` (block `0x8403a1f4`), neighbours `version` `0x8403a38c`, `volume` `0x8403a3a8`, `transpose` `0x8403a3b0`. L2 data blob: `0x080326b0` (block `0x080100d4`, `0x2bf2c` bytes) and `0x08034d5c`, a `.preset` field-order pool (`type, drum, name, version, platform, OP-XY, octave, mtime, engine, bendrange, playmode`) | byte scan of the whole 2,373,336-byte image; block map from the loader table |
| **No code loads any of those addresses.** Search of every 32-bit immediate (stored as a hi16/lo16 pair) in every stored block gives 0 hits for `0x8403a39c`, `0x8403a38c`, `0x8403a000`, `0x84000000`, `0x080326b0`, `0x08030000` | halves search over all 491 payload-bearing blocks, app window and L1 block included |
| **No stored 32-bit pointer** to any name in the pool. The only pointer of the whole pool is to `gate` | same scan |
| No name hash: FNV prime `16777619`, FNV offset `0x811c9dc5` and djb2 `5381` appear nowhere | same scan |
| No defaults blob: `8191` appears only inside UI graphics data (`0x8405xxxx`) and as scattered values, never in a preset-default table | `u16`/`u32` scan with context |
| The **track word map has no bend-range word**. Table `0x8406e598`: word 42 `modwheel target`, 43 `modwheel amount`, 44 `aftertouch target`, 45 `aftertouch amount`, 46 `pitchbend target`, 47 `pitchbend amount`, 48 `velocity sens`, … 57 `detune`; the pointer run ends at `user11` | pointer table read directly |

The keys are therefore reached through a **runtime base**, not an address in code:
the pool is inside a loader block, and the reader must take the block's base from the
load table. A static search for an address cannot reach it. That is why the earlier
"no stored pointer to either string" held: there is no pointer anywhere.

Two consequences:

- **The unit is not established.** The only scale evidence is the preset field scale:
  `bendrange` defaults to 8191 beside `volume` 16384 and envelope `sustain` 32767 in
  the same default preset, so the field is 14-bit. Whether 8191 means 200 cents
  cannot be shown from the image.
- **The stand-in stays.** 200 cents is a guess for the default preset only. A track
  with a different bend range still ramps to 200 cents.

**The route that can close it** is a live read on the device: dump the loaded project
struct and find the word that is 8191 in a default preset and changes with
`engine.bendrange`. Tracing statically would need the loader's block table, which is
built before the app runs.

### The live read: not done, and what it needs

Checked on 2026-12-09. Two things stand in the way.

| Check | Result |
| --- | --- |
| `python sdk.py device list` (`open-xy`) | `FAIL: Expected one OP-XY in file-transfer mode, found none` |
| Any way to read a word of the device's RAM | None over MTP, which moves files only. The device's diagnostic channel is USB MIDI (`tools/benchmark.py`, which needs `python -m pip install python-rtmidi`), and the firmware answers only the requests its own build carries (`docs/profiling.md`) |

So the read takes an install and a log read, and **the probe is written and built**
(2026-12-09). `sdk/platform/opxy-1.2.1/bend_probe.cpp` is linked with `bend_keys` and
called from `bend::tick` once the project is loaded. It reads one window: the GUI's
project struct at `0x86bd027c` (`docs/abi-1.2.1.md`), from `+0x0000` to `+0x3fff`, 4096
words. That is every field below the live track block, whose 58 words a track hold no
bend range; a preset's fields are below it (`+0x3864` is a pattern's stored copy of the
same 58). Each word that is not 0 goes out as `<offset>:<value>`, five to a line,
sixteen lines a tick, so the GUI never waits for the whole scan. Two header lines give
the base and the word count, and the value at the project pointer `0x840a0524`: a project
kept somewhere else is a second build's read, from that value. The last line is
`done <n>`, the number of word lines the dump wrote.

A word is eight digits so the columns line up, an offset as few as it needs, and "the
offset	the line's" is not needed: the base line gives it, so `address = base + offset *
4`. The logger is stock's `0x8c042efc(3, "bend_probe", 1, "%s", ...)`, the one
`usb_host.cpp` uses, whose lines stop at 120 characters; `docs/build.md` puts the
device's log in `logs/`, and `usb_host.cpp` calls it the file the logger starts at each
boot. Neither has been read here.

**Volume, and its risk.** 4096 nonzero words is the worst case: 820 lines, about 68 KB
of text. Stock's debug-log ring is 64 KiB of text (`tooling/l2_loader.py`), and this
build carries no `l2_loader`. If stock's writer writes the ring through to the file,
nothing is lost; if it only flushes when the ring wraps, the start of the dump can be
lost. That is untested. A real project is far sparser than the worst case. If the pulled
log starts in the middle of a line, the next build scans the first half alone.

**The window is a bet, not a proof.** The bend range belongs to a preset, and where a
loaded preset object is kept at run time is not traced, so the read may miss it. The
window covers the project's own preset and pattern data, which is the likeliest place;
if the value is not there, the header's pointer and a second build follow it.

How to read it:

1. Install the candidate below, boot, and pull and check the log: in
   `open-xy-personal`, run `../open-xy/.venv/bin/python tools/pull_log.py`. It lists
   `logs/`, pulls the newest log to `~/opxy-logs/` and prints the checks below.
2. On the device, set `engine.bendrange` on the track to a value used nowhere else in
   the project, set `highpass` to a second one, and save the project.
3. Boot again, run the same command, and compare the two sets of `bend_probe` lines: the word
   that changed from 8191 to the first value is the bend range's, and the one that
   changed to the second is `highpass`. A dump is whole when its `base` line comes first
   and `done <n>` equals the number of word lines (`n` is hex, as the offsets are).
   `tools/pull_log.py` checks those three, and `--file <copy>` checks a copy already pulled.
   **The log closes too early, so the dump goes to a file.** Each boot's log ends at
   about 5.3 s with `[close log file]`, after `switched output mode to: audio`, in stock's
   boot too (2026-12-09: stock 104 lines, 6,832 bytes, close at 7.51 s; a candidate boot 70
   lines, 4,296 bytes, close at 5.38 s; the two differ only in the `producer_factory ... not
   registered` lines, which follow the presets on disk). Stock's logger keeps a 64 KiB ring
   (`tooling/l2_loader.py`), so a line written after the close never reaches the disk. The
   probe therefore writes `user/bend_probe.txt` through newlib's `fopen`/`fwrite`/`fclose`
   (`0x8fed0348`, `0x8fed0780`, `0x8fed00ae`, as `project_files.hpp` calls them) and keeps
   the log line as a second carrier. Its first line, `awake`, is written before the project
   is looked for: it says the tick runs even when no project is loaded. Read it with
   `python tools/pull_log.py --probe`.

   **The new OS runs** (2026-12-09, `candidate-20261209-1313`, SDK `a3894c58`): the device
   wrote `user/bend_probe.txt`, 76 bytes, holding `bend_probe done 5f` — 95 word lines, so
   the scan reached the end of the window — over the tail of an older word line
   (`fbb:03fffff fbc:ffffffff fbd:03fffff`). So the log never showed the dump only because
   its file closes at 5.3 s, and the tick does run.

   **The first whole dump, and what it lacks.** `candidate-20261209-1322` gave a whole dump
   (`~/opxy-logs/bend_probe.2.txt`, 7,347 bytes): `base 86bd027c 1000`, `pointer 8563dc68`,
   `done 62`, 98 word lines, 487 nonzero words. It holds **no 8191** — the default
   `engine.bendrange` — and no 200, 1200 or 2400, so that window carries no bend range. The
   project pointer is a different address from the GUI object, so the next build reads the
   loaded project's own block from it (`candidate-20261209-1327`, hash `b916f4e7…`, SDK
   `143bea78`); `pull_log.py` now takes any `base <address> 1000` line.

   **Stock's newlib ignores the append mode.** Each line was written with `fopen(path,
   "ab")` and `fclose`, and every line landed at offset 0, so only the last one survived.
   The file now stays open from the `awake` line to the `done` line. Build
   `candidate-20261209-1322` (hash `1448869c…`, SDK `4d08def5`) carries that.

   **A wrong check, withdrawn:** the size of `upgrade/firmware/blackfin/bin/os.ldr` does
   not say which OS boots. `docs/build.md` states that the firmware writer reads
   `/os.ldr`, not the upgrade directory, so that copy can stay at stock's 2,373,336 bytes
   after a good write. Use the device's machine menu instead: this candidate leaves out
   Macro Osc and Timestretch, so their absence is the sign that the new OS runs.
4. Set the ramp to the word's value and delete `bend_probe.cpp` and its call in
   `bend::tick`: it is a diagnostic, not part of the feature.

**The candidate package** (2026-12-09): `builds/candidate-20261209-1157/`, built from
`scratch/probe-five.json` with `build --proposed`, so the recipe is untouched and its
layout is not recorded. Five machines (fm2op, Karplus, Chords, Ring Mod, Ping Pong: Macro
Osc and Timestretch are left out because this Mac cannot compile them, `workflow.md`),
the three core extensions, `bend_keys`, SDK `5fb7219b`, image `a16fd95b…`, nine files.
Checks on the built image: it carries `bend_probe`'s tag, and the hook site at
`0x8d518820` changed from `00e80f00` to `dee22cac`, the jump. **Nothing is installed**,
and no device has run it. `candidate-20261209-1148` (one window, no `done` line) and
`candidate-20261209-1140` (three windows) are the builds it replaces.

What the build found and fixed: `extern "C"` gives a Blackfin symbol a leading
underscore, and both the router (`__asm__`, `extension_stock.cpp`) and the hook
(`.extern`, `bend_pitch_hooks.s`) name the bare one, so the first link missed
`sdk_bend_latch_take`, `sdk_bend_latch_tick` and `sdk_bend_pitch_scale`. Each definition
now carries its own `__asm__` label. A plain `bfin-elf-g++ -c` fails on this Mac (its
`g++` looks for a bare `as`, which is Apple's); the SDK's own path compiles to assembly
and assembles with the toolchain's `bfin-elf-as`, so a build here works.

One fact to lean on, from the preset file and **not** from memory:
`tooling/default_preset.json` puts `highpass` (default 0) directly after
`engine.bendrange` (8191). That the loaded struct keeps this order is the hypothesis
the read tests. A better test than "the word that is 8191": set `bendrange` to a value
used nowhere else in the project and `highpass` to another, then look for that pair in
the dump, so the word is pinned by two values and not by one default.

## Part 2 as written

Status: written, host-tested, **built with the probe as `candidate-20261209-1157`, not
installed, not on a device**. The bend now reaches every sounding synth voice. Worktree
`open-xy-personal/worktrees/pitch-bend`.

| Piece | Where |
| --- | --- |
| Site | `0x8d518820`, the render's **entry**: `LINK 0x3c`, 4 bytes `00e80f00`. Profile record: `kind hook`, `length 4`, `before 00e80f00`, `symbol sdk_bend_pitch_enter`, `call false`, `service bend_keys`, `file_offset 0x14fa7c` | `profiles/opxy-1.2.1.json`; bytes read from the image; offset from the loader block at `0x8d4d0380` |
| Why a jump and not a call | The site's own instruction is `LINK 0x3c`, not a call: a `CALL` here overwrites `RETS` with `0x8d518824`, and the render's own `UNLINK` and `RTS` would then enter it again. A `JUMP.L` leaves `RETS` as the caller set it, and `hook.inc`'s `LINK`/`UNLINK` keep it across the `CALL` to the scale | the site's bytes; `tooling/firmware.py` `branch_instruction` |
| Trampoline | `sdk/platform/opxy-1.2.1/bend_pitch_hooks.s`: `HOOK_SAVE`, `CALL sdk_bend_pitch_scale`, `HOOK_RESTORE`, then stock's own `LINK 0x3c` and `JUMP.L stock_voice_render_body` (`0x8d518824`, a definition in `tooling/native.py`). Saving and restoring keeps the call's arguments (voice, output buffer) and every other register as stock passed them, and the frame's `RETS` keeps the render's return address | assembled with `bfin-elf-as -mcpu=bf707` |
| Scaling | `bend_pitch.cpp`: the 64 words at `0x11902c00` times the factor, with `q31::multiply` and a saturating shift back | dis of the write loop; `stock.hpp:56` |
| Factor | `2^(cents/1200)` in Q30 from 12-entry tables of whole semitones, linearly between them; clamped to +/-1100 cents (2.0 at 1200 would not fit Q30 signed) | `bend_pitch.cpp` |
| The bend value | `bend::cents()` from part 0, so the ramp and the return are the latch unit's | `bend_latch.cpp` |

The accuracy: the straight line between whole semitones is at most 0.04 % of the
factor off the curve, about **one cent** at its worst, halfway between two semitones.
For a bend that is inaudible, and it is stated rather than hidden.

What is checked:

- `bend_latch_service.cpp` and `bend_pitch_service.cpp` build with `-Wall -Werror`
  and pass. The pitch test covers: exact whole semitones 0, +/-1, +/-2; the
  interpolated halfway case; the clamp at +/-1100 and beyond; 0 cents leaving the
  buffer untouched; a zero word untouched; +200 cents multiplying 1,048,576 by about
  1.1225; -200 dividing it; and a full-scale word saturating instead of wrapping.
- The trampoline assembles, and `CALL`/`SP += 4`/`RTS` are as written.
- `bend_pitch.cpp` and the latch unit pass a syntax check against the real `stock.hpp`.

What is **not** checked, and decides whether this works:

1. **The order of the L1 filter against the render, and its second array.** The only
   other writer is a linear pass over the same words, so a scale at the entry survives
   it in either order; what is not traced is where the array it mixes in comes from.
2. **The range.** Still part 0's 200-cent stand-in, because the `engine.bendrange`
   reader is not traced. See [the reader section](#the-enginebendrange-reader-not-found-and-what-that-rules-out).
3. **Anything on the device.** No build, no run.

## The bend does not reach a stock engine's voices (2026-12-09, open)

The latch works on the device and the ramp moves (`bend_state` line: `latch 1`, `takes 5`,
`peak 52`). The pitch does not. The state file's `hook 0` says the hook at `8d518820` —
which the notes above call stock's synth voice render — **never runs**, and it did not run
either with a stock engine playing nor with the build's own machines. So that address is
not the render a sounding track uses, and the scale in `bend_pitch.cpp` has no effect.

What is now in place beyond the hook: `voice.cpp.in` scales the increments just before a
machine's own render, and `tooling/adapters.py` emits that call only for a build with
`bend_keys` (SDK `d1581ed6`; the generated `fm2op/voice.cpp:292` carries it and
`module.map` resolves the symbol). That path is untested on a device.

Where the strip's bend enters stock's pitch is still untraced, and the strip's own bend
works on every engine. Finding the value it writes is the shortest way to a bend that
follows the track's range.

## The unit of `bendrange`: 8191 is 2 semitones, so 200 cents was right

Found without a dump, 2026-12-09:

| Fact | Evidence |
| --- | --- |
| The device has a **bend range control**: shift + M2 (the envelopes page), light grey knob | TE's OP-XY guide, section 14.2: "rotate the light grey knob to adjust the bend range, this is the pitch range of the pitch bend" |
| Its states are **off, 1 to 7 semitones, and one octave** | midi.guide OP-XY CC table, CC30: "Off; 1-7 St; 8=Octave"; the 2024 manual shows "off … 1 semitone …" |
| Preset `bendrange` **8191 is 2 semitones**, i.e. **200 cents** | two community references read the field as q15 over the nine steps: `op-xy-agent/docs/research/30-presets-samples.md` ("8191→6, 13653→10, 19113→14, 28671→21, 32767→24" on a finer scale) and `op-xy-replica` ("nine equal steps … 8191 on 2") |

The stand-in `kBendRangeCents = 200` is therefore **the default preset's real range,
not a guess**, and it stays (2026-12-09, SDK `cfca080f`, `candidate-20261209-1351`, image
`cc662724…`): `bend_probe.cpp` and its call in `bend::tick` are deleted, and
`tooling/native.py` links the three bend units only. The last probe pair
(`bend_probe.5.txt` with the track at 2 semitones, `bend_probe.6.txt` at 7) changed 13
words, 9 of them addresses that moved together by `0xa00`; **no word held the bend
range**, so the value the audio side uses is not in the GUI's shared memory. What stays open: a track set to another range still ramps to 200
cents, and the field's unit is not yet read from the device itself. To confirm both,
set the track's bend range on the device and read the value it shows (a zero-cost
check), and change it between two dumps to find the word the GUI keeps.

## The plan

Three parts. The first two are verified; the third has one unread unit.

0. **The mode switch.** Written: see [Part 0 as written](#part-0-as-written). A latch
   toggled by a Shift double tap counted on the controller-update hook, and a take of
   53/54 in the SDK's key unit while the latch is set. The key site's 12 bytes stay the
   SDK's; our code sits in the router that the SDK's entry calls.
1. **Silence the pad.** On the first nonzero bend, save word 47 and write 0 with
   `8d5acea8`. Keep it 0 while the bend is held, because the pad republishes every
   controller update. Restore the saved value on release, track change, project
   change, and when the extension stops.
2. **Bend in cents, momentarily.** Reserve eight DDR words, one a track, in 16.16
   fixed point, and write them from the motion callback once per controller update.
   The value rises while `bend::held` is true for - or + and returns to 0 when it
   becomes false, so no pitch is ever locked in. Only the latch decides what the two
   keys do. The insert
   is one add at `0x8d518130`, where the note's tuning joins the pitch the render
   converts, and that path serves a held note and a new one. The add is one a block
   a voice, but its unit is not yet proven, so scaling the 64 values at
   `0x11902c00` is the fallback that needs no unit beyond the ratio.

Why a native patch: the fine pitch lives on the audio core. The GUI side reaches it
only by message, and the only fine message found (`0xc1`) is the scale channel.

What this costs: one add per voice pitch, eight DDR words, two live writes and a
restore path. No allocation, no per-note walk.

### Where a sounding voice takes pitch each block (verified)

The per-block path is stock's synth voice render method:

| Fact | Evidence |
| --- | --- |
| Stock's synth voice render starts at `8d518820` (`LINK 0x3c`). It has no direct `CALL` site, so it is a method in stock's voice method table, which stock calls once per 64-sample block while a note sounds | dis `8d518820`; `docs/abi-1.2.1.md:642` |
| It first moves a block of voice values a fifth of the way to their targets: `R3 = target - current`, `R3 = R3 * R7 (T)` with `R7 = 429496730` (`0x1999999A`, 0.2 in Q31 through the fractional multiply), `R2 = current + R3`, stored back | dis `8d518844`..`0x8d518872` |
| It then **reads** the voice's 64 per-sample pitch increments from `0x11902c00` (`R2 = 294661120` at `0x8d518a32`, then `I0` and `R3 = [I0 ++ 0x20]`), and writes the block's samples to its output buffer, clamping with `MIN(R3, 21474836)` | dis `0x8d518a32`..`0x8d518b18`; see [The increments buffer](#the-increments-buffer-is-read-by-the-render-not-written) |
| `0x11902c00` is the SDK's `kPitchIncrements`: "64 per-sample phase increments of the voice being rendered" | `sdk/platform/opxy-1.2.1/stock.hpp:56` |
| The drum renderer uses the same buffer at `0x8d51b434`, and publishes it shifted right by 16 | dis `0x8d51b434`; `sdk/platform/opxy-1.2.1/drum_voice.cpp.in:275-278` |
| The three readers of the scale table are at note-start time (`8d5be98a`, `8d5c0a7e`) and in a copy (`8d5c0aa6`), so they are not the bend path | dis each |

### The voice fields the render uses (verified)

`P3` is the voice object, the render's first argument. The increment loop uses
four of its fields, and it **writes all four back**:

| Field | What the loop does with it |
| --- | --- |
| `[P3+0x8]` | Read at the start of each 8-sample group, and written again after the group at `0x8d518abc` |
| `[P3+0xc]` | Read beside it and written back at `0x8d518aae`: `R2 = [P3+0xc] + R3`, then `[P3+0xc] = R2`, and the pair is recombined by `8d5180a0` |
| `[P3+0x2c]` | Advanced per group: `R2 = R2 + [P3+0x2c]`, `[P3+0x2c] = R2` (`0x8d518b98`) |
| `[P3+0x30]` | Advanced per group beside it: `R0 = R2 + [P3+0x30]`, `[P3+0x30] = R0` (`0x8d518ba2`) |

The two pairs are accumulators that the loop advances itself. They are not
targets that another part of stock sets each block.

The loop also reads `[P3+0x10]`, `[P3+0x14]`, `[P3+0x18]`, `[P3+0x1c]`, `[P3+0x20]`
and `[P3+0x24]` as fixed weights, and nothing writes them here.

The helpers:

| Helper | What it computes |
| --- | --- |
| `8d518068(x)` | A bump: `x * (1 - x)` shifted and squared, then `-0.5` and doubled. A shaping curve, not a conversion |
| `8d51803c(x)` | `x >> 1`, plus 0.5, squared, minus 0.25, doubled. Another shaper |
| `8d5180a0(a, b)` | Wraps `a` into `-b .. -b + 2^31` by adding `0x80000000` when it runs past `0x7fffffff - b`. A phase wrap |
| `8d5180e8` | Reads a table with 20-byte entries at `0x84eaafc4` and `0x84eab118`, and copies a word from it when its second argument is not 0 |
| Table `0x84050a84` | 8-byte entries of two Q31 words, read at `P0 = 0x84050a84 + 8*frac` with `frac = value & 0x7f` and an octave index from `value >> 7`. The loop interpolates between two neighbours with weights from the fraction. Entry 0 is `(0x4c3119e8, 0xffff19e8)`, entry 1 `(0x4c301970, 0x00001a60)`: the first word falls very slowly and the second rises from about zero |

### The conversion is `8d5180e8` (verified)

The render does convert the note's pitch. It calls the helper `8d5180e8` twice a
block, once for the block's pitch and once for the next one:

| Fact | Evidence |
| --- | --- |
| First call: `R0 = [P3+0x24]`, `R1 = [P3+0x28]`, `R2 = [P3+0x20]` | `0x8d51896e`, arguments set at `0x8d518962`..`0x8d51896a` |
| Second call: the same, with `R1 = [P3+0x28] + 1` | `0x8d51897c`..`0x8d518988` |
| The loop then interpolates between the two results across the block's 64 samples | `0x8d518a3e`..`0x8d518b40` |
| Inside the helper, `R2 *= 0x14` (20) indexes a table of 20-byte records at `0x84eaafc4`, and `[record+0x4]` is copied to the caller's pointer | `0x8d5180ee`..`0x8d518110` |
| `R0 *= 0x28` (40) indexes a table of 40-byte records at `0x84eab118`, and **`[record+0x20]` is added to the pitch**: `R1 = R1 + R7` | `0x8d518112`..`0x8d518134` |
| The result is `0x84caad44 + index*40` plus that product, so the output is an absolute value looked up by index with the pitch as a term | `0x8d518124`..`0x8d51813e` |
| The helper has four callers: the two in this render, and `0x8d568ade` and `0x8d568af8` in the note-start path, with the same bracketed pitch and pitch+1 | dis each |

So the pitch field the render converts is **`[P3+0x28]`**, and the place the note's
tuning joins it is the one add at **`0x8d518130`**. That add is shared by a new note
and a sounding one, which is exactly the property the feature needs.

### What fills `0x84eab118` (checked)

I looked for the boot fill and did not find one:

| Check | Result |
| --- | --- |
| Is the table in the image? | **No.** No loader block covers `0x84eab118`, so it is memory that the image does not store: it starts zeroed and is filled at run time |
| Every immediate in `0x84ea0000`..`0x84eb0000` | Only **8 distinct addresses** in the whole range: `0x84eaafc4` (5 refs), `0x84eab118` (6), `0x84eab280` (2), `0x84eab380` (1), `0x84eab39c` (59), `0x84eaf2c0` (2), `0x84eaf2c8` (5), `0x84eaf4e8` (3) |
| Every reference to `0x84eab118` | All six are inside the voice code at `0x8d518xxx` (`0x8d518102`, `0x8d51814e`, `0x8d5182f6`, `0x8d5183f8`, `0x8d51844c`, and the base copy in `0x8d5180e8`). None is a store base from a boot routine |
| What the record's fields are | `[record+0x20]` is the value added to the pitch at `0x8d518130`. At `0x8d518456` the same field is summed with `[record+0x24]` and stored into `[P3+0x20]`, which then indexes the third table as `0x84caad44 + index*7284` (`R6 = 0x1c74` at `0x8d51847e`). So `[P3+0x20]` is derived data, not a raw setting |

So no code in this image fills the table by direct address, and its contents
cannot be read from the image. Two possibilities remain: a copy or decompression
at boot through a computed pointer, or a fill from the GUI side.

### Can our offset go there as one add?

| Question | Answer |
| --- | --- |
| Is there a single add site? | Yes, `0x8d518130` (`R1 = R1 + R7`), in a helper with four callers |
| Is it one add for a held note and a new one? | Yes: the start path and the render call the same helper |
| Is its unit cents? | **Unknown, and not settleable from the image.** The value comes from the runtime table, and no code fills that table by address |

**Verdict: the add is not usable as-is.** The site is right and the code path is
right, but an offset added there would be in the table's unit, and that unit is
unknown. Writing cents into it could be wrong by any factor.

What would make it usable, in order of cost:

1. **Read `0x84eab118` on a device or simulator** with one note held, then the
   same note an octave up. Two records side by side give the unit directly.
2. **Find the fill.** The immediate scan leaves a computed-pointer copy as the
   likely route; a data watchpoint on the address would show it.
3. **Use the ratio instead.** Scaling the 64 values at `0x11902c00` by the cents
   ratio needs no unit at all and is the only option that stands on what is verified
   today. It costs about 130 instructions a voice a block, 0.02 % of a block: see
   [Cost of scaling the 64 increments](#cost-of-scaling-the-64-increments).

### Cost of scaling the 64 increments

The budget, from the SDK's own figures: a block is 64 frames and **580,352 cycles**
at the OP-XY's clock (1.45 ms, `docs/cpu-capabilities.md`, Budgets). A synth voice
is *aimed* to stay under 15,000 instructions a block, and is likely to drop audio
above 24,000 (`docs/api.md#cpu`). The block rate is 44,100 / 64 = **689 blocks a
second**.

The work, counted the way the SDK counts its own loops ("a hardware loop of two
instructions a word", `docs/cpu-capabilities.md`): one multiply and one store per
word over 64 words is **128 instructions**, plus a few for setup and the count, so
about **130 instructions a voice a block**.

| Case | Instructions a block | Share of a 580,352-cycle block | Share of the 15,000 aim for one voice |
| --- | --- | --- | --- |
| One voice | ~130 | 0.02 % | 0.9 % |
| A full track, 8 voices | ~1,040 | 0.18 % | 6.9 % of one voice's aim |
| Every voice slot, 27 | ~3,510 | 0.6 % | - |

Per second, eight bent voices cost about 0.7 million instructions: on a core of
hundreds of MHz, well under one percent of the machine.

These are counts of work, not a device measurement, and the note says so. The
figure could rise with pipeline stalls on the device, but not by the two orders of
magnitude that would make it matter. The add at `0x8d518130` would cost about two
instructions a voice a block, so it is roughly 60 times cheaper; both are small
against a block.

Two implementation cautions, both from the code read above:

1. A Q31 increment times a ratio above 1 can pass `0x7fffffff`. Use a saturating
   multiply and clamp, as `q31::saturate` does (`docs/api.md#cpu`).
2. The drum renderer publishes the same buffer shifted right by 16
   (`drum_voice.cpp.in:275-278`), so a scale applied before that shift must use the
   same domain, or it will bend drums by 65,536 times too much.

### Which one to build: the ratio or the add

**Build the ratio now.** Reasons, in order:

1. It stands on verified facts: the buffer address, the 64 values, and the block
   rate. It needs no unit that the image cannot give.
2. It costs 0.02 % of a block a voice, which is nine tenths of one percent of the
   per-voice aim. The budget does not decide this question.
3. It is the only path that can ship before a device read. The add needs
   `0x84eab118` read at two pitches first.

Switch to the add later if a device read shows cents. It is 60 times cheaper and
serves a held note and a new one through one site, so it is the better long-term
route; it is simply not provable yet.

### A correction to the earlier review

The rewritten note dropped `0x84eab39c` as uncheckable. That was wrong: it is one
of the eight addresses in the region and the most used of them, with **59
references**, two of which are in the GUI code (`0x8c0ba2de`, `0x8c0ba2f2`). Its
role is still unknown, and it sits `0x284` above the 40-byte table, so it may be
related to it. It is recorded here as an open lead, not as a fact.

### What the SDK change needs

1. An event action `pitch_bend`, `event: "motion"`, `exclusive: true`, no
   `requires`, in the style of `monitor_input`.
2. One `MotionActions` function, appended last, taking cents in 16.16 fixed point
   and refusing a track that is not an instrument track.
3. A bit in `sdk/platform/extension_runtime.hpp` in registry order.
4. The adapter in `sdk/platform/opxy-1.2.1/extension_stock.cpp`: the audio-side
   patch, the eight DDR words, and the word 47 save/restore above.
5. The extension side: the Shift gesture (subject to the maintainer answer), a
   `DoubleTap` for the latch, and one fixed range from `extension.json`.

## Withdrawn and closed routes

| Route | State | Reason |
| --- | --- | --- |
| Retune held notes through `0xc3` | **Withdrawn** as the bend | It carries whole semitones (`8d4dc534` stores bytes, `8d58c418` wraps by 12). Stepwise pitch is not usable for a bend. Kept only as a fallback in a build without the native patch |
| Hook the `0xc1` cent channel | **Withdrawn** | `0xc1` sets a scale degree; the twelve words hold no bend |
| Write the pad's own live value | **Closed** | The value is a sensor field `[object+0x14] >> 10` that the driver refills every update, and `8c08c7d4` writes the published bytes and posts them inside one function. There is no stable place to write |
| Post our own `0x83` payload | **Rejected** | Stock posts `0x83` every controller update, so two writers race; `Actions` has no raw-message call |
| Portamento glide over semitone steps | **Rejected** | The steps are still semitone jumps, and glide adds lag the gesture does not have |
| Overlay one of the 58 live words (track control, SDK 1.9) | **Open, one test** | Free of SDK change, but no word is shown to be a fine pitch applied to held notes |

## Open questions

1. **The double-tap window and the controller-update rate.** Not measured here.
   `0x8c0baaf0` runs once a GUI loop; 300 ms must be a whole number of those. The
   same rate sets how coarsely the 600 cents a second ramp lands.
2. **The unit of `engine.bendrange` and where the firmware reads it.** The setting
   is found ([above](#the-assigned-pitch-bend-value-is-the-presets-enginebendrange));
   its unit and its reader are not. Until they are, the ramp keeps the 200-cent
   stand-in. The trace is the preset parser: the key's field offset gives both the
   unit and the live address to read.
3. **The unit of the add at `0x8d518130`.** The site is found and shared by start
   and render, and no code in the image fills its table. A device or simulator read
   of `0x84eab118` at two pitches is the cheapest way to get the unit.
4. **The role of `0x84eab39c`.** It has 59 references, two in the GUI code, and
   sits `0x284` above that table. It may be the structure that feeds it.
5. **Where stock applies the pad's bend.** Now that the per-block site is known,
   this is a narrower question: does the pad's value change one of those fields,
   or does it reach the increments another way? An answer may show a better insert
   point than option 1 above.
6. **Shift as a claim key or a held bit.** Not asked upstream. The personal build takes
   the keys in the SDK's own router and polls the Shift bit, so Route 1 is permanent here.

A device test would answer questions 1 and 2 quickly: hold a note, touch the pad,
and watch what moves, and watch the Shift bit while double tapping. That needs the owner's instruction. Nothing here is
verified on a device.

## History: what was wrong, and how it was corrected

Kept short, because these are settled:

- `0x84eb5a60` was first called the pad's value. It is the page's screen object.
- `0x83` was once listed among messages with no traced payload, then wrongly
  described as carrying a bend. It carries sensor bytes; no traced message carries
  a bend.
- The `0xc1` table was first given 52 bytes a track, from the harness's `0x1a0`
  address range. The stride is 48, and `0x1a0` is the range the harness varies.
- The twelve words were first taken for modulation slots. Reading `8d5c09d6`
  showed they are scale degrees.
- The pad's calibration looks dormant: two copies, neither read.
- The retune through `0xc3` was the first plan and is now only a fallback, because
  it cannot give a smooth bend.

## The 0xa1 crossing carries one word, and any index (2026-12-10)

Traced at the owner's request, statically, with `tools/stock_image.py dis`.

| Fact | Evidence |
| --- | --- |
| `8d5acf28`, the setter the unit calls, writes the live word at `project + 0x4080 + track*0xe8 + index*4` and then calls `8d5acd9c(project, track, index)` | dis `0x8d5acf9c` `[P1] = R7`, `0x8d5acf9e` `CALL 0x8d5acd9c`; `R0` = project, `R1` = track as a byte, `R2` = index as a byte |
| `8d5acd9c` publishes **one** word, not the track's 58: it has no loop, and the packet carries the track and the index as two bytes | `0x8d5acda4`..`0x8d5ace16` has no loop; `B[SP+0x34] = R5` (track) and `B[SP+0x35] = R6` (index) at `0x8d5ace5e`, `0x8d5ace62` |
| It sends nothing while bit 0 of the per-track flag word at `project + 0x3e80 + track*8` is set **and** the word equals the live word. The setter writes the live word just before the call, so that compare is always equal | `0x8d5acdea`..`0x8d5ace16`: `R3 = 1 & flag`, `R7 = [I0]`, `R2 = [live + index*4]`, `CC = R7 == R2`, `IF !CC` send, else return |
| So the send happens only while that flag bit is clear. The bit is not identified yet | the dis above; nothing here writes that word |
| The audio side's case for id `0xa1` (table `0x840ab554`, entry 0) is `0x8d5b1982`: the track byte from `B[P5+2]`, the record base `0x84eab39c`, then `CALL 0x8d518d78` | `dump 0x840ab554` (first word `0x8d5b1982`), dis `0x8d5b1982` |
| `8d518d78(record, track, index, value)` stores at `record + track*0xe8 + index*4` and **bounds the index not at all** | dis `0x8d518d78`: `R3 = 0xe8`, `R1 *= R3`, `R0 += R1`, `R2 <<= 2`, `R0 += R2`, `[P1] = value` |
| `8d5ad5bc` is not an alternative crossing: it writes the pattern's stored copy (`0x3864 + index*4`) and calls `8d5ad564` | dis `0x8d5ad5bc` |
| The adapter's `parameters` is the track record stock renders the voice with, so `parameters[36]` is that record's word 36 | `synth_shift.hpp` header; `voice.cpp.in` `@PREFIX@_render(self, output, parameters)` |

**Conclusion.** The payload count and the receiver's bounds do **not** skip word 36.
The crossing can carry it. The only gate found that can drop the message silently is
the flag bit at `project + 0x3e80 + track*8`.

**What decides it next**, in order:

1. The 3-way probe now on the device (`candidate-20261210-0050`): a word of 0 in the
   record plays an octave down; any other word plays a fifth up; unchanged pitch means
   the render never reaches the scale. Its state file keeps the session extremes of the
   GUI's `sent` word and the live word, so it is read after the bend is released.
2. If the record holds 0 while the GUI's send count rises, the gate above dropped the
   message. The next crossing to try is that flag word: read it, clear bit 0 across the
   tick, publish, then put it back.
3. If the record holds our factor, the crossing works and the fault is on the read side.
   The next step then is to read the record directly with stock's own reader,
   `8d518d94(0x84eab39c, voice[kTrack])`, as `idle_cut.cpp` does, instead of
   `parameters[36]`.

## Morph's pitch pad, read from the public repositories (2026-12-10)

Checked `github.com/erhenius` at the owner's request.

| Fact | Evidence |
| --- | --- |
| `OP-XY-MORPH` holds a machine (`machine/morphcapture`, SDK 1.40) and GUI code. It has **no pitch-bend hook**: `grep -i bend` finds only a Morph phrase shape, display text for the bend range, and the pad-mode key | clone of `erhenius/OP-XY-MORPH`, branch `main` |
| It uses the pitch pad through the SDK: `ctrl::request_pitch_pad(bool)`, `ctrl::pitch_pressure(i32&)`, `ctrl::pitch_pad_waiting()` | `machine/morphcapture/control.cpp:610`, `:1588`, `:1647` |
| Those calls are not in our checkout. They arrive with the SDK the Morph builds use: `erhenius/open-xy`, commit `46fd94db1631ba9c146a854d2277399ea5885689`, "Integrate shared track controller capabilities used by Morph gui2d28 v12" | `docs/INSTALLATION.md` in `OP-XY-MORPH` |
| That SDK patches stock's physical pitch-pad dispatch at **`0x8d5b27f6`** (`CALL`, before `ffe37526`), symbol `sdk_aux_pitch_contact`, service `aux_pitch_contact`, enabled by a machine's `pitchPad` flag | `profiles/opxy-1.2.1.json:3200-3208`, `:220` |
| The hook `sdk_aux_pitch_contact(controller, track, pressure, source)` lets a claiming machine **swallow** the contact; otherwise it forwards to stock's `8d5974e0` | `sdk/platform/opxy-1.2.1/physical_input.inc:57-66` |
| Stock's own contact handler `8d5974e0` keeps the live bend at `project + 0x30e8 + track*0x1c`, a 28-byte block for each of 16 tracks, and calls `8d597450`; the same routine shape at `8d597540` and `8d5975a0` uses `+0x32a8` and `+0x3468` for the other two sources | dis `0x8d5974e0`, `0x8d597540`, `0x8d5975a0` |
| Neither repository touches the 64 pitch increments or stock's voice render: their audio side only reads `0x11902c00`, exactly as ours does | `grep -i increments sdk/` in the fork; `machine/morphcapture/engine.cpp` |

So Morph gives no pitch hook and no bend carrier. What it does give is the **claim hook for
the strip** and the place the GUI keeps the bend. Neither carries a value to the audio
board by itself.

**The lead worth following:** if the strip bends a machine track on the device, then stock
does send a bend to the audio side on some path. That path starts at `8d597450`
(`8d5962e8`, `8d5973f8`, then `8d593c18`, `8d595e98`, `8d595f8c`, `8d5962c8`). Finding its
message is worth more than another guess at the crossing, because that message is known to
reach a machine voice's pitch.

## The bend goes through stock's own pitch contact (2026-12-10)

The owner's idea: the strip bends every engine, so feed stock's own bend entry instead of
carrying a word to the audio board. Built as `candidate-20261210-0120`, SDK `9e7a9181`.

| Fact | Evidence |
| --- | --- |
| Stock's dispatch site loads `0x860c6adc` and calls `0x8d5974e0(controller, track, pressure, source)`; source 0 is the strip | dis `0x8d5b27e6`..`0x8d5b27f6` |
| The unit now calls that entry itself, with the track from `selected_track()` and the ramp's share of the range as pressure | `bend_latch.cpp` `apply()` |
| Pressure is in the strip's unit: the machine API's full deflection is 8191 (`morph_pad.hpp` clamps to it), so the 200-cent range maps to 8191 | `apply()`, `kFullPressure` |
| Nothing is sent before the first bend, so boot leaves stock alone; a change goes at most 50 a second, a held value is re-sent every 100 ms, and the return sends 0 | `apply()` |
| The audio-side scale is now a no-op: stock bends the voice before the machine renders it, so scaling again would bend twice | `bend_pitch.cpp` `sdk_bend_pitch_scale` |
| Host tests pass: the latch still takes 53/54 only while set, and the contact is `(0x860c6adc, selected track, -245, 0)` at 6 cents of 200, `-8191` at the full range, a single `0` on the way back | `tests/fixtures/bend_latch_service.cpp`, `bend_pitch_service.cpp` |

Open: whether stock's contact moves a **machine** engine's voices (the owner says the strip
bends every engine). The state file now records the session's extremes of the cents and of
the pressure sent, for a read after the bend is released.

## The first contact test: the ramp lost its fraction (2026-12-10)

`candidate-20261210-0120` reached the device and ran (its state file has the new fields):

    bend ticks 5796 latch 1 cents 0 track 4 sends 6a centslo -14 centshi 9 press 0 preslo -333 preshi 170

So the keys **did** call stock's pitch contact 106 times. The pitch did not move because the
value was tiny: the ramp reached only 14 and 9 cents, so stock got at most 170 of the strip's
8191. `ramp()` computed `elapsed * 600 / 1000000` and returned when that was 0, dropping the
remainder each tick; the controller update is shorter than one cent's 1666 us, so the ramp
stood almost still. It now carries the leftover microseconds between ticks (`us_carry`), which
makes the rate right at any tick rate. Fixed and built as `candidate-20261210-0140`.

## Simplified after the contact worked (2026-12-10)

The audio-side scaling is cut, because stock bends the voice before a machine renders it.
Deleted: `bend_pitch.cpp`, `bend_pitch.hpp`, its host fixture, its entry in `SDK_UNITS` and
`UNIT_SERVICES`, and the adapter's emission (`@BEND_SCALE@`, `@BEND_START@` in
`voice.cpp.in`; `bend=` in `tooling/adapters.py` and its two callers in `tooling/native.py`).
`profiles/extensions.json` has `bend_keys` as `{"build": true}`: it changes no machine code
now, so `extensions.adapter_capabilities()` is `('idle',)` and `tests/test_cpu_capabilities.py`
says so.

What is left is one unit, `bend_latch.cpp`: the double tap, the take of 53/54, the ramp with
its carried microseconds, and one call into stock's contact `0x8d5974e0` with the controller
argument `0x860c6adc`, the selected track, the pressure and source 0. A contact goes out on a
change, at most 50 a second, and a held value repeats every 100 ms; a release sends 0.

The diagnostic stays for the device test: `user/bend_state.txt` twice a second now holds
`bend latch <h> track <h> centslo <s> centshi <s> sends <h> preslo <s> preshi <s>`. It shows
whether the ramp travelled and what stock was told; the next test decides on `preshi`.

Checks: `tests/test_pipeline.py`, `tests/test_cpu_capabilities.py` and `tests/test_voices.py`
pass (65 tests, 3 skipped), and the host latch fixture passes with `-Wall -Werror`. Built as
`candidate-20261210-0200`, image `d25e3a31…`, 580 bytes smaller than `-0140`.

## Working, and on the screen (2026-12-10)

The device test passed: the log of `candidate-20261210-0200` read
`bend latch 1 track 4 centslo -c8 centshi c8 sends 1ba preslo -1fff preshi 1fff`, and the
owner heard the pitch bend. So the direct call into stock's entry `0x8d5974e0` with the
strip's controller `0x860c6adc` does move a machine engine, and the whole audio-side idea
(and the "this may be the MIDI path, not the strip" doubt) is closed.

The diagnostic is deleted: no file write every 500 ms, no `cents` extremes, no counter. What
is left in `bend_latch.cpp` is the double tap, the take of 53/54, the carried-microsecond
ramp, and the send rule (a change, a held value every 100 ms, 0 at once on release).

Each change of the latch shows stock's short popup `0x8d549168(text, 1, 0, 0x3f800000u)`:
`+/- pitch bend activated` and `+/- pitch bend deactivated` (renamed 10 Dec 2026 at the
owner's request). `0x3f800000` is 1.0 s as binary32;
stock keeps its own copy of the text, so a literal is safe (sample_studio_host.cpp copies only
because its text is built at run time).

Docs follow the open-xy house style: `docs/extensions.md` gains a row in the Settings
extensions table and a `## Bend keys` section (as `## Aux Brain` has), and
`extensions/bend_keys/README.md` is the extension's own page. The extension itself is a
settings extension: `extension.json` naming the `bend_keys` build capability, so the
builder's Extensions step turns it on and off, and `sdk.py settings apply` refuses it.

## The message moves to the middle of the screen (2026-12-10)

The owner saw both texts on the device, but found them easy to miss in the top row. Stock's
popup `0x8d549168` takes a **line number** as its second argument, not a flag. The publish part
stores that argument in the byte at `0x840579dc` (`0x8d54917a`) and the third one at
`0x840579dd` (`0x8d549232`). The renderer `0x8d5493e0` reads the first byte
(`0x8d549406`), and its two branches draw the same text with the same size and the same
horizontal centre `240 - width/2`: at **y 17** when the byte is not 0 (`R1 = 0x11` at
`0x8d549474`) and at **y 116** when it is 0 (`R1 = 0x74` at `0x8d5494d0`). The screen is 480 x
220, so 116 is the middle and 17 is the top row. The draw call is `0x8d6006d0`, whose first
three arguments are x, y and size: other callers pass y 75 (`0x8d54e1ec`) and y 10
(`0x8d55cf30`).

Stock uses both values itself, so 0 is a normal message and not a hidden one:
`0x8d535b68` passes 1 with a 5-second duration, while `0x8d5685fc` and `0x8d571a04` pass 0
with 5 and 2 seconds.

The unit now passes `kPopupMiddle = 0`: `0x8d549168(text, 0, 0, 0x3f800000u)`. The host
fixture records the line and asserts 0 for both texts. Not seen on the device yet.

The two README/doc sentences say "in the middle of the screen" now, and `docs/extensions.md`
says why.

Delivered as `candidate-20261210-2356`, image `13e30af0…`, 9 files, from `scratch/probe-five.json`
repinned to SDK `05dc3ea0`. Checks: the host latch fixture passes with `-Wall -Werror` and
asserts the middle line for both texts; `tests.test_documentation` and `tests.test_extensions`
pass (20 tests). Not pushed: the device was no longer in file-transfer mode.

The wordings changed on the owner's request: `+/- pitch bend activated` and
`+/- pitch bend deactivated`, so the two read as one pair. Delivered as
`candidate-20261210-2359`, image `f7dc4879…`, 9 files, from SDK `4e058f22`. Both strings are
in the image; the fixture passes. Not pushed yet: the device was not in file-transfer mode.

## Review: the unit, the take and the test (2026-12-10)

A fresh pass over `bend_latch.cpp`, its two calls in `extension_stock.cpp` and the host
fixture. What changed:

- **`sent` is gone.** `last_pressure` and `last_send` both start at 0, and that already stops
  the first send and both rules, so a third word said nothing new. `apply` now reads: the same
  value goes out again only while it is held, every 100 ms; a changed value waits 20 ms.
- **`cents()` is gone.** It was in the header for the fixture alone. The fixture now asserts
  what stock is told, which is what matters: 12 cents is -491, the stop is -8191.
- **A track left mid-bend is cleared.** This was a real defect. `apply` compared only the
  pressure, so a track change while bent sent nothing to the old track, and the release sent 0
  to the new one: the old track kept its bend until another bend reached it. Now a change of
  `selected_track()` sends 0 to the track it left, then the current bend to the new one.
- **The fixture is a real test.** `tests/test_bend_latch.py` builds it as every other host
  fixture is built: the real `stock.hpp` with `at` mapped to `host_stock_address`, the unit
  copied beside it, and `sdk.py check` runs it. The hand-made `/tmp/hostbend/stock.hpp` mirror
  is gone, so fixture and header can no longer drift apart unseen.

Checks: `tests.test_bend_latch`, `test_extensions`, `test_documentation` and
`test_cpu_capabilities` pass (56 tests, 3 skipped).

What is still fragile, most likely first:

1. **The take ignores the screen and the input gate.** `sdk_extensions_key` takes 53/54 before
   `control_router.route`, so with the latch set those keys reach nothing else: a library
   dialog or a menu that expects `+`/`-` gets nothing. Stock's own take in
   `player_buttons.cpp` requires input enabled (`0x08023c48`) and its own screen. The input
   gate is one condition; the screen needs a rule about which screens count.
2. **A player with `shiftButtons` moves the key site.** The profile switches `0x8c0b6184` from
   `sdk_extensions_key_queue` to `sdk_buttons_key_queue`, so the take never runs: the latch
   still shows its message while `+`/`-` keep stock's job. Build without such a player, or
   teach the buttons router the same call.
3. **The tick needs the extensions service.** `sdk_bend_latch_tick` is called from
   `sdk_extensions_controller_update`, which exists only in a build with that service. A
   `bend_keys` build without extensions has no latch, and no key site either.
4. **The double tap is counted on the GUI loop.** Two edges more than 300 ms apart are not a
   pair, so a stall between the taps loses the gesture. A queued Shift event would not.
5. **The travel is the track's own bend range**, not 200 cents: full-scale pressure is the
   strip's full deflection, and stock scales it by `engine.bendrange`. So a track set to seven
   semitones bends seven. The docs, the extension's description and its README say so now;
   before 10 Dec 2026 they said "200 cents", which is true only for the default preset.

Delivered as `candidate-20261210-0014`, image `3dfb3eb5…`, 9 files, from SDK `518273d5`.
Not pushed: this is a review build, and the owner has not asked for a device test of it.

## Probe leftovers checked (2026-12-10)

Nothing probe-shaped is left in the firmware path: no `bend_probe`, `bend_pitch` or
`bend_state` in the SDK unit, the profile, `tooling/native.py`, the docs or a delivery's nine
files. The one leftover in code was `tools/pull_log.py`: its whole dump check, `--probe` and
`--state` modes served the deleted probe, and every run ended "FAIL no bend_probe lines". It
now pulls the newest log, or prints a copy with `--file`, and checks nothing.

What stays on disk, and is not in the firmware: the build and source caches under
`scratch/` and `sources/` (probe-era trees, 269 MB and 613 MB), old copies in `~/opxy-logs`,
and, on the device, `user/bend_probe.txt` and `user/bend_state.txt` from earlier builds. A
push replaces only the nine files it carries, and `sdk.py device` has no remove, so those two
device files stay until they are deleted over MTP by hand.

## Upstream preparation (2026-12-10)

- Merged `origin/staging` 1059d7ae into the branch (48 commits). Four conflicts, all resolved
  as a union: the profile's service list (kept `l2_data` and `bend_keys`), `test_pipeline.py`'s
  two service lists (kept `late_blocks` and `bend_keys`), `test_cpu_capabilities.py`'s comment
  (took upstream's, which now covers `l2_data`), and `builder/core.mjs`'s `PROFILE_SHA256`,
  which is the SHA-256 of `profiles/opxy-1.2.1.json` and was recomputed after the resolution
  (`49e11a51…`).
- Squashed the 60 commits into one, `cae06997`, on top of 1059d7ae: 13 files, 529 insertions.
  The pre-squash branch stays local as `backup/pitch-bend-pre-squash`.
- `contrib check pitch-bend`: PASS. `check_private_files.py --tree HEAD`: PASS, 942 blobs.
- `sdk.py check --jobs 4`, natively, with node from `local/tools/env.sh` (this Mac has no Docker
  daemon): 1478 tests in 143 modules, 144 skipped. Six modules fail, and each fails with the
  same tests on untouched `staging` 1059d7ae: `test_check_cache`, `test_device_identity`,
  `test_machine_records`, `test_players`, `test_sample_services`, `test_voice_heap`. So no
  failing module covers this change.
- The issue and pull request drafts are in `questions/bend-keys-upstream.md`. Nothing is
  pushed, and no issue is opened.

The merged commit `cae06997` is built as `candidate-20261210-0038`, image `3636805f…`, 9 files.
That is the image to test on the device before the pull request. Not pushed.

## Device test of the merged branch (2026-12-10)

`candidate-20261210-0038`, image `3636805f…`, from the squashed commit `cae06997`, went to the
device with `sdk.py device push` (9 files; only `os.ldr` differed from `-0014`). The owner
tested it and reported every check passing: the two middle messages, a held `-` and `+` that
bends and returns, stock's octave and transpose with the mode off, and no stuck bend after a
track change. The pull request draft carries this.

Still on the device: `user/bend_probe.txt` and `user/bend_state.txt`. A push replaces only its
nine files and `sdk.py device` has no remove, so they need a file-transfer mount and a plain
`rm`. Tried on 10 Dec 2026 at 11:30: the device was not mounted, so nothing was read or deleted.

Deleted on 10 Dec 2026 over MTP, with a one-off script on `tooling.device` (`Listings.delete`;
`sdk.py device` has no remove). Read first, then removed:

- `user/bend_probe.txt`, 16,566 bytes, sha256 `64aed5d0…`: the last probe build's dump,
  `bend_probe awake`, `base 86bd427c 1000`, `pointer 8563dc68`, about 100 lines of
  `word:value` around the stock bend state (first block `20:40000000` … `332:4ccccccd`, a
  second block from `4:00000100` with the strings `Launchpad Mini`, `PO-1` and `WIDI Master`
  visible as words), and `bend_probe done db`.
- `user/bend_state.txt`, 79 bytes, sha256 `5b3b21df…`: one diagnostic line,
  `bend latch 1 track 4 centslo -c8 centshi c8 sends 1ba preslo -1fff preshi 1fff`, the state
  from the test where the owner heard the bend.

`user/` now holds `patterns/`, `tunings/`, `init_complete` and `op1.json` only.

## The double-tap window is 200 ms (2026-12-10)

At the owner's request `kDoubleTapUs` went from 300000 to 200000, so the two tap releases must
be 200 ms apart at most, not 300. `kTapMaxUs` stays 250000: a Shift press under 250 ms is still
a tap, and a longer one a hold that clears a waiting tap. Because the time runs from the first
release to the second, a 50 ms tap leaves 150 ms between presses.

Changed with the constant: the comment above it, the `Bend keys` section of `docs/extensions.md`,
and `tests/fixtures/bend_latch_service.cpp`, which now checks both edges — releases 200 ms apart
latch, 250 ms apart do not. `tests.test_bend_latch` and `tests.test_extensions` pass (22 tests).
The pull request draft says 200 ms too. The image tested earlier (`3636805f…`) still holds 300 ms,
so a device test of the new window needs a new build.

Built the 200 ms window as `candidate-20261210-1148`, image `c26d1b5e…` (sha256 of `install/os.ldr`),
from commit `7f26dd03`. `sdk.py device push` with the device in file transfer: PASS, 9 files, only
`os.ldr` copied and read back. The device is ready for the owner's feel test of the shorter window.

## The window is 250 ms (2026-12-10)

The owner tried 200 ms and asked for the difference: `kDoubleTapUs` is 250000, halfway between
the original 300 ms and the 200 ms. `kTapMaxUs` stays 250000, so a press of 250 ms or less is a
tap. The same three places follow: the constant's comment, `docs/extensions.md`, and the host
fixture, which now checks that releases 250 ms apart latch and 300 ms apart do not.
`tests.test_bend_latch` and `tests.test_extensions` pass (22 tests).

Built as `candidate-20261210-1154`, image `4712dc46…`, from commit `b4ba34a9`, and pushed to the
device (PASS, 9 files, only `os.ldr` copied). The device needs a restart to load it.

## Back to 200 ms, and other controls keep their keys (2026-12-10)

The owner went back to the 200 ms window, and reported that holding another button with +/- has
its own stock job: the 1-4 BAR button and Metronome. Bend mode took those presses.

`kDoubleTapUs` is 200000 again, and the host fixture checks the window's two edges at 200 and
250 ms. The fix for the other controls is in `take()`: a press is taken only when `free_to_bend`
says no other control is held. It asks stock's held-key query `0x8d5b7d7c` (the one
`extension_stock.cpp`'s `unmodified` uses) for every code 0..55, skipping the keyboard keys
26..49 and minus/plus themselves, so a note held with the bend still bends and a held control
keeps its stock chord. The 1-4 BAR button's own key number was not found in the docs, so the
check takes every control rather than naming two; if it still steals the keys, that button is
not in the 0..55 query and needs a probe.

`tests.test_bend_latch`, `test_extensions`, `test_pipeline`, `test_cpu_capabilities` and
`test_documentation` pass (82 tests, 3 skipped). The branch is one commit, `2a24f7f7`, and its
message now says the window and the control rule. Built as `candidate-20261210-1203`, image
`60451a30…`. Not pushed yet: the device was not in file transfer.

Pushed `candidate-20261210-1203` at 12:10 (PASS, 9 files, only `os.ldr` copied and read back).
The device needs a restart to load it; the owner tests the 200 ms window and the two held controls.

## Fresh review: Shift is stock's too (2026-12-10)

A read of the guard with fresh eyes found one gap: `free_to_bend` asked stock's held-key query
but not `shift_held()`, so a press of `-`/`+` with Shift down was still taken. Stock sends a
Shift press to its own shifted key handler (`8c0b5b80`, ABI page "the extensions' key site"),
which this unit does not trace, so taking it overrides a stock use — the thing the guard
exists to prevent. `extension_stock.cpp`'s `unmodified` already asks both, so the guard now
starts with `if (shift_held()) return false;`.

The host fixture gained three checks: Shift held keeps `-` and `+` (presses and releases) and
does not clear the latch, a held control outranks a held note, and with `-` taken and held `+`
is still the bend's, so the two keys cancel. The last one matters because a taken key never
enters stock's held list, so it cannot block its pair.

`tests.test_bend_latch` with the four module checks pass (82 tests, 3 skipped). `contrib check`
passes and `check_private_files --tree HEAD` passes (942 blobs) on the amended commit
`406f40fb`. Built `candidate-20261210-1254`, image `07c6df69…` (9 files). Push refused: the
device was not in file transfer, so the owner has not tested this build.

`docs/extensions.md`, the extension's README and the PR draft now say "no other control and no
Shift". The draft also lost a stale claim: it named `0x8d518820` as the key site's hook record;
the site is `0x8c0b6184` with stock bytes `ffe3eafd00da0208783c0000`.

Pushed `candidate-20261210-1254` to the device at 12:57 (PASS, 9 files, only `os.ldr` copied
and read back; transfer record `20261210-125714-801508`). The device needs a restart to load
it, then the owner tests Shift with `-`/`+`, the 1-4 BAR button and Metronome with them, and a
bend with a note held.

## Metronome screen: a probe for its number (2026-12-10)

The owner reports one more stock use: on the metronome screen, `-`/`+` have their own job in
general, not only with the Metronome key held. The docs name only screens 0/1 (instrument, aux),
5 (project), 7 (mix), 13 (bar), 40/41 (arrange, song) and 4/8/9 (sample browser, player page,
stock browser); the metronome page's number is not written down. The screen word `8400b9d0` has
no literal in the image (stock reads it through a base register), and the page's gui ids
(`metronome_level`, `metro`, `tempo_val`, `tempo.svg` at `8406ec9c..8406ed3c`) are reached
through pointer tables, so a static read did not give the number in a reasonable time.

Probe branch `probe-screen` (commit `e923dae2`) shows `s=NNN`, the current screen number, in
the bend popup instead of the latch message, for 3 s. Built as `probe-20261210-1306`, image
`26dedf66…`, pushed at 13:06. The owner restarts, double taps Shift on the metronome screen and
on a track page, and reports both numbers. The probe commit is not for upstream.
