# Live pitch bend extension: design and open questions

Status: SDK groundwork started. Worktree `open-xy-personal/worktrees/pitch-bend`
(branch `pitch-bend`, from `origin/staging` 8f34babd). No SDK source changed yet.
The address hunt is stopped. The decision is at [Decision](#decision-9-dec-2026),
near the end of this note.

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
- **Two stock setters, two jobs** (both verified in the 1.2.1 image):
  - `8d5acea8(project, track, index, value)` is the **live** set: it forms
    `0x4080 + track*0xe8 + index*4` and stores the value there, then calls
    `8d5acd9c` to publish it to the audio side. It changes no stored value, so it
    records no parameter lock.
  - `8d5acf28(project, track, index, value)` is stock's **base** set: it calls
    `8d58781c` (the track's engine) and writes the stored project value as well as
    the live one, then publishes. While stock records, this is the path that
    records a lock. The SDK binds this one as `stock::set_parameter`
    (`sdk/platform/opxy-1.2.1/stock.hpp:97`) because a machine's edit is meant to
    be kept; SDK code that must not lock calls `8d5acea8` directly.
- Stock's bend is modulation, not a single word: `tooling/default_preset.json` has
  `"bendrange": 8191` and `"modulation": {"pitchbend": {"amount": 16384,
  "target": 0}}` beside the engine's other saved fields.
- Shift's state is stock's `0x8d51f184` (`stock::shift_held`, `stock.hpp:101`).
  In the image it is a leaf that reads one byte at `0x0803be1c`.

- Held notes: per-track 128-pitch map `86bda258`, read `8d5b7d10`, set `8d5b7d54`,
  clear `8d5b7d2c` (`sdk/platform/opxy-1.2.1/note_activity.cpp`, `docs/abi-1.2.1.md:736-741`).
- Stock already retunes held notes every tick for the Brain: `8d58c474` calls
  `8d58c250(track, pitch, flags)` and sends the result through the audio board as
  message `0xc3` (`docs/abi-1.2.1.md:1129-1137`). A bend that retunes through the
  same message would follow sequenced notes too.

## Findings from the stock 1.2.1 image (9 Dec 2026)

Tool: `tools/stock_image.py` reads the image named by the recipe's `stock_os`,
unpacks the loader blocks, and dumps bytes, strings or code at an address. The
image's application window is `0x8c000000`..`0x8dffffff`; 1,861,260 stored bytes
cover it.

### The bend parameter words: 46 and 47

Stock names its own track words from index 42. The function at `0x8d568ea8`
takes a word index, compares it with `42`, returns an empty string below that,
and otherwise indexes the pointer table at `0x8406e640` with `index - 42`. The
16 entries, read from the image, are:

| Word | Name | Word | Name |
| --- | --- | --- | --- |
| 42 | modwheel target | 50 | tuning |
| 43 | modwheel amount | 51 | width |
| 44 | aftertouch target | 52 | transpose |
| 45 | aftertouch amount | 53 | tuning root |
| **46** | **pitchbend target** | 54 | high pass |
| **47** | **pitchbend amount** | 55 | velocity target |
| 48 | velocity sens | 56 | velocity amount |
| 49 | portamento type | 57 | detune |

So the pitch bend of a track is the modulation pair **word 46 (target) and word
47 (amount)**, and both are ordinary live track words: written by `8d5acea8` and
saved per pattern at `+0x3864`. `bendrange` is not one of the 58 words; it is a
preset field elsewhere, which fits the SDK's own preset template
(`tooling/default_preset.json`).

### The lever has a calibration page

Strings in the image name it: `pitchbend.svg` (`0x84057f38`), `fader1`,
`fader2`, `stick`, `leftmax`, `rightmax`, `editor`, `calibrate`, `press left`,
`press right`, `calibrating..`, `l: %d`, `r: %d` (`0x84057f30`..`0x84057fe0`).
The page's builder is at `0x8d54d584`. This first pass guessed that the page read
the lever's live value through `[P4 + 0x20]` with `P4 = 0x84eb5a60`; the second
search disproved that, and the entries below replace it.

## Second search (9 Dec 2026)

Method: every address below came from a 32-bit immediate in the disassembly
(`P4=-2064948768`, then mapped back to `0x84eb5a60`), from a string found with
`tools/stock_image.py strings`, or from a `CALL`/`RTS` boundary read at the
address. Nothing here is taken from an older note.

### Correction: `0x84eb5a60` is a screen object, not the stick's value

- Verified: the calibration page's builder loads `P4 = -2064948768` =
  `0x84eb5a60` at `0x8d54d5ae` and passes `[P4 + 0x20]` to the row lookup
  `0x8d520308`.
- Verified: `0x8d520308(object, a, b)` reads `[object + 0x8]` and calls
  `0x8d5f10cc`, so it finds a row inside a widget. The operand is a child
  object, not a live value.
- Verified: `0x8d54819c` reads one byte at `0x84eb5a60` and returns booleans for
  control codes `0x43`, `0x2a` and `0x51`. It has no direct `CALL` site in the
  image (0 hits over 1,861,260 disassembled bytes), so it is reached as a screen
  callback through a pointer, not called as a value reader.

So `0x84eb5a60` belongs to the calibration page's own widget tree. The earlier
sentence in this note that called it "the controller object" and said the page
reads the lever's live value from it was wrong.

### The calibration record and its page

- `0x84eb59e8` is the stick's calibration record. Its initialiser at
  `0x8d548150` (a leaf with no calls) writes `+0x4 = 1024`, `+0x8 = 2048`,
  `+0xc = 512`, `+0x10 = 3216`, `+0x14 = 6432`, `+0x18 = 1608` and
  `+0x1c = 166886` (`0x28c26`), and zeroes `+0x0` and `+0x20`. The six numbers
  read as two halves of three points each, and the page's strings name the halves
  `fader1` and `fader2`.
- The page's state functions are `0x8d547fe0` and `0x8d548088`; they read and
  write `0x84eb5a0c`..`0x84eb5a40` and take their page definition from
  `0x84057858`, in the same data run as `pitchbend.svg`, `stick`, `leftmax`,
  `rightmax`, `press left`, `press right` and `l: %d`/`r: %d`.
- `0x8d548088` is called once, from `0x8d523d3c`, inside the big per-tick
  dispatcher at `0x8d523d10` that also calls `0x8d548d5c` and `0x8d548a54`.
  So this cluster is updated every GUI tick, and the stick is a control that
  stock reads continuously.

### What the GUI sends to the audio board

The sender functions are consecutive and build one packet each:

| Sender | Message |
| --- | --- |
| `0x8d4dc490` | `0x98`, a 32-byte packet |
| `0x8d4dc4f0` | `0x99`, a 28-byte packet |
| `0x8d4dc534` | `0xc3`, the note pitch update that `docs/abi-1.2.1.md:1129-1137` describes |
| `0x8d4dc584` | `0xa7` |
| `0x8d4dc674` | `0xb7` |
| `0x8d4dc6a8` | `0xc9` |

I first guessed that one of these carries a bend. The third search shows that
none does: they are a live-note release, a Stop cleanup ping and a project
publication ping. `0xc3` is the documented retune of one held note.

## Third search (9 Dec 2026): the callers

Method: for each address I searched the whole disassembly for `CALL 0x0x<addr>`
and read each calling function at its `LINK`/`RTS` boundaries. Roles come from
`docs/abi-1.2.1.md`, which names several of these sites independently.

### Who calls the single-value senders

| Sender | Callers | Role |
| --- | --- | --- |
| `0x8d4dc584` (`0xa7`) | `0x8d594ad8`, `0x8d597d6e` | Live-note routine in the `0x8d594xxx` region the ABI names for normalised onset and release (`0x8d594376`, `0x8d59420a`), and the routine at `0x8d597d20` that holds stock's **Stop cleanup** hook `0x8d597db8` |
| `0x8d4dc674` (`0xb7`) | `0x8d597d8c` | Same Stop cleanup routine, right after `0xa7` |
| `0x8d4dc6a8` (`0xc9`) | `0x8d5989da` | `0x8d5989c0`, which the ABI names as **project publication** (`docs/abi-1.2.1.md:2777-2780`) |

So the three messages are a live-note release, a Stop cleanup ping and a project
publication ping. None of them is a bend. The `0xa7` sender takes one byte and
writes it into a 40-byte packet; Stop passes `0xff`.

### What `0x8d548a54` and `0x8d548d5c` are

Both are four-line getters of the page framework: each tests a flag byte
(`0x84eb5a6c` and `0x84eb5af0`) and then returns a pointer (`0x84eb5a74`,
`0x84eb5af8`) unless the flag says the object is absent. `0x8d548a54` is called
every GUI tick from `0x8d523d6c`, and from the two controller paths at
`0x8d5b3a4c` and `0x8d5b4ea4`; `0x8d548d5c` once, from `0x8d523d44`. They read
no lever value.

### Verified negative: nothing reads the calibration record directly

Two scans, both empty apart from the initialiser:

1. Every 32-bit immediate in the 1,861,260 disassembled bytes was resolved and
   filtered to `0x84eb59e0`..`0x84eb5ac0`. The only hit is `0x84eb59e8` itself,
   at `0x8d548150`.
2. Every stored payload was searched for the four bytes of the pointer
   `0x84eb59e8`. No pointer to the record exists anywhere in the image.

So the function this search was after does not exist: none of the five callers,
and no other code, reads the calibration record `0x84eb59e8` by address. The
record is written by its initialiser and by the page through the framework, and
nothing takes its value back out.

### What this means

- The pitch-bend page and its record look **dormant** in this image: a page that
  stores a calibration nobody reads. That fits a firmware shared with another
device, but that is a hypothesis, not a finding.
- The bend the extension wants is therefore not reachable through the messages
  above. Track words 46 and 47 remain the only confirmed bend state.

### Next step

The next search is the audio side's own modulation input: which message, if any,
carries a per-track bend value into the audio copy of the track words at
`0x84eab39c`, and which receiver writes it. The message table there is the one
place a live bend must appear if this image has one at all.

## What the bend control is, from Teenage Engineering's own guide

The OP-XY's pitch bend is not a lever: it is a **pressure-sensitive strip** at
the bottom left of the case. Pressing the left half bends down, the right half
bends up (`https://teenage.engineering/guides/op-xy/hardware-overview`, section
1.2, and the product page's "pressure sensitive pitch bend"). This matches the
calibration page found in the image: `fader1`/`fader2`, `leftmax`/`rightmax`,
`press left`, `press right` - two halves, each with its own range.

The guide also names the stock controls behind words 46 and 47: in the preset's
`mod` page you choose `pitchbend target` and `pitchbend amount`, and holding
Shift while turning the amount knob anticlockwise sets the pitch bend's pitch
modulation to **off** (`.../guides/op-xy/how-to`, section 22.9). So stock already
has a way to silence the bend: set its amount to zero. That is word 47.

## Cost of the two routes, for this feature

Question from the owner: does it save code to turn the bend pad off, or to let
the extension write the pad's live value so Shift + `+`/`-` replace it?

| Route | What it needs | Code |
| --- | --- | --- |
| Turn the pad off, own the bend | Write word 47 = 0 with the live setter `8d5acea8` while the extension is active, restore the saved value when it stops. Then produce the bend ourselves: retune held notes through the `0xc3` sender `8d4dc534`, or hook the per-tick remap at `8d58c474` and add a semitone offset | Small to silence: two live writes on already verified addresses. Larger to bend |
| Write the pad's live value | One writer of one word per tick, and the pad is replaced by construction | Smaller, **but the value is not found** |

The second route is the better architecture and the smaller one at the call
site, but it needs an address nobody has found. Every message the GUI sends to the
audio board is now listed (ids `0x00`, `0x02`, `0x04`, `0x05`, `0x08`, `0x28`,
`0x83`, `0xa2`, `0xa3`, `0xa4`, `0xa7`, `0xa9`, `0xab`, `0xaf`, `0xb0`, `0xb2`,
`0xb3`, `0xb4`, `0xb7`, `0xb8`, `0xc3`, `0xc6`, `0xc9`), and every one traced at
that time was a note release, a Stop ping or a project/publication ping. **This
was later corrected: `0x83` does carry a bend** (see "Recheck" below). The
calibration record `0x84eb59e8` has no reader in the whole image.

So today the answer is: **silencing the pad is cheap and verified; replacing its
live value is cheaper only if that value exists, and it has not been found.**
The smallest confirmed path is to silence word 47 and bend by the same mechanism
stock uses for a retune, which is the work still to design.

## Decision (9 Dec 2026)

Three ways to build the feature. Only addresses already verified in this note are
used.

| | What it does | What it needs | Risk |
| --- | --- | --- | --- |
| **A. Silence word 47, retune held notes** | While the extension owns the bend, the pad is off and the bend is a pitch offset on the track's sounding notes | Write word 47 live (`8d5acea8`), restore it after; send `0xc3` (`8d4dc534`) for each sounding note each tick | The retune path is the one stock uses for its own remap, so it is known to work on held and sequenced notes. The offset must be re-sent while the bend moves. **Steps: not acceptable**; see "Making the bend smooth", route A2 |
| **B. Silence word 47 only** | The pad is off, but the extension has no bend to put in its place | The same two live writes | Not a feature by itself. It leaves the user with a dead pad |
| **C. Wait for the pad's live value** | The extension writes the value the pad feeds, so one write replaces both the pad and the bend | An address nobody has found: the record `0x84eb59e8` has no reader, and the value later proved to be a sensor field recomputed every update | **Closed** (see the Recheck below): there is no stable value to write |

### Recheck (9 Dec 2026): the strip's value is a sensor field, not a stored value

After the trace of `0x83`, route C is re-examined. **The answer does not change:
A stays the route, and C is now closed rather than merely unproven.**

| | What the trace shows |
| --- | --- |
| Where the value lives | `[sensor + 0x14]`, read by `0x8c088caa` as `>> 10`. It is a field of a hardware object, refilled from the strip each controller update |
| Where it goes | Byte `reading + 128` in the buffer `0x8400afcc`, written by `0x8c08c7d4`, posted as `0x83` in the same function |
| Why C cannot work | There is no stable place to write. The object field is overwritten by the driver each update, and the published bytes are written and sent inside one function, so a write lands either before it is recomputed or after it has been sent. C needed a **stored** live value; what exists is a **recomputed** one |

What C would need, and does not have:

1. A write that survives the driver's own refill of `[sensor + 0x14]`.
2. A write point between the refill and `0x8c08c7d4`, which the extension cannot
   place, because the motion callback is not ordered against that function.
3. Proof of which of the three objects is the strip, and the meaning of the
   fixed-point scale. Both are still open.

### A new option D, considered and rejected

`0x83` is a plain byte channel, so an extension could in principle post its own
`0x83` payload with a made-up bend. It is rejected for three reasons:

1. No action in the ABI posts a raw message. `Actions` has only `insert_notes`,
   `notify`, `replace_notes` and `checkpoint`, so D needs a new, wide door.
2. Stock posts `0x83` on every controller update, so two writers would race and
   the last one would win.
3. The scale and the audio-side receiver are not known, so the payload cannot be
   built from evidence.

### What the recheck changes for A

One design point becomes firmer. The pad keeps sending its reading every update,
so word 47 must be **0 for the whole time the extension owns the bend**, not just
set once at the start. That is what A already says; the trace now gives the
reason. The restore on release also matters more: until word 47 comes back, the
pad is dead.

Nothing else in A moves: the retune through `0xc3` is still the only bend this
note has verified, and it is still whole semitones only.

## Making the bend smooth (9 Dec 2026)

Whole semitones are not good enough. This round found where fine pitch lives, and
the shape a smooth bend must take.

### Stock's pitch is already fine: it is in cents

| Evidence | Detail |
| --- | --- |
| The note pitch routine `8d5c09d6` | Loads `1200.0` and `100.0` and converts both to fixed point through `8d5bf5ec` (`0x8d5c09d6`..`0x8d5c0a34`), so it works in cents with hundredths |
| The per-track pitch table `0x86bdd830` | 8 tracks, **48 bytes each**, so 12 words a track and `0x180` bytes in all. The last byte is `0x86bdd9af`, and the note table starts at `0x86bdd9b0` - the two meet exactly. The words are **16.16 fixed point cents in -1200..+1200**, the range the SDK's own simulator harness fills and calls "the per-track tuning words" (`tests/fixtures/pitch_constants_sim/harness.cpp:63`). That harness randomises `0x1a0` bytes, which is `0x180` plus the first 32 bytes of the note table: a range of addresses to vary, not the table's size |
| The note table `0x86bdd9b0` | 128 entries, rebuilt by the loop at `0x8d5c0b1c` from the tuning root and scale |
| The preset's own bend fields | `bendrange` 8191 and `pitchbend.amount` 16384 (`tooling/default_preset.json`) |

### Where the fine value lives, and why that decides the design

A scan of every 32-bit immediate in the whole image finds the table `0x86bdd830`
in **only three places, all in the audio code**: `0x8d5be98a`, `0x8d5c0a7e`,
`0x8d5c0aa6`. No GUI-side code touches it.

So the fine pitch belongs to the audio core. This note first read that as a dead end,
because the messages it had traced carried only bytes. The next section finds the
message that carries a word.

### Found: a fine pitch channel, message `0xC1` (verified)

The image has a second, fine-grained pitch channel beside `0xc3`:

| Step | Address | What it is |
| --- | --- | --- |
| Sender | `0x8d4dca04` | A GUI-side sender that copies two bytes (`B[SP+0x1c] = R0`, `B[SP+0x1d] = R1`) and one 32-bit word (`R2`) into a packet, then sends it with id `0xc1` (`0x8d4dca30`). It has no direct `CALL` site, so a table reaches it |
| Receiver | `0x8d5b1678` | The audio-side dispatcher: it reads the id byte `B[P5]`, compares it with `0x31` and `0x83`, then indexes the table at `0x840ab554` with `id - 0xa1` for ids up to `0xc5` |
| Case | index 32 → `0x840ab5d4` → `0x8d5b1b98` | Reads `B[P5+0x2]` (track), `B[P5+0x3]` (index), `[P5+0x4]` (**32-bit value**) and calls the setter |
| Setter | `0x8d5be970` | Stores the word at **`0x86bdd830 + track*48 + index*4`** (`R6 = 0x30`, `R0 = R0.L * R6.L`) and sets a per-track dirty byte at `0x86bdac70 + track` (`R1 = 0x86bdac70 + R0`, `B[P0] = 1`) |

### Verified against the image (9 Dec 2026)

Each number in the table above was re-read from the stock image, not carried over:

| Check | How it was read | Result |
| --- | --- | --- |
| Dispatcher table base | The immediate at `0x8d5b1768` decodes to `0x840ab554` (signed `-2079673004`) | Confirmed |
| Guard and index | `R0 = -0xa1`, `R0 = R2 + R0`, `R2 = 0x25` (37), `CC = R0 < R2`, so ids `0xa1`..`0xc5` use the table and `index = id - 0xa1` | Confirmed |
| Case index | The pointer `0x8d5b1b98` sits at `0x840ab5d4`, which is base + 32 * 4 | index 32, so **id `0xC1`** |
| Case entry is real code | `0x8d5b1b94` is `JUMP.S` (end of the case before), then NOP, then `0x8d5b1b98` starts the handler | Confirmed |
| Payload order | The handler reads `B[P5+2]`, `B[P5+3]`, `[P5+4]`; the sender stores `B[SP+0x1c] = R0`, `B[SP+0x1d] = R1`, and `R2` as a 32-bit word | (track, index, word) |
| Stride 48 | `R6 = 0x30` before `R0 = R0.L * R6.L`; `8 * 48 = 0x180`; `0x86bdd830 + 0x180 = 0x86bdd9b0`, the note table | Confirmed |

Two corrections came out of this check. The table row that gave 52 bytes a track
was wrong: the stride is 48, giving twelve words a track, and the `0x1a0` figure
belongs to the harness's address range only. The dirty flag is not a note-table
byte either: it is a per-track byte array at `0x86bdac70`.

So the payload is `(track, index, value)` and the value is **16.16 fixed point
cents**, one of twelve words per track. The bytes are contiguous: `FP - 6` is
`SP + 0x1e`, so the two byte stores at `SP + 0x1c` and `+ 0x1d` and the word at
`SP + 0x1e` land side by side, which is what the handler reads.

One caution: neither the dispatcher nor the setter checks `index`. The twelve-word
bound comes from the geometry only, so an index of 12 or more writes into the next
track's words, and past track 7 into the note table at `0x86bdd9b0`.

### Verified, and what is only a hypothesis

Keep these apart. The hypothesis below was later checked against the pitch routine
and **retracted**; the next section gives the reason.

**Verified against the image:**

- A GUI-side sender `0x8d4dca04` composes a packet of two bytes and one 32-bit word
  and sends it with id `0xc1`.
- The audio dispatcher `0x8d5b1678` routes ids `0xa1`..`0xc5` through the table at
  `0x840ab554`, and id `0xC1` (index 32) reaches `0x8d5b1b98`.
- That handler passes `(track, index, value)` to the setter `0x8d5be970`, which
  stores the 32-bit value at `0x86bdd830 + track*48 + index*4`.
- The words there are 16.16 fixed point cents, and the audio pitch code reads that
  table (`0x8d5be98a`, `0x8d5c0a7e`, `0x8d5c0aa6`).

### Read stock's pitch routine: the twelve words are scale degrees (verified)

Reading the pitch routine changes the answer. It also retracts the earlier idea
that one of the twelve words could be the pad's bend. The twelve words are **not**
twelve modulation sources. Each one is the cents offset of a semitone class in the
track's scale.

What the code does:

- `8d5c0a70(track, note, x)`: `R3 = 0x30` (48), `R0 = track * 48`,
  `R7 = 0x86bdd830`, `R0 = R7 + R0`, then `CALL 8d5c09d6(record, note, x)` with
  `record = 0x86bdd830 + track*48`.
- In `8d5c09d6` the word that is read is chosen by a semitone class.
  `R2 = x + 0x3c` (60), `R1 = note + 0x90` (144), `R5 = R1 - R2`, so
  `R5 = note - x + 84`. Then the divide-by-12 idiom: `(R7:6) = R5 * 715827883`
  (`0x2AAAAAAB`), `R1 = R7 >>> 1` (the product's top 32 bits shifted, about
  `R5 / 12`), `R1 *= 12`, `R6 = R5 - R1`. The remainder `R6` is `R5 mod 12`, so
  `R6` is a semitone class in 0..11.
- `R2 = R6 << 2`, `P4 = record + R6*4`, and `R1 = [P4]` is the word for that class.
  Beside it, `P1 = 0x86bdd9b0 + (x+60)*4` gives the note's base pitch, and the code
  adds `100 * class` cents on top. So a degree is 100 cents plus its stored offset.

That is a scale table: twelve degrees, one offset each, and the index is the
degree. **Pitch bend is not one of the twelve.** The dirty byte at
`0x86bdac70 + track` fits too: changing a degree has to rebuild the 128-entry note
table, which the loop at `0x8d5c0b1c` does.

So `0xc1` sets a scale degree. It cannot bend a held note. The route that hooked
it is withdrawn.

### The sender has no caller (verified negative)

`0x8d4dca04` builds the `0xc1` packet, but nothing in the stored image reaches it:
no `CALL` in the whole disassembly targets it, and no stored 32-bit word holds its
address. Its neighbours have the same shape with their own ids: `0x8d4dc980`
sends `0xc0` (`R1 = 0xc0` at `0x8d4dc9b2`) and `0x8d4dcab0` sends `0xa8`
(`R1 = 0xa8` at `0x8d4dcab6`). The family exists; this member's trigger is not
visible, so it may be reached indirectly or go unused in 1.2.1.

### The route that gives a smooth bend: A2, one add on the audio side

With the scale channel out, the smooth bend has to be added where stock forms a
voice's pitch:

1. **Reserve eight words of DDR** (16.16 cents), one a track, owned by the SDK.
2. **Add them where pitch is formed**, in the patch's own code, the way
   `pitch_constants` rewrites two sites and `sample_voice` patches the sampler.
   The cents arithmetic is already there, so an offset costs one add.
3. **Write them from the motion callback**, once per controller update.
4. **Silence the pad as A already does:** word 47 = 0 while the extension owns the
   bend, restored on release.

One thing is still unread: where a **sounding** voice takes a change of pitch each
block. The three readers of the scale table are at note-start time and in a copy,
so the per-block site is the next step, and it is the site this patch would touch.

### What it replaces, and what stays

| Option | Verdict |
| --- | --- |
| `0xc3` retune per note (route A) | **Not acceptable as the bend**: whole semitones, and it has to walk every sounding note each tick |
| Portamento glide between semitone steps | Rejected: the steps are still semitone jumps, and glide adds lag that the gesture does not have |
| Posting our own `0x83` payload | Rejected earlier and still: stock posts `0x83` every controller update, so the two writers race |
| Overlaying one of the 58 live words (track control, SDK 1.9) | **Promising and free of SDK change**, but no word is proven to be a fine pitch the audio side applies to held notes. Worth one test, not a plan |
| Hooking the `0xc1` cent channel (the withdrawn A3) | **Withdrawn**: the channel sets scale degrees, and the twelve words hold no bend |

`0xc3` stays only as the fallback for a build without the native patch, where a
stepped bend is better than none.

### Still open before the patch can be written

1. **Where a sounding voice takes a pitch change each block.** This is the site
   A2 patches, and it is the one thing still missing before a patch can be
   written. The scale-table readers are at note-start time and in a copy.
2. **Where stock applies the pad's bend.** The pad is smooth, so some audio path
   takes its value every block. Finding that path may show a better site than A2,
   or confirm that a new cents offset is the simplest way.
3. **What the twelve scale degrees are called in the UI**, so the note does not
   call them modulation words again.

A device test that holds a note and touches the pad would show the effect quickly,
but it needs the owner's instruction. None of this is verified on a device.

### Recommendation: A, with A2 inside it

The bend mechanism changes from A's retune to A2's cents offset, because whole
semitones are not acceptable and the scale channel cannot bend. The silencing half
stays: word 47 = 0 while the extension owns the bend. That makes "the pad is off"
true in stock's own terms:
word 47 is exactly the control the guide says turns the pitch bend's pitch
modulation off. C would be smaller at the call site, but a feature cannot be
built on an address that does not exist yet, and the search has stopped.

One design point decides how A is written. The extension's callbacks do not tick:
`queued_control` fires on a key event, once. A bend needs a value re-asserted
while it moves, so the action belongs beside `monitor_input`, on the `motion`
event, which stock calls once per controller update. The extension reads Shift
and `+`/`-` in its claim, keeps the bend in its own state, and renews the bend in
each motion callback, exactly as `monitor_input` is renewed.

### What A needs in the SDK

1. **A claim** in `profiles/extensions.json`: `shift_pitch_bend`, its `key` the
   Shift control, `chords: [54, 53]`. This also needs the deferral rule widened:
   today Shift keeps stock dispatch (`docs/extensions.md`, Claims and actions).
   That is the one change a maintainer must agree to. The question is drafted in
   [`../questions/shift-claim.md`](../questions/shift-claim.md): Shape A is the
   Shift claim, B exposes the held bit only, C is an event action. Shape B or C
   would ship without any deferral, so the answer decides whether this is one
   SDK change or two.
2. **An event action** `pitch_bend`, declared `event: "motion"`,
   `exclusive: true`, with no `requires` (like `monitor_input`): one owner per
   build, and only a `motion` subscriber may ask for it.
3. **`MotionActions`** gains one function, appended last, taking a signed bend in
   **cents in 16.16 fixed point**, the unit stock's own pitch arithmetic uses, and
   returning a refusal when the track is not an instrument track.
4. **A bit** in `sdk/platform/extension_runtime.hpp` in registry order, and the
   action's scope set to motion.
5. **The adapter** in `sdk/platform/opxy-1.2.1/extension_stock.cpp`:
   - an audio-side patch (route A2) that adds the extension's cents word to the
     track's pitch where a voice's pitch is formed, plus its eight DDR words;
   - on the first nonzero bend, save word 47 and write 0 to it live (`8d5acea8`),
     so the pad stops adding pitch, and keep it 0 while the bend is held;
   - on release, a track change, a project or pattern change, or when the
     extension stops, write the bend word back to 0 and restore word 47;
   - refuse, changing nothing, on the MIDI and CV aux tracks, since stock's own
     remap never retunes them (`docs/abi-1.2.1.md:1133-1137`).

   The `0xc3` retune is no longer part of the adapter. It stays only as the
   fallback in a build without the audio-side patch.
6. **The extension** (`extension.cpp`): the claim's chord handling, a `DoubleTap`
   for the Shift latch, one fixed range from `extension.json` for the first
   version, and the bend clamp. No saved state: the SDK has none for extensions.

### What this costs, and what it does not do

- Code: one add per voice pitch on the audio side, eight DDR words, two live writes
  and a restore path. Bounded, no allocation, no per-note walk.
- It does not change the preset: word 47 is written live, not stored, so the user's
  own bend amount comes back when the extension releases it. Pattern locks and
  saved presets keep the stored value.
- A bend moves pitch only. It cannot bend anything else the pad was routed to,
  because word 47 is set to 0 while the extension owns the bend. That is the
  trade the owner asked for.

## Found: the strip's live values (9 Dec 2026, resumed search)

One line of enquiry, from the debug line that prints pitch bend to the values it
prints. Result: the live readings are **sensor fields in fixed point**, copied
into a controller state buffer and posted to the audio board as message `0x83`.

### The chain, in order

| Step | Address | What it is, and how it was verified |
| --- | --- | --- |
| 1 | `0x8c08ce48` | The routine that prints the debug line: it loads the string `pitch bend` (`0x8400b0d4`) and the format `%d` (`0x8400b0e0`) through `0x8c041788`, a text append. Three string references in it: `0x8c08ceaa`, `0x8c08cee6`, `0x8c08cf4a` |
| 2 | `0x8c08d038` | A three-instruction wrapper whose only work is `CALL 0x8c08ce48` at `0x8c08d03c`. It has no direct `CALL` site of its own, so it is reached through a table (a debug or overlay entry) |
| 3 | `0x8c08d048` | In the same code unit, an initialiser that writes `0, 1024, 2048, 512, 3216, 6432, 1608, 0x28c26` into **`0x0801d808`** - the same eight values, in the same order, as the calibration initialiser at `0x8d548150` writes into `0x84eb59e8`. So there are two copies of the strip's calibration: one in L1 data at `0x0801d808`, one in DDR at `0x84eb59e8` |
| 4 | `0x8c088caa` | The sensor getter: `return [object + 0x14] >> 10`. A shift of 10 means the field is fixed point, and the result is the small integer the debug line prints |
| 5 | `0x0801d7a8`, `0x0801d7c0`, `0x0801d7d8` | Three sensor objects, 24 bytes apart, passed to that getter from `0x8c08c85c`, `0x8c08c82c`/`0x8c08c84a` and `0x8c08c88c` |
| 6 | `0x8400afcc` | The controller state buffer. The publisher writes bytes into it: `+0` and `+1` cleared, `+2` and `+6` set to **`reading + 128`** (a signed reading stored with a 128 bias), `+4` and `+5` cleared |
| 7 | `0x8c08c7d4` | The publisher: it reads the sensors, fills the buffer, then posts with `R1 = 0x83` and the buffer in `R2` (`0x8c08c8fa`). Four callers, at `0x8c08ca8c`, `0x8c08cab2`, `0x8c08cad8` and `0x8c08cb46`, all inside one routine in the same unit |

### What the values are

- Two readings from **one** sensor object (`0x0801d7d8`) go into the same buffer,
at `+2` and `+6`, as `reading + 128`. Two readings of one control, one per
direction, is exactly the strip the guide describes: left half bends down,
right half bends up. This is an inference from the shape of the data, not yet
proven on a device.
- The third object (`0x0801d7c0`) feeds a switch over 0 to 3, and one object
(`0x0801d7a8`) over 0 to 5. Their jump tables sit at `0x8400b088` and
`0x8400b098` and store signed codes (`-127`, `-128`, `-121`, `-120`, `-119`).
These look like modes and dead zones of the same control.
- That also corrects the earlier note: message `0x83` **does** carry controller
sensor state, and it was among the senders that had not been traced.

### What is still not proven

- Which of the three objects is the strip itself, and what the fixed-point scale
is (the shift of 10 says how the integer is formed, not what it means in pitch).
- How the audio side turns message `0x83` into the bend that words 46 and 47 then
scale. That is where the sleep is: the receiver for `0x83`.

## Tracing the strip itself (9 Dec 2026, continued)

The owner asked to trace how the strip works and where its values are stored. This
round found two new fixed points and no storage address.

### Found: the strip's own settings page is a prefs subscreen

`pitchbend` at `0x84058064` sits in one string run with `back`, `page%i`,
`cursor`, `usb clear`, `pitchbend`, `calibrate`, `prefs.svg`, and with two
assertion strings that name their source: `../src/gui/screens/prefs/prefs_screen.cpp:95
i >= 0` and `:96 i < subscreens.size()` (`0x84058030`..`0x84058110`, read as
bytes). So the pitch-bend calibration found earlier is one of the **prefs
subscreens**, and the page is entered through the settings menu, not a track page.

### Found: a debug line that prints a pitch bend number

`pitch bend` at `0x8400b0d4` (with the format `%d` at `0x8400b0e0`, beside
`distraction: %s`) is referenced from three sites: `0x8c08ceaa`, `0x8c08cee6` and
`0x8c08cf4a`. They sit inside one routine that draws text with float arguments
(`100.0`, `224.0`, `5.0` as float bits) - a diagnostic frame. That routine
receives the bend value as an argument, so **its caller reads the live value**.
That caller is the next concrete place to look.

### Checked and empty

- No code or data points at `pitchbend` (`0x84058064`): a search of every stored
  payload for that pointer finds nothing, so the prefs list is built by index or
  by a factory table, not by name pointers.
- The strip has no queued key number: it is absent from everything the
  `queued_control` event can deliver, and `keys` in `opxy/extension.hpp` names no
  such control.
- `0xa9` (`0x8d5ad078`) and `0xb8` (`0x8d5b6d5c`) are table writes, not the strip.

### Best explanation that fits all evidence

The strip is a **modulation source**, not a parameter and not a key. Its value is
scaled by word 47 (`pitchbend amount`) and routed to a destination by word 46
(`pitchbend target`); stock applies the result to the sounding voices, which is
why the pad bends smoothly while a retune through `0xc3` cannot. No address for
the source value itself has been found; the debug line above is the first place
that provably holds it.

This stays a hypothesis until that caller is read, and the hunt is stopped for
now by the owner's instruction.

## Can Shift `+`/`-` move the strip's own value? (9 Dec 2026)

Short answer: **not with anything found so far, and not its bend range either.**

What the strip's values are, and what is known about each:

| Part | Evidence | Reachable? |
| --- | --- | --- |
| Pressure, two halves | TE's guide: "pressure sensitive, bends down on the left, up on the right"; the calibration page's `press left` / `press right`, `leftmax` / `rightmax`. The trace found the value: sensor field `[object + 0x14] >> 10`, sent as a byte in message `0x83` | Read, but **not writable**: recomputed every controller update |
| Calibration record `0x84eb59e8` | Six points (1024/2048/512 and 3216/6432/1608) plus `0x28c26`, written by `0x8d548150` | Written, never read: no code and no pointer reaches it |
| Bend range `bendrange` | A preset field (`tooling/default_preset.json`), on the shifted instrument page per TE's guide | No word index, no address |
| Where the strip's effect enters pitch | The modulation pair word 46 (target) and word 47 (amount), both verified | Only as parameters; the source value is not exposed |

Two more senders were read this round and are not the strip: `0x8d5ad078` (`0xa9`)
writes a value into a table at `R4 + 0x3f00` for each of eight tracks
(`0x8d5ad1aa`..`0x8d5ad1c6`), and `0x8d5b6d5c` (`0xb8`) writes one word into a
table at `0x86bd9c84` before posting. Neither carries a pressure value.

### What this means

- Shift `+`/`-` **cannot** increment the strip's value: the value is not in a place
  the SDK can write, and the calibration that would give it a meaning is not even
  read by stock.
- The extension **cannot** reuse the strip's bend range, because `bendrange` has
  no word index or address in this image. The range has to come from
  `extension.json`.
- What the extension *can* reuse is the strip's **off** switch and its routing:
  word 47 (amount) and word 46 (target). Setting word 47 to zero silences the
  strip exactly as the preset's own "off" does.

So the shape of the feature does not change from the decision: silence word 47,
and hold the bend in the extension with its own range.

## Pitch units of the `0xc3` message (9 Dec 2026): whole semitones

Question: can a retune give a smooth bend, or only whole semitones?

**Answer: whole semitones.** The message carries MIDI pitch numbers in single
bytes, so there is no room for a fraction of a semitone.

How I checked, from the two functions I read in full:

- The sender `0x8d4dc534(R0, R1, R2, arg4)` builds one 28-byte packet and puts
  four bytes in it: `B[SP+0x1c] = R0`, `B[SP+0x1d] = R1`, `B[SP+0x1e] = R2`,
  `B[SP+0x1f] = arg4`. Each argument is stored with a byte store (`B[...]`), not a
  16- or 32-bit store. The id `0xc3` is in `R1` and the board object in `R0` at
  the send.
- The only caller, `0x8d58c532` in stock's per-tick remap, passes `R1 = R7` (the
  note's source pitch, a byte read from the note record) and `R2` (the pitch the
  remap computed), plus `R0 = B[P5]` and `arg4 = B[P5+5]` from the same record.
- The function that computes `R2`, `0x8d58c418`, adds the project transpose to a
  pitch and then keeps it inside one octave by adding or subtracting 12:
  `R1 = 0x7f` (127), subtract 12 while above it, add 12 while below 0, and return
  the low byte. Only whole semitones exist in that arithmetic.

`docs/abi-1.2.1.md:1131` names `0x8d58c418` independently as "the project
transpose", which agrees with this reading.

### What that means for the bend

- A bend built on `0xc3` steps by semitones. It cannot glide.
- There is also an edge case: a note whose bent pitch passes 127 wraps down an
  octave, because `0x8d58c418` subtracts 12. A bend near the top of the range
  will jump, not clamp. The extension must clamp its bend so the sum stays in
  0..127.
- Smoothness in stock's own pitch bend comes from the modulation path (word 47),
  which is applied continuously, not from a retune. So "smooth" and "route A"
  do not go together: route A buys the gesture and the pad-off control, not a
  glide.

## Open questions left by the decision

1. **Does the Shift deferral rule change break other extensions?** A claim that
defers Shift changes what Shift does on every screen while a chord is pending.
The maintainers have to accept it; if they do not, the feature falls back to a
claim on a free key plus a modifier the runtime already defers.
2. **How fine is the bend step? Answered above:** one semitone, because `0xc3`
carries whole pitches. A smooth bend needs the modulation path. The trace shows
that path is the strip's own `0x83` channel, which is closed to us (see the
Recheck), so whole semitones stand for the first version.
3. **What happens to a note that starts while the bend is held?** It should start
bent. The first version can retune it on the next callback, which may be heard as
a short step.
4. **`bendrange` still has no address.** The first version takes the range from
`extension.json`, which sidesteps it. Using stock's own bend range means finding
that preset field later.

The device test decides questions 2 and 3, and it needs the owner's instruction.

## Work breakdown for the SDK pull request (against staging)

1. **Bend words: done.** Words 46 and 47 are verified, and the decision uses
   `8d5acea8` for word 47 and `8d4dc534` for the retune. The hunt for the pad's
   own live value is **closed**: that value is a sensor field recomputed every
   update, not a value anything can write. It is not part of this pull request.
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
