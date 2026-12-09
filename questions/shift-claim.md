# Question for the Open-XY maintainers: Shift as a claim modifier

Status: draft, not sent. This asks for a decision before any code is written, so
we know whether the feature can ship at all.

## The feature

An extension for the OP-XY's pressure-sensitive pitch-bend pad. While a note
sounds:

- hold **Shift** and press **+** or **-** to bend the pitch;
- double-tap **Shift** to latch, so **+** and **-** bend without holding Shift.

The pad itself would be silenced while the extension owns the bend.

## What the SDK has today

| Fact | Where |
| --- | --- |
| `keys` has `metronome = 1`, `record = 50`, `minus = 53`, `plus = 54`, `none = 256`. **There is no key number for Shift** | `sdk/include/opxy/extension.hpp:31-34` |
| `queued_control` delivers "a queued key (not keyboard keys 26-49)" | `sdk/include/opxy/extension.hpp:109-111` |
| A claim's `key` is a queued key, and `chords` are the queued keys used with it as a modifier | `docs/extensions.md`, Claims and actions |
| "Shift, extra held controls and modal screens keep stock dispatch." | `docs/extensions.md`, Claims and actions |
| Precedent: `metronome_checkpoint` is key 1 with `chords: [50, 53, 54]`, so **+** and **-** already work as chords | `profiles/extensions.json:5` |
| The runtime already knows when Shift is held: `Control.unmodified` is false when it was | `sdk/include/opxy/extension.hpp:41-42` |

So the gesture is one permission away from the existing design, but it is blocked
twice: Shift has no key number, and Shift deliberately keeps stock dispatch. The
latch also needs Shift **press** events, and no event delivers a Shift press.

## Three shapes, with what each needs

**A. Shift becomes a claim key.**
`keys::shift`, and a claim such as `shift_pitch_bend` with `chords: [53, 54]`.
Needs a key number, delivery of Shift press and release as a queued control, and
the rule widened so a claimed Shift press is deferred on normal performance
screens and replayed when the chord does not follow. Risk: Shift changes many
stock screens, so every stock Shift gesture on those screens would wait for the
chord timeout while an owner is selected.

**B. No claim on Shift; expose the held bit instead.**
The motion sample (or a small accessor) says whether Shift is held. The extension
reads `+` and `-` from `queued_control` without claiming them, and stock still
handles those keys. No deferral and no stock delay at all. The latch is the cost:
a double-tap needs press events, so it would have to move to a key that is
delivered, such as a double-tap of a claimed free key.

**C. An event action, like `monitor_input`.**
A `pitch_bend` action on `motion`, with the Shift bit in the sample. No key claim
is involved, so nothing is deferred. This needs the same Shift visibility as B.

## Questions

1. Would you accept **Shift as a claim key and modifier** (shape A)? If yes, how
   should a deferred Shift behave on screens where stock Shift matters: replay on
   release as an unused modifier tap does today, or another rule?
2. If not, would you accept **exposing whether Shift is held** to a `motion`
   subscriber or an event action (shapes B and C)? That needs no deferral and
   changes no stock key handling.
3. Is there a reason Shift is outside `keys` that we should respect, for example
   that it never enters the key queue at all?
4. If none of these fits, which gesture shape would you prefer for a
   "modifier plus key" feature? A claim on a free key, with `chords` for the two
   keys, already works today and would let us ship without any of this.
5. Do you want this as a claim in `profiles/extensions.json`, or as a new
   capability in `docs/extensions.md`, and which release would carry it?

## What we will do with each answer

- **A accepted**: one SDK pull request against `staging` adding `keys::shift`, its
  delivery and the deferral rule; then the extension in its own repository.
- **B or C accepted**: one smaller pull request exposing the Shift bit; then the
  extension uses `queued_control` for **+** and **-** with no claim.
- **Neither**: the feature cannot ship as designed. We would fall back to a claim
  on a free key with `chords: [53, 54]`, which needs no SDK change, and drop the
  Shift gesture.

## What this does not ask for

- No change to stock behavior when no extension owns the claim.
- No new action that edits notes, patterns or a project.
- No change to how Shift works in menus, editing or the recorder.

## Evidence from the stock image, for context only

This is our own reading of OS 1.2.1, not a request. Shift's live state is the byte
at `0x0803be1c`, read by `0x8d51f184`, so the firmware has the bit the shapes above
would expose. The bend itself is a separate and unsolved question, recorded in
`../notes/pitch-bend.md`; this question is only about Shift, and it decides
whether the feature is worth building.
