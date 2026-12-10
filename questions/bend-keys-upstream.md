# Bend keys: the issue and the pull request

Status: drafts, nothing is opened. Branch `pitch-bend`: one commit, `Bend keys: a Shift
double tap makes -/+ a momentary pitch bend`, based on `origin/staging` 1059d7ae.
`contrib check` passes. Delete this file before it goes near the SDK.

## Issue (template `task`)

**Title:** Bend keys: -/+ become a momentary pitch bend after a Shift double tap

**Goal**

A new build capability, `bend_keys`. Two Shift taps, the second released no more than 200 ms
after the first, set bend mode; the same double tap clears it, and a Shift press longer than
250 ms is a hold and is not a tap.

- While bend mode is set, `-` and `+` bend the selected track down and up instead of changing
  the keyboard's octave or transposing the track. Stock's default stays, and the keys go back
  to it the moment bend mode clears.
- The bend is stock's own: the keys call the entry stock's strip dispatch calls,
  `0x8d5974e0(0x860c6adc, track, pressure, 0)`, so the track's own bend range applies and the
  voices of any engine move, on any kind of track.
- Each change shows stock's popup in the middle of the screen: `+/- pitch bend activated`,
  then `+/- pitch bend deactivated`.
- The extension is a settings extension that names the capability, so the builder's
  Extensions step turns it on and off; `settings apply` refuses it.

**Done when**

- `bend_keys` is in `profiles/extensions.json` with its service in `profiles/opxy-1.2.1.json`,
  and `docs/extensions.md` has its settings row and its section.
- A build without the capability keeps stock's bytes and links no bend unit.
- `tests/test_bend_latch.py` covers the latch, the take and the bend against stock doubles.
- `sdk.py check` passes, and one image built with the capability has run on an OP-XY; the pull
  request names that image and what was exercised.

## Pull request

**Title:** Bend keys: a Shift double tap makes -/+ a momentary pitch bend

**Body**

```
Closes #<issue>

## Change

A new build capability, `bend_keys`, and one GUI-side unit, `bend_latch`.

It counts Shift's double tap on the controller update, from the state stock's own
leaf `0x8d51f184` reads, and shows a popup on each change. While the latch is set it
takes the `-` and `+` keys in the extensions' key router, before stock's dispatch, so
they do not change the octave and do not transpose the track. A press is taken only
when no other control is held, so with the 1-4 BAR button or Metronome down the keys
keep their stock job there (the bar count, the metronome); a keyboard key held down
does not stop a bend. The held key sends the
bend to the entry stock's strip dispatch calls,
`0x8d5974e0(0x860c6adc, track, pressure, 0)`, so the track's own bend range applies
and any engine follows. A taken press keeps its repeats and its release, as stock's
own keys do, and a track left mid-bend is cleared at once.

A build without the capability is unchanged: the hook record at `0x8d518820` is not
the SDK's, and `sdk_bend_latch_take` and `sdk_bend_latch_tick` resolve to `kit_absent`,
which answers "not taken" and "no tick".

Compatibility, and two limits to know:

- the unit runs from the `extensions` service, so a build with `bend_keys` needs an
  extension selected for the latch and the take to run;
- a collection whose player declares `shiftButtons` uses `sdk_buttons_key_queue` at the
  shared key site, so the take does not run and `-`/`+` keep stock's job while the latch
  shows its message. This pull request does not change that router.

The settings extension itself (one `extension.json`, no code) ships from its own
repository with a catalog entry; this pull request is the SDK side.

## Checks

- `PYTHONPATH=.:tests python -m unittest tests.test_bend_latch tests.test_extensions
  tests.test_pipeline tests.test_cpu_capabilities tests.test_documentation`: pass.
- `python tools/check_private_files.py --tree HEAD`: pass, 942 blobs.
- `python3 tools/opxy.py contrib check pitch-bend`: pass.
- `sdk.py check` (native, `--jobs 4`, node from `local/tools/env.sh`): 1478 tests in 143
  modules, 144 skipped. Six modules fail, and each fails the same way on untouched
  `staging` 1059d7ae on this Mac: `test_check_cache`, `test_device_identity`,
  `test_machine_records`, `test_players`, `test_sample_services`, `test_voice_heap`. No module
  that covers this change fails.
- Device: image `3636805f…` (`candidate-20261210-0038`, built from `cae06997`). The owner
  tested it on 2026-12-10 and reported every check passing: both middle messages, a held `-`
  and `+` that bends and returns, stock's octave and transpose with the mode off, and no stuck
  bend after a track change.
- Device, final build: image `60451a30…` (`candidate-20261210-1203`, commit `2a24f7f7`) is
  built, with the 200 ms window and the other-control rule, and goes on the device for the
  owner's test. <result>
- The window is 200 ms between the two releases. It was 300 ms; the owner tried 250 ms and chose
  200 ms.
```

## Before posting

1. Squash is done (one commit). A backup of the pre-squash branch is `backup/pitch-bend-pre-squash`.
2. `sdk.py check`: run it in Docker (`sh local/tools/ci-docker.sh --jobs 4`) before posting,
   because this Mac has no Docker daemon. The native run above gives the same six failures on
   untouched `staging`, so CI is the check that counts.
3. Device test is done (image `3636805f…`); the owner reported a pass on 2026-12-10.
4. Push the branch to a fork, then open the pull request with `staging` as the base.
