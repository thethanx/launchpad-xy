# Patterns with an assignable MIDI CC

14 Dec 2026. This note starts a second method for the grid. The first method, a
USB host driver that reads the Launchpad itself, is pinned: it works, and it is
not the way forward until this one is answered. See
[`launchpad-probe-run.md`](launchpad-probe-run.md).

**Scope, 14 Dec 2026: patterns and CC only.** One job: a MIDI CC selects a
pattern on a track, so any controller that can send a CC can call any existing
pattern. If the CC names a pattern that does not exist, the XY ignores it.

Out of scope for now: the LED grid, pad colours and pages. Those wait for the
MIDI feedback discussion, and the grid sections below stay as background, not
as the plan.

## The assignment

| Part | Choice | Why |
| --- | --- | --- |
| CC number | **108 + track number**: CC 108 is track 1, CC 123 is track 16 | Stock's handler covers 1 to 107 only, so a track CC is never also a stock CC |
| Value | **1 to 16** is pattern 1 to 16 | Reads the same as the XY's pattern numbers; 0 does nothing |
| Channel | any | Stock's handler reads the channel but none of these CCs use it, so a controller can use channels for its own pages |
| A pattern that does not exist | **ignored**: value above the track's count means no paste at all | The paste would clamp to the last pattern (measured below), which would play the wrong thing |
| The pattern already playing | ignored: no paste, no refresh | Avoids a needless re-trigger |

Two consequences, both wanted:

1. **Stock ignores these CCs already.** Its handler covers 1, 7, 9, 10, 12 to 47,
   64 and 80 to 107. Nothing dispatches 108 to 127, so the new path never has to
   block stock: the CC does our work and stock does nothing with it.
2. **The XY needs no setup.** No mapping file, no mode. CC 110 value 5 plays
   pattern 5 on track 3.

## How it would run, in the firmware

- **The hook.** One hook at stock's control-change handler, `8d58e708`. It reads
  the CC number at `[record + 1]` and the value at `[record + 2]`, and when the
  number is 108 to 123 it records the request and returns to stock's own code.
  Stock's first instruction is `P1 = R0`, so the hook does that load itself and
  jumps back, which is the shape `aux_brain` uses.
- **The queue.** The hook runs on the MIDI task. The paste is stock's project
  edit, so it may not be safe there. The hook only writes one small record into a
  fixed ring, and the paste runs on the controller path, where the checkpoint
  already calls the same paste.
- **The paste.** On the controller path: read the live 33-byte scene record, check
  the value against the track's count, set that one byte, paste with `8d585b90`,
  then `8d587668(track)` and `8d597730(controller, track)`. Measured on the device
  13 Dec 2026: the record changes, stock's current-pattern pointer follows, and
  the screen does not move.
- **What it writes.** The current scene's record, so the change is saved with the
  project, exactly as changing a scene's patterns on the XY does.

## What upstream needs

A build capability, in the shape of `aux_brain`, in the `open-xy` repository:
C++ in `sdk/platform/opxy-1.2.1/`, the hook stub in assembly, its site in
`profiles/opxy-1.2.1.json`, an entry with `"build": true` in
`profiles/extensions.json`, docs in `extensions.md` and `abi-1.2.1.md`, host
tests for the range check and the ignore rule, and a recipe promotion. A pull
request branches from `origin/staging` and targets `staging`.

The questions in this note are for background. The plan is the four bullets
above.

## Built, 14 Dec 2026

Branch `pattern-cc-cap`, worktree `worktrees/pattern-cc-cap`, from `staging`
(`b7ae4127`). The probe branch `pattern-cc` keeps the measurements and no probe
code in its tree.

