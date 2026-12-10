# Proposal for the Open-XY maintainers: a Shift event and a documented key take

Status: **draft, not opened**. Written 10 Dec 2026 against `origin/staging`
(8f34babd). It asks for two interfaces. Nothing is opened, and no branch exists.

This is a design request, not a pull request. It says what we need, what the SDK
has today, a suggested shape for each, and what we would do with the answer.

## What this asks for

1. **A Shift event.** A press and a release, with a microsecond time, so an
   extension can count a Shift double tap without reading a private byte of the
   stock image from a GUI tick.
2. **A documented key take.** A supported way for an extension to consume a
   queued key before stock handles it, and to give it back later. Today only the
   firmware's own player code does this, and only on one page.

Both are needed by one small feature: an extension that makes `-` and `+` a
momentary pitch bend after a Shift double tap.

## The feature, in three lines

Stock: `-` and `+` alone move the keyboard's octave, and with Shift they
transpose the recorded track. The extension: a Shift double tap latches bend
mode, so `-` and `+` bend the selected track down and up instead, and the next
double tap gives the keys back to stock. The bend is stock's own entry, so this
is a gesture and a key route only, not audio code.

## What the SDK has today

| Fact | Where |
| --- | --- |
| `keys` has `metronome`, `record`, `minus`, `plus` and `none`. There is no Shift key | `sdk/include/opxy/extension.hpp`, `namespace keys` |
| No event delivers a Shift press. `Control.unmodified` says afterwards whether Shift was held, for a queued key | `extension.hpp`, `struct Control` |
| `queued_control` arrives "after stock handled it", and observers "cannot transform live input or consume stock controls" | `extension.hpp`, `Hooks` comments; `docs/extensions.md`, Events |
| A claim is one exclusive key. Its `chords` defer the **modifier** and bypass stock for the chord's key; the claim key itself is still stock's | `docs/extensions.md`, Claims and actions; `sdk/platform/extension_controls.hpp`, `ControlRouter::route` |
| `-` and `+` are already legal chord keys: 53 and 54, below 56 and outside 26..49 | `tooling/extensions.py`; `profiles/extensions.json`, `metronome_checkpoint` |
| One take exists, in firmware code: `player_buttons.cpp` takes 53 and 54 while Shift is held, input is enabled and the player page is the screen. Stock then sees neither the press, its repeats, nor the release | `sdk/platform/opxy-1.2.1/player_buttons.cpp` |
| Shift's live state is readable, so the information exists: the byte at `0x0803be1c`, read by stock's own leaf `0x8d51f184` | disassembly of OS 1.2.1 (`stock.hpp` `shift_held`) |

So both halves of the feature are **possible** today, and neither is
**supported**: the extension must read a stock address that no interface names,
and it must add code to the SDK's own key router. That is why we ask.

## Shape 1: a `shift` event

| Field | Suggestion |
| --- | --- |
| Name | `shift`: it delivers Shift's change of state, nothing else |
| Data | `Control`, with the new `keys::shift`, `pressed`, `time`; `accepted` and `modifier` unused |
| Stage | Input, at the controller, before this update's keys reach the router |
| Access | Observe |
| Thread | Controller path, with every current event |
| Host | Firmware-wide, as an extension |
| Site | The controller update at `0x8c0baaf0`, which already carries `context` and `motion`: one edge detect per update, from Shift's live state. Stock's own leaf `0x8d51f184` reads that state from the byte at `0x0803be1c`; whether the update's first argument carries the same bits is for the implementer to settle |
| Why not widen an event | No event carries a held modifier. `queued_control` reports `unmodified` once, after the fact, for keys that reach the queue |
| Cost | Two bytes of state and a compare per controller update. Stock is not touched, and a build that does not subscribe keeps its current bytes |

The edge must come from the controller update and not from the key queue:
Shift never enters the queue, so there is no press to tap into. A double tap
needs both edges and their times, which one update-synchronous event gives.

## Shape 2: a documented key take

A claim cannot express this. A claim is one key, owned outright, and stock must
lose that key for the whole build. This feature needs **two** keys, and it must
take them **only while the latch is set**, so that stock's octave and transpose
work again the moment it clears. That is a run-time decision per event, not a
static ownership.

Suggested shape:

- `extension.json` declares the keys the extension may take, e.g.
  `"take": [53, 54]`. Two extensions that name the same key fail the build, as
  two claims with the same key do now.
- `Hooks` gains `take_key`, called at the existing key site (`0x8c0b6184`,
  already the SDK's for `queued_control`) **before** stock's dispatch. It
  returns nonzero to keep the event.
- The rules, which are `player_buttons.cpp`'s, written down:
  - a taken press keeps its repeats and its release, even if the extension stops
    taking that key during the hold, and every one of those events is delivered
    to the extension;
  - any event the callback does not keep goes on to stock unchanged, with no
    delay and no queue;
  - the callback runs only while the extension's context is current, like every
    other callback, and may not allocate, block or write;
  - no new firmware site is needed: the take is a call at the site the SDK
    already owns.
- A claimed key is not takeable, so the two rules never disagree.

An alternative, if you prefer one registry: a claim with `"take": true` and a
callback that answers per event. We would take either, as long as the decision
is per event and the keys are given back.

## Questions

1. Would you accept the `shift` event as described? Is `Control` the right
   carrier and `keys::shift` the right number, or would you rather have a
   separate struct?
2. Would you accept a per-event take, and in which layer: `extension.json`, the
   registry in `profiles/extensions.json`, or `Hooks` alone?
3. Is there a reason to keep the take out of extensions, for example that a take
   can starve a stock gesture that the user cannot get back?
4. Which release would carry either part? We can ship the feature before them,
   but only with our own build.

## What this does not ask for

- No change to stock behavior when no extension keeps a key.
- No transform of keys other than the ones an extension declares.
- No new action that edits notes, patterns or a project.
- No permission for an extension to read stock addresses that no interface
  names. This proposal removes the one such read the feature has today.

## Our build today, for context only

The feature works on the OP-XY. A device log of image `d25e3a31…` reads
`bend latch 1 track 4 centslo -c8 centshi c8 sends 1ba preslo -1fff preshi 1fff`,
and the owner hears the pitch bend. It costs, in SDK source:

- `sdk_extensions_key`: `if (sdk_bend_latch_take(event)) return;` before the
  router, so 53 and 54 never reach stock while the latch is set;
- `sdk_extensions_controller_update`: a `sdk_bend_latch_tick()` call, which polls
  `0x0803be1c` for the double tap.

Both are edits of files the SDK owns, so the extension cannot ship as it is.
With the two shapes above, the same unit would subscribe to `shift` and declare
`"take": [53, 54]`, and the SDK source would not change.
