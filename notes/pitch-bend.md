# Live pitch bend extension: design and open questions

Status: SDK groundwork started. Worktree `open-xy-personal/worktrees/pitch-bend`
(branch `pitch-bend`, from `origin/staging` 8f34babd). No SDK source changed yet.

## The feature

While a note plays, Shift + `+` or Shift + `-` bends the track by a set range.
Double-tap Shift latches that mode on, so `+` and `-` bend without holding Shift;
a second double-tap returns them to moving the keyboard octave.

Decided with the owner:

- **The bend moves the whole track**, so held and sequenced notes follow, as
  stock's own bender does.
- **The stock rocker is silenced while the extension owns the bend.**

## What the SDK has today (8f34babd)

| Need | State |
| --- | --- |
| Write a bend | No action. `Actions` = `insert_notes`, `notify`, `replace_notes`, `checkpoint` (`sdk/include/opxy/extension.hpp`). No "bend" in `sdk/platform/` or `docs/abi-1.2.1.md` |
| Shift + key gesture | Impossible. `Control.unmodified` is false with Shift held (`sdk/platform/opxy-1.2.1/extension_stock.cpp:43-46`); `docs/extensions.md` keeps Shift on stock dispatch |
| Double-tap Shift | Impossible. Shift presses are not delivered; `sdk/include/opxy/double_tap.hpp` has nothing to time |
| Keep a user range | Extensions have no saved state (`docs/extensions.md`, four kinds of interface) |
| Suppress the rocker | "Observers cannot transform notes or suppress stock input" |

Claims do take chords: `metronome_checkpoint` is key 1 with `chords [50, 53, 54]`
(`profiles/extensions.json`), and `tooling/extensions.py:61-65` accepts chord keys
below 56 except 26..49. So `54` (`+`) and `53` (`-`) are legal chord keys.

## Stock anchors already documented in this repository

- A track's live parameters: 58 words at `g_project + 0x4080`, `g_project` at
  `86bd027c` (`docs/abi-1.2.1.md:939-946`). Words 0..7 are the engine's controls,
  8..15 the amp envelope (`8d4d7680`, `docs/abi-1.2.1.md:746`); the rest are
  stock's own track parameters.
- One live word is written by `8d5acea8(project, track, index, value)`, which also
  publishes it to the audio side. The SDK's own binding is `stock::set_parameter`
  at `0x8d5acf28` (`sdk/platform/opxy-1.2.1/stock.hpp:97`).
- Stock's bend is modulation, not a single word: `tooling/default_preset.json` has
  `"bendrange": 8191` and `"modulation": {"pitchbend": {"amount": 16384,
  "target": 0}}` beside the engine's other saved fields.
- Shift's state is stock's `0x8d51f184` (`stock::shift_held`, `stock.hpp:101`).
- Held notes: per-track 128-pitch map `86bda258`, read `8d5b7d10`, set `8d5b7d54`,
  clear `8d5b7d2c` (`sdk/platform/opxy-1.2.1/note_activity.cpp`, `docs/abi-1.2.1.md:736-741`).
- Stock already retunes held notes every tick for the Brain: `8d58c474` calls
  `8d58c250(track, pitch, flags)` and sends the result through the audio board as
  message `0xc3` (`docs/abi-1.2.1.md:1129-1137`). A bend that retunes through the
  same message would follow sequenced notes too.

## The unknown that decides the design

Where the lever's position enters stock, and therefore both:

1. how to write a bend of our own, and
2. how to silence the rocker while ours is active.

Two candidate routes, in order of preference:

- **A. Own the modulation source word.** If the rocker writes a live value the
  modulation engine reads, the action writes that value each tick and sets
  `modulation.pitchbend.amount` to 0 while owned, which silences the rocker
  through stock's own path. Needs: the word indices of `bendrange` and
  `modulation.pitchbend`, and the lever's state.
- **B. Retune held notes.** Send a bend as a pitch offset through the audio
  board's `0xc3` path, re-asserted each tick so sequenced notes follow. The rocker
  still needs silencing, so this route also needs the lever's path.

Route A is smaller and cannot fight stock. Route B needs the same silencing work,
so the lever search comes first either way.

## Work breakdown for the SDK pull request (against staging)

1. **Find the lever and the bend words** in `private/stock-1.2.1/os.ldr` with the
   pinned tools (`bfin-elf-objdump`), from the anchors above: the parameter words
   for `bendrange` and `modulation.pitchbend`, and the code that applies a live
   bend. Record the address, the units and how it was verified. Never guess.
2. **Registry and runtime**: one claim for the Shift modifier with chords, a
   `pitch_bend` action with its `requires`, a bit in
   `sdk/platform/extension_runtime.hpp` in registry order, and the function
   appended to `Actions`.
3. **Version adapter**: the stock work in `sdk/platform/opxy-1.2.1/extension_stock.cpp`.
   It needs a decision from the maintainers on how far the claim mechanism may
   defer Shift, since Shift changes many stock screens.
4. **The latch**: `DoubleTap` in the extension, once Shift presses are delivered.
5. **The user range**: first version takes one fixed semitone value from
   `extension.json`; a user-chosen value waits for an SDK saved-state interface.
6. **Checks**: `python sdk.py check`; for native changes
   `sdk.py check --native-package` on the release host; then the exact image on
   the device, which is the owner's instruction.

## The extension repository, once the SDK lands

- `extension.json`: `id`, `name`, a one-line `description` (140 chars), one
  `note` for the main limit, `claims: ["shift_pitch_bend"]`,
  `actions: ["pitch_bend"]`.
- `extension.cpp`: export `hooks` with `context`, `queued_control`,
  `selected_note_off` (to reset the bend when the last note ends, if the design
  says so) and a `DoubleTap` for the latch.
- `tests/`: host tests for the gesture state machine: bend range clamp, latch
  enter and exit, reset on track change and on pattern change, and `+`/`-`
  returning to the octave keys when the latch is off.

## Checks done so far

- `feature new pitch-bend` created the worktree at 8f34babd.
- Read the SDK interface, the registry, the runtime's chord rules, and the ABI
  sections listed above. No source file changed, so nothing to check yet.