| Part | File |
| --- | --- |
| The queue and the paste | `sdk/platform/opxy-1.2.1/pattern_cc.cpp` |
| The stub entry points | `sdk/platform/opxy-1.2.1/pattern_cc.hpp` |
| The two stubs | `sdk/platform/opxy-1.2.1/pattern_cc_hooks.s` |
| The hook sites | `profiles/opxy-1.2.1.json`, services and two `hook` entries at `0x8d58e712` and `0x8d5986c0` |
| The build units | `tooling/native.py`, `'pattern_cc'` and `'pattern_cc_hooks'` |
| The capability | `profiles/extensions.json`, `"pattern_cc": {"build": true}` |
| The opt-in | `open-xy-core-machines/extensions/pattern_cc/` |
| The reviewed digest | `builder/core.mjs`, `PROFILE_SHA256`, because the profile changed |

Build `candidate-20261214-0018`, image `3f616715`, SDK `8a81ebc8`, core-machines
`7635fd4b`. It compiles and links; **it has not run on a device.**

Build `candidate-20261214-0030`, image `0a97d954`, SDK `5e417bc3`, core-machines
`0ef1f20d`: CC 108 to 123 and the stub's R0/R1 fix. The device root `/os.ldr`
held it: pulled back, it hashed `0a97d954`, the same as the build.

**Works on the device, 14 Dec 2026.** The owner wrote `candidate-20261214-0030`
to the boot partition and reports the feature works as intended: a CC moves the
pattern on its track, track 5 no longer crashes, and no launch changes another
setting.

**Done, 14 Dec 2026, the three things a pull request needed:**

- **The host test.** `tests/test_pattern_cc.py` (six tests) and
  `tests/fixtures/pattern_cc.cpp`. The header now holds the range, the `Request`
  it makes and the two rules, so the fixture reaches them: CC 107 and 124 take
  nothing, value 0 and 17 take nothing, each of the 16 numbers names its track,
  each of the 16 values names its pattern, and a pattern at or above the count
  is refused. It also checks the registry entry, the service, both sites against
  the stock bytes and both stubs' first and last lines, and that no extension
  leaves the sites stock and the units unlinked.
- **The docs.** A table row and a section in `docs/extensions.md`, and a table
  row and a section in `docs/abi-1.2.1.md` that give the two sites, the stub's
  register contract and the paste.
- **`contrib check pattern-cc-cap` passes**, after `feature integrate` brought
  in `origin/staging` (`64342ad3`). Eight commits, eleven files.

Build `candidate-20261214-0047`, image `0d492119`, SDK `9abad63c`. The image is
the same as `candidate-20261214-0046`, built before the merge, so the merge
changed no firmware. It is not on a device.

**Size, 14 Dec 2026.** 11 files, 464 lines added, 1 line deleted. Five are new
files: the SDK's `pattern_cc.hpp`, `pattern_cc.cpp` and `pattern_cc_hooks.s`, and
the test and its fixture. No stock code line changes. The other six get added
lines only: the profile's service and its two 8-byte hook records, one row in
`profiles/extensions.json`, three lines in `tooling/native.py`, and the
`PROFILE_SHA256` line in `builder/core.mjs`. The capability is off in a build that
does not select it, and the sites keep stock's bytes then.

### Merge points, 14 Dec 2026

`PROFILE_SHA256` in `builder/core.mjs` is the one line that always clashes: any
merge that changes the profile changes it. `feature integrate` hit it against
`a808dacd`, and only that line clashed. To fix it, write the digest of the merged
profile:

```
shasum -a 256 profiles/opxy-1.2.1.json
```

and put that value in the `PROFILE_SHA256` line.

Three other places take added lines, so a branch that adds the same kind of line
close by can clash; keep both lines:

- `tooling/native.py`: the two unit names in `SDK_UNITS` and the
  `UNIT_SERVICES` line after `aux_brain`.
- `profiles/extensions.json`: the `pattern_cc` row after `aux_brain`.
- `profiles/opxy-1.2.1.json`: the `services` entry and the two hook records,
  written after `aux_brain`'s.

`docs/extensions.md`, `docs/abi-1.2.1.md` and the core-machines `README.md` take
whole new sections or one new table row. A clash there is one hunk; keep both.

**The core-machines branch was wrong and is fixed.** The three commits sat on
`main`, which is 46 commits ahead of `origin/staging`, so a pull request would
have carried all of them. The branch `extensions/pattern-cc` now starts at
`origin/staging` and holds the same four commits: the extension's two files and
one `README.md` table row. Nothing else in that repository changed, so no other
branch can clash except at that table row. The extension passes
`sdk.py test --extension extensions/pattern_cc` with the capability branch's SDK.

Recipe pinned to core-machines `9b6a559`; build `candidate-20261214-1541`, image
`363f722a`, the same image as `candidate-20261214-1533`. `contrib check` passes.

**Cleaned, 14 Dec 2026.** The branch holds no Launchpad, probe or grid text: a
search of the firmware diff, the tests, the extension and the docs finds none.
Nothing from the Launchpad method and nothing from probes 9 and 10 is in it,
because the work started from `origin/staging` after the probes were removed.
Tidied: the two `#pattern-cc` anchors now follow the section heading, the
capability's table row sits last in the order the sections run, and the header
and stub comments say what stock does without a date or a probe. Build
`candidate-20261214-0058`, image `0d492119`, the same image, so no behavior
changed. Six tests pass and `contrib check` passes.

**Defect, 14 Dec 2026: every launch on track 5 crashed the XY.** Track 5 is CC
64, and CC 64 is also stock's sustain. Stock's CC 1 and CC 64 handlers take the
message record in R0 (`8d58e5a0` does `P0 = R0`, then `R3 = B[P0 + 2]`). The
stub passed the CC number in R0 for the C call and restored nothing, so stock
read the value from address 0x42. Other CCs of ours return at `8d58e7b4`
without touching R0, which is why only track 5 failed. The stub now ends with
`R0 = P1` and `R1 = B[P1 + 1]`, the record and the CC number, as stock expects.

One side effect was found: a launch on track 5 also set stock's sustain, because
old CC 64 means both. **Moved, 14 Dec 2026: the track CCs are now 108 to 123, a
range stock does not use at all, so no launch can change another setting.** The
R0/R1 fix stays: it makes the stub correct for any CC, not only track 5's.

## This is an upstream change, not an extension

An extension cannot do this job, for three reasons:

1. **It cannot see a CC.** There is no CC event, and a `context` callback fires
   before stock, not per message.
2. **It cannot read all tracks.** `Context` carries the selected track only.
3. **It cannot stop stock.** `docs/extensions.md` says observers "cannot
   transform notes or suppress stock input", so an extension that sees a CC
   still leaves stock acting on it.

The hook must sit inside stock's own CC handler, which is firmware code. That
makes it a **build capability** in the shape of `aux_brain`: C++ in
`sdk/platform/opxy-1.2.1/`, an entry in `profiles/extensions.json`, a recipe
promotion, and a pull request to `open-xy` that targets `staging`. The
Launchpad needs nothing: its Components app assigns any pad to any CC number
and value.

## The CC handler, found in stock 1.2.1

| Part | Address | What it does |
| --- | --- | --- |
| Received MIDI dispatch | `8d58ec3a` | Takes a pointer to a message record: byte 0 is the status, byte 1 the CC number, byte 2 the value. On `0xb0` it calls the CC handler |
| **Control-change handler** | **`8d58e708`** | Channel is `status & 0xf`; CC number at `[P1+1]`, value at `[P1+2]` |
| CC 1, CC 64 | `8d58e838`, `8d58e828` | Mod wheel, sustain |
| CC 7, 9, 10 | `8d58e7e0`, `8d58e7be`, `8d58e790` | Volume, mute (`8d5934fc`), pan as parameter 40 (`8d5acf28`) |
| CC 12 to 47 | `8d58e814` | The parameter path, `8d58e5ce(channel, value, cc)` |
| CC 80 to 107 | table at `0x840A332C`, 28 entries | Handlers `0x8d58e848` to `0x8d58eb66` |
| **CC 85, scene** | `8d58e930` | Clamps the value to 99, calls `8d5857ac(value, 0)`, then `8d597ad0(controller, value, 0)`, then two refreshes |
| **CC 102, active track** | `8d58ea8a` | Clamps the value, calls `8d585290(value, 1)` |
| **CC 104, 105** | `8d597f7c`, `8d597d00` | Play, stop |
| CC 103 | the common exit `8d58e7b4` | No handler, as the sheet shows |

**So a CC can already select a scene.** The clamp at 99 matches the 100 scene
records, so the sheet's CC 85 row is right and the note's old claim that nothing
switches a pattern is wrong for MIDI. What stock cannot do is select one pattern
on one track from a CC. That is the gap, and it is small: the paste, the refresh
and the record are all found (below).

Two hook sites are open: the handler's entry at `8d58e708`, which sees every CC
and must forward the ones it does not want, and the branch at `8d58e736`
(`R6 = 9`), where stock has read the CC number but not yet dispatched it.

The sheet's other rows need checking one by one: entries exist for CC 89, 90,
91-101 and 106, and the sheet leaves most of them blank. Each entry may be a stub
that returns at once.

## Why this method has a chance

The XY already reads CCs from a controller. Probe 0 sent notes from the
Launchpad through the XY's USB port and stock played them on track 1, so the
MIDI in path is live for a USB device. A CC from the same port would travel the
same path, if stock listens for CCs there.

The XY's own CC map is [the attached sheet][sheet]. It is the firmware's MIDI
contract, not the SDK's.

[sheet]: https://docs.google.com/spreadsheets/d/1zRCaETkKXG4sMAbXxMcYvS4RCCAOrMtmAxHE4lVH8CU/edit

## What the sheet says

Columns are the 16 track slots: **Synth** and **Sample/Multi-sample/Drum** are
tracks 1 to 8 under two engine families, then **9 Brain, 10 Punch-in, 11 MIDI
out, 12 CV out, 13 audio in, 14 tape, 15 FX 1, 16 FX 2**.

| CC | Effect | Where it applies |
| --- | --- | --- |
| 7 | Track Volume | most track types |
| 9 | Track Mute | most track types |
| 10 | Track Pan | most track types |
| 12-15 | Param 1 to 4 | per engine |
| 20-31 | Amp and filter attack, decay, sustain, release; poly/mono/legato; portamento; PB amount; engine volume | Synth |
| 32-35 | Filter cutoff, resonance, env amount, key tracking | Synth, and filters on tape and FX |
| 36-39 | Send to ext, tape, FX I, FX II | Synth, MIDI out |
| 40-41 | LFO destination, LFO parameter or envelope | most track types |
| 46 | Track Parameters | most track types |
| 80 | Tempo | all |
| 81 | Groove amount | all |
| 85 | **Scene** | all |
| 86 | Show preset picker | Synth |
| 90 | EQ | Synth |
| 102 | **Active track**: values 0-15 on channel 1 | global |
| 104, 105 | **Play, Stop** | global |
| 107 | View tempo | Synth |

Rows 0-6, 16-19, 42-45, 47-79, 82-84, 87-89, 91-101, 103 and 106 are empty.

## Where the sheet and the SDK agree

1. **Sixteen track slots.** The sheet has 16 columns. The SDK has `kTracks = 16`
   and probe 5 found 16 pattern bytes in the scene record.
2. **The aux tracks start at 9.** The sheet's 9 is Brain, and the ABI calls the
   Brain "track 9, 8 from 0" (`abi-1.2.1.md:1128`).
3. **MIDI is 11 and CV is 12.** The sheet says so, and the ABI says "tracks
   other than 10 (MIDI) and 11 (CV)" from 0 (`abi-1.2.1.md:1151`). So **the
   sheet counts from 1 and the SDK counts from 0**: subtract 1 before any of
   these numbers touches a record.
4. **Mute belongs to the scene.** The sheet's CC 9 is "Track Mute"; the SDK's
   `muted` is "muted in the current scene" (`api.md:917`); probe 5 found the
   flag byte `02` per track per scene. Same idea.

## Where the sheet and the SDK differ, and what each gap costs

1. **The SDK has no CC map and no CC event.** Nothing in `docs/` lists a CC
   number, and the events are `context`, `recordable_note_on`,
   `selected_note_off`, `recording_tick`, `input_activity`, `queued_control`,
   `motion` and `usb_host_ready`. **No extension can see a CC at all.** This is
   the whole gap: the sheet describes what stock does, and an extension cannot
   subscribe to any of it.
2. **CC 85 "Scene" contradicts the design note.** That note says "no message on
   1.2.1 switches a pattern, a scene or a mute", from tracing the stock key
   queue. The sheet says CC 85 selects a scene. Both can be true if the queue is
   one path and MIDI is another, and then **a scene launch from a controller
   works today, with no firmware change at all.** This is the first thing to
   test, because it decides whether the method is nearly free or needs new work.
3. **CC 102 moves the active track, and with it the screen.** `Context` reports
   the selected track (`extension.hpp:9-24`), so CC 102 also changes what every
   extension sees. The grid requires the screen to stay still, so the grid
   method cannot use CC 102. Note that stock has no CC for "make track 5's
   pattern 3 play" without moving the selection.
4. **There is no CC for a single pattern.** Patterns appear only through CC 85,
   a scene, which is one pattern on every track at once. So "assignable pattern
   CCs" is a new mapping, not an existing feature with a new name.
5. **The same CC means different things per engine.** CC 12 is "Param 1" for any
   track, and CC 20 is "Amp attack" for a synth only. A pattern CC that names
   only a CC number is ambiguous, so an assignment must carry the track as well
   as the CC and the value.
6. **CC 46 is one CC for all tracks.** "Track Parameters" cannot address one
   track's pattern. A workable mapping is therefore either one CC per track
   (eight CCs) or one CC whose value carries the cell.
7. **The sheet reaches tracks an extension cannot.** A pattern on track 9 to 16
   is in the sheet and in the project, but `extension_pattern` and
   `extension_write` refuse `track >= 8` (`extension_stock.cpp:66,110`). An
   assignment that points there cannot be switched by an extension today.

## What "assignable" could mean

| Option | What the user assigns | Needs |
| --- | --- | --- |
| A. Scene per CC value | nothing: CC 85, value = scene 0-98 | No SDK change, if CC 85 works from a pad. A scene is 8 patterns at once |
| B. A table | "CC 60 value 3 = track 2, pattern 5" | A CC event, a launch action, and all-track state |
| C. One cell CC | value = a cell number, 0-63 | The same, with a fixed formula and no table |

Option A is tested in minutes and answers whether pattern launching from MIDI
exists at all. Option B is what the word "assignable" means, and it is option A
plus a table.

## The pattern selection logic, found

The XY keeps a track's selection in one byte, and its patterns in one block. All
of it is at the project data (`word(0x840a0524)`):

| What | Stock path | Read in the SDK |
| --- | --- | --- |
| Which pattern a track plays | `8d586014(track)` gives the pattern, `8d587708(track)` gives its block | `extension_stock.cpp:67`, `aux_tracks.cpp:148` |
| **All 16 tracks' selections at once** | `byte(project + 0x98 + scene*33 + track)`, with the scene at `byte(project + 6)` | `checkpoint.cpp:60,134`, `track_control.cpp:99` |
| The same byte, stock's own reader | `8d584238` | `abi-1.2.1.md:2760` |
| How many patterns a track holds | `word(project + 0xd7c + track*0x53f44 + 0x53f40)`, at most 16 | `checkpoint.cpp:59`, `aux_tracks.cpp:117` |
| One pattern's record | `project + 0xd7c + track*0x53f44 + pattern*0x53f4` | `checkpoint.cpp:57` |
| **Any** pattern's notes | the list starts at the pattern record `+ 0x457c`, which is where `notes::Container` sits; its count is at `+0x457c + 0x786` | `checkpoint.cpp:111,202` |
| The current pattern's notes, by stock's own call | `8d5875c8(track, 0)`. The second argument is **not** the pattern index: the SDK's host test requires 0 (`tests/fixtures/extension_stock.cpp`, `mode != 0` fails), and no SDK code passes another value, so what a non-zero one selects is unknown | `extension_stock.cpp:115` |
| A track's mute in this scene | flag `0x02` in the byte at `+16 + track` of the scene record | `track_control.cpp:99` |
| Change the selection | copy the 33-byte record, set the bytes, paste with `8d585b90`, then `8d587668(track)` and `8d597730(controller, track)` | `checkpoint.cpp:240-246` |

**So all 256 cells are reachable, and at one time.** The 16 selections are 16
contiguous bytes: one read gives every track's current pattern and every mute.
Each track's pattern count is one word, so 16 words give the whole shape of the
grid, and any pattern's note list is its record plus `0x457c`. Writing is
one 33-byte paste and one refresh a track.

The SDK already does all of this: the checkpoint copies the 33 bytes, the track
control reads a mute from them, and the note writer opens the current pattern's
container.
**The data is not the limit.** Three things stop an extension:

1. `Context` carries the selected track only.
2. `extension_pattern` returns the current pattern, and refuses track 8 and up
   (`extension_stock.cpp:66`). The aux tracks are unreachable through the API.
3. There is no CC event, and an extension has no project pointer, so it cannot
   read the block itself. Only the SDK's platform layer can.

## How a CC can carry a cell

Sixteen patterns need sixteen values, and one CC has 0 to 127, so a pattern
index fits in one value. Three shapes work, and the Launchpad's Components app
can send any of them from any pad:

| Shape | CC | Value | Cells | What it needs |
| --- | --- | --- | --- | --- |
| A cell per track CC | `60 + track` (8 CCs for the instrument tracks, 16 for all) | pattern 0-15 | 128 or 256 | The simplest for a grid: pad at row r, column c is `CC 60+c`, value r |
| A cell per channel | one CC, for example 60 | pattern 0-15 | 256 with channel = track | The channel must reach stock's handler with its number |
| A row | one CC, for example 60 | pattern 0-15 | 16 rows | Sets all 16 tracks to the same pattern |

Free rows in the sheet, for a choice of CCs: 0-6, 16-19, 42-45, 47-79, 82-84,
87-89, 91-101, 103 and 106. Do not take 85 (scene), 102 (active track), 104 or
105 (play and stop): stock already uses those.

**What a launch writes.** The paste stores the new byte in the current scene's
record, so a CC press changes that scene, exactly as changing a scene's patterns
on the XY does. The screen does not move, and transport does not stop.

## The Context problem

`Context` carries one track:

```cpp
struct RecordingContext {
    u32 project, pattern, track, length, scale, quantization;
    bool editable, recordable;
};
struct Context { RecordingContext recording; bool playing; };
```

The grid needs all 16 slots: which pattern each track plays now, and which
patterns each track holds, and whether each is empty. Stock keeps that in one
place only, the live scene record of 33 bytes at `+0x98 + scene*33`, read by
`8d584238` (probe 5 confirmed its layout). No SDK call exposes it.

So there are three choices, and only two of them are real:

1. **Widen `Context`** with a grid block: the live 16 pattern bytes, the 16 flag
   bytes and the per-pattern note counts. Cost: one read of 33 bytes a
   controller update, and 256 note counts only when the project's edit revision
   changes. `operator==` stays on the old fields, so note writes do not start
   failing when a pattern moves.
2. **Add a getter** instead, `project::playing_pattern(track)`, and leave
   `Context` alone. The LED side needs the whole grid a frame, so this is a call
   a frame either way.
3. **Store it in the extension.** This does not replace the read. The record is
   the truth; the extension's own `user/<id>.cfg` holds the *assignments*, not
   the state. Useful for option B, and not a substitute for 1 or 2.

The warning from the first method holds: a pattern launch does not select a
track, so the screen stays. That part of the old design carries over unchanged.

## The smallest first test, no build

1. Send **CC 85, value 1** from a controller on channel 1, then value 2. Does the
   XY change scene? If yes, scenes launch from MIDI today.
2. Send **CC 104** and **CC 105**. Play and stop.
3. Send **CC 102, value 3**. Does track 4 become active, and does the screen
   follow?
4. Send a CC the sheet does not list, for example 110, and look at the log for
   anything that mentions it.

Any MIDI source will do: a Launchpad in programmer mode sends CCs from its
buttons, and a computer with a MIDI tool can send all four on channel 1. This
answers the method's central question before a single line of C++.

## What upstream would need, for option B or C

| Part | Why |
| --- | --- |
| A `midi_cc` event | Channel, CC number, value, and which port it came from, so a DIN cable and a USB pad cannot collide. Observe only; an observer cannot swallow stock input |
| All-track state | `Context` gains a grid block, or the SDK gains a getter (above) |
| A way to launch | `launch_pattern(track, pattern)`, pasting the live record as `checkpoint` does. Not proven on the device yet |
| A permission for a CC | Today an action is granted from a key press in a claim the extension owns. A CC is not a key. This is the same "an action without a key press" problem as the USB drain, so that `ActionScope` work is needed here too |
| Docs | `docs/extensions.md`, `docs/abi-1.2.1.md`: the CC event's fields, the scope, the thread, the stock path |

## Probe 9: the cell paste

Built as `candidate-20261213-2342` from branch `pattern-cc`, SDK `7305053d`. A
temporary block in `extension_stock.cpp` runs once a boot,
300 controller updates in, while stopped. It reads the live scene record, sets
track 1's byte to pattern index 1, pastes it with `8d585b90`, refreshes track 1,
and writes `user/lp_paste.txt`:

```
lp_paste scene 0 holds0 3 screen 05 updates 300
lp_paste before 2 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
lp_paste after 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
lp_paste current 8d... want 8d... screen 05
```

What each line answers:

- `before` and `after`: whether the paste wrote the record, or stock refused it.
- `current` against `want`: whether stock's own current-pattern pointer
  (`8d586014`) agrees that track 1 now holds pattern 2. If they differ, the paste
  wrote the record and stock did not follow.
- `screen`: whether the XY's page stayed. Same byte means no screen change.

Use a scratch project: a paste writes the current scene's record, which is the
same thing stock writes when you change a scene's patterns.

**The cell paste works, 13 Dec 2026.** `candidate-20261213-2356` wrote:

```
lp_paste holds 1 1 3 2 1 1 1 1 1 1 1 1 1 2 1 1 scene 0 screen 00 updates 120
lp_paste track 2 holds 3 now 1 target 0 before 0 0 1 1 0 0 ...
lp_paste after 0 0 0 1 0 0 ...
lp_paste current 856e686c want 856e686c screen 00
```

- Track 3 (index 2) played pattern 2 (index 1); after the paste its record byte
  is 0, so it plays pattern 1.
- Stock's current-pattern pointer (`8d586014`) equals the block of pattern 1, so
  stock followed the record, not only the bytes.
- The screen byte did not change, and nothing crashed.

So **one 33-byte paste with `8d585b90`, then one refresh, switches one track's
pattern and leaves the screen alone.** That is the cell launch the CC grid
needs.

**The row works, and a missing pattern is clamped, 13 Dec 2026.**
`candidate-20261214-0000` did both in one boot:

```
lp_paste make track 2 holds 3 target 3 before 0 0 0 1 0 ...
lp_paste make after 0 0 2 1 0 ... holds 3 current 856f1054 want 856f6448 notes 0 screen 00
lp_paste row before 0 0 2 1 0 ...
lp_paste row after 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
lp_paste row screen 00 updates 300
```

- **The row works.** One paste with all sixteen bytes set, then one refresh a
  track, moved every track to pattern 1, and the screen byte did not move.
- **A missing pattern is clamped, not created.** The track holds 3 patterns and
  the probe asked for index 3, the fourth. Stock kept the count at 3 and wrote
  byte 2: the last pattern that exists. `want` is the block of index 3 and
  `current` is the block of index 2, and the difference is exactly one pattern
  record (`0x53f4`).

So the paste validates an index against the track's count and clamps it down. It
does not refuse, and it does not make a pattern. **A pad for a pattern that does
not exist yet cannot create it**: the XY would play the last existing pattern
instead. The grid must light only patterns that exist, and a dark pad has to do
nothing, or creation needs a stock path nobody has found yet.

**One run, 13 Dec 2026, inconclusive.** `candidate-20261213-2353` wrote:

```
lp_paste boot updates 5 project 8563dc68 loading 0 playing 0 screen 00
lp_paste holds 1 2 5 3 3 1 3 1 1 1 1 1 1 1 1 1 scene 0 screen 00 updates 120
lp_paste track 1 holds 2 now 1 target 1 before 0 1 2 0 0 ...
lp_paste after 0 1 2 0 0 ...
lp_paste current 85697d1c want 85697d1c screen 00
```

So the probe runs, the project has seven tracks with two or more patterns, and
track 2 already played pattern 2: the paste wrote the record it already held, so
`before` and `after` match and nothing was tested. The next build flips to the
other of the first two patterns. `current` equals `want`, which says stock's
current-pattern pointer and the record agree, and the screen byte did not move.

**Two empty files, 13 Dec 2026.** `user/lp_paste.txt` came back 0 bytes twice,
and neither boot's log held a `lp_paste` line. The build is not the fault: the
controller-update hook at `0x8c0baaf0` differs from stock in the image, and the
`lp_paste` strings are in it. The file's open ran, so the probe reached its
tick, and the lines stayed in stock newlib's buffer: only a close writes them
(the defect of 9 Dec, notes/pitch-bend.md). `candidate-20261213-2351` keeps the
lines in RAM and does one open, write and close at the end.

## Open questions

1. Does CC 85 work from a USB host device plugged into the XY? The code says the
   handler runs for any received CC; a CC from a pad's port is unproven. Probe 0
   proved notes arrive from the same port.
2. Is the sheet current for OS 1.2.1, the version this SDK builds? It is TE's
   published map, and nothing in the SDK confirms or denies a row.
3. Does the XY answer CCs while stopped? A grid launch usually happens while
   stopped or playing, so both matter.
4. Do CCs arrive while the MIDI track is muted, and does mute stop them? That
   decides whether a user can silence the note side and keep the CC side.

## Order

1. The four sends above. No build, one session.
2. If CC 85 works: write up scene launching, and check whether a scene is enough
   for the grid's rows. That is a product decision, not an SDK one.
3. If it does not: option B or C, which starts with the `midi_cc` event and the
   all-track state, then one launch action, on a test build.
4. The Launchpad driver from the first method still sends the LEDs. Whatever
   reads the presses, the light side is done and measured.

## Mute from a pad, 17 Dec 2026

Stock keeps mute per scene: byte `project + 0x98 + scene*33 + 16 + track`,
bit `0x02`, with the scene at `project + 6` and project word at `840a0524`.
Stock's CC 9 handler (`8d58e7be`) calls `8d5934fc(0x860c6adc, track, 2 or 0)`;
that calls `8d585394(track, flags)` to write the flag (and set project `+0xc`
change count and `+8 = 1`), then `8d4dc8d2(track, flags)` to publish the mute
flags to the audio side (shadow byte at `0x08037420 + track`). Stock's player
mute gate treats flags exactly `2` as muted.

The `pattern_notes` note hook now checks the current scene's pattern for the
pad's track. If it equals the pad's pattern, it toggles that scene flag with
the same `8d5934fc` call instead of queueing a launch; this runs on the MIDI
task as stock's CC 9 does. Otherwise it queues `pattern_cc` as before.
`Context::grid.muted[16]` reads the flag bits for the Launchpad extension.

LED states on the Launchpad: dark = track lacks pattern; dim white = empty;
light blue = has notes and is not playing (palette 37); pulsing green = current
pattern playing unmuted (palette 21); red = current pattern of a muted track
(palette 5, static). Palette 37 and 5 come from the Mini MK3 palette table and
are not yet checked on the device.
