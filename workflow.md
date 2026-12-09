# Shared workflow

This folder is one person's Open-XY firmware environment. It holds the
authoritative **combined recipe**. Several features can progress at the same
time; only approved work reaches the recipe, and only the recipe builds
firmware.

The published Open-XY rules come first: `open-xy/AGENTS.md`,
`open-xy/CONTRIBUTING.md` and the guides in `open-xy/docs/`. This environment
adds no rule that contradicts them.
[`upstream-alignment.md`](upstream-alignment.md) compares the two and lists
where we stop short.

## Four separate states

| State | Where it lives | Set by |
| --- | --- | --- |
| Implemented on a feature branch | `worktrees/<feature>` | the feature's own commits |
| Promoted to the combined recipe | `recipe.json` (source pins) | `recipe promote` |
| Included in a delivered build | `builds/<delivery>/` with `receipt.json` | `build` |
| Tested on the device | a note in `recipe.json` `evidence`, and the receipt | you, on the OP-XY |

One state never implies the next. A passing check is not a delivery. A delivery
is not a device test.

## Layout

| Path | Holds |
| --- | --- |
| `recipe.json` | The combined recipe: SDK commit, machine and extension pins, firmware target, build settings, layout, evidence, rollback |
| `history/` | Every previous recipe and every promotion record. Append-only |
| `sources/` | Clean trees of each pinned commit (`git`-ignored input cache) |
| `worktrees/` | One git worktree per SDK feature (`git`-ignored) |
| `builds/` | Delivery packages: `install/` (device files), `meta/`, `receipt.json` |
| `scratch/` | In-progress build trees |
| `variants/` | Other recipes for a record or a check, such as `no-machines.json`; they change nothing until promoted |
| `tools/opxy.py` | The one CLI: recipe, feature, contrib, build, deliveries |
| `upstream-alignment.md` | This environment against the published Open-XY rules |

The SDK checkout is `../open-xy`; machines are their own repositories, cloned
next to it, and reach a build only through their pins.

## Reading and validating the recipe

```sh
python3 tools/opxy.py recipe show
python3 tools/opxy.py recipe validate        # structure, pins, and what this computer still needs
```

`validate` prints `WARN` for pins this checkout has not fetched yet, `BLOCKED`
for build inputs only the owner of the device can supply (stock `os.ldr`, the
Blackfin toolchain), and `ERROR` for a recipe that is not usable.

## Integrating the shared baseline into a feature

```sh
python3 tools/opxy.py feature new shift-bend      # branch + worktree from origin/staging
cd worktrees/shift-bend
# ... work, commit, run python sdk.py check in this worktree ...
python3 ../../tools/opxy.py feature integrate shift-bend   # merge the newer staging in
```

`feature integrate` merges the baseline into the feature branch. It never resets
a branch and never discards unfinished changes: with a dirty worktree it stops
and says so.

Toolchain for a check inside a worktree: the worktree has no `local/`, so point
its `check` at the SDK checkout's tools, or use the Docker replica:

```sh
. ../../open-xy/local/tools/env.sh
OPXY_CXX="$OPXY_CXX" open-xy/.venv/bin/python sdk.py check   # from the worktree
```

## Promoting a feature

When the owner says "put this in the combined recipe", the feature agent
promotes it itself. No second approval step.

1. Freeze the checkpoint: commit the feature branch and record the passing check.
2. Copy the live recipe and change only the pins this feature owns:
   `cp recipe.json scratch/proposed.json`, edit the SDK commit or a machine pin.
3. `python3 tools/opxy.py recipe promote --from scratch/proposed.json --name shift-bend`
   — it keeps every unrelated pin, ID and setting, snapshots the previous
   recipe into `history/`, validates, writes atomically, then reads it back.
4. `python3 tools/opxy.py recipe pin --sdk <branch-or-commit>` is the short form
   when only one pin moves.

A promotion changes the recipe. It does not build anything.

## Building and delivering

```sh
python3 tools/opxy.py build --plan                    # pins, collection and the exact command
python3 tools/opxy.py build                           # one entry point: validate, pin, build, assemble, receipt
python3 tools/opxy.py build --proposed scratch/p.json # test an unpromoted checkpoint; the recipe stays as it is
```

`--proposed` follows the published rule that a test build must not change the
approved recipe. It builds from the proposed pins, names the delivery
`candidate-<time>`, marks the receipt `"promoted": false`, and records no
layout.

The helper refuses to build when:

- the recipe has an error, a missing pin, or a missing stock `os.ldr` or toolchain;
- a pinned tree is not exactly its commit;
- the delivery folder already exists (a delivery is immutable);
- the build writes no `candidate/os.ldr`.

It builds in `scratch/<delivery>/` from clean trees of the pinned commits, then
copies only the device files to `builds/<delivery>/install/`, keeps the
package's `manifest.json`, `layout.json` and `build.json` in `meta/`, and writes
`receipt.json`.

The receipt answers "is this feature in this build": it holds the recipe
snapshot and its SHA-256, every source pin, the stock OS hash, the firmware hash,
and the hash of every installed file. It also says `"device_tested": false`
until you say otherwise.

The build records its `layout.json` as the recipe's next build layout, so
machine numbers stay the same in later builds. It never copies anything to the
device:

```sh
python3 ../open-xy/sdk.py device push builds/<delivery>/install   # your instruction, not the helper's
```

Keep the newest two deliveries and their receipts:

```sh
python3 tools/opxy.py deliveries list
python3 tools/opxy.py deliveries prune --keep 2 --dry-run
```

## Pull requests

Work that goes back to Open-XY follows its rules, not this file's:

- Branch from `origin/staging` (`feature new` does), and target `staging` with
the pull request.
- `main` takes only a release from `staging`, or a catalog-only pull request
that changes `catalog/machines.json` or `catalog/extensions.json`. CI refuses
anything else.
- Open or pick an issue, write `Closes #<issue>`, and fill the pull request
template: Change, then Checks.
- Keep firmware, stock artwork and private logs out of the pull request. Never
add the recipe, a promotion record or a delivery to it.

```sh
python3 tools/opxy.py contrib check <feature>                 # against staging
python3 tools/opxy.py contrib check <feature> --base main     # a catalog-only change
```

It stops on a branch that is not based on `origin/staging`, on no commits ahead
of the base, on a `main` pull request that touches anything except the two
catalog files, and on any firmware, private file or build output in the change.

A local promotion is not an upstream merge. The pull request still needs
review and merge, and the SDK version or drawing ABI number is taken at that
merge, not here.

## Evidence and rollback

- `recipe.json` `evidence` lists what was checked: a log path, what it proves,
  and the date. Host checks never count as a device test or a CPU measurement.
- Every recipe change first copies the live recipe to `history/`, and
  `rollback.snapshot` names it. `rollback.delivery` names the delivery the
  current recipe was built as, so the previous image stays known.
- A failed or unwanted delivery: keep the folder, restore the recipe with
  `recipe promote --from history/<snapshot>.json --name rollback`.

## What this computer cannot do yet

- No stock OS 1.2.1 `os.ldr` is on this Mac, so `build` stops with `BLOCKED`.
  Copy `os.ldr` from the device to the path in `recipe.json`.
- `open-xy/sdk.py check` fails natively here (Apple clang 15 is used as `g++`).
  Use the Docker replica: `sh ../open-xy/local/tools/ci-docker.sh --jobs 4`.
- This Mac is not the release host. `docs/toolchain.md` says only
  `windows-x86_64` reproduces the reference module bytes, and `sdk.py kit`
  refuses to run elsewhere. A personal image built here is valid but differs in
  instruction order.
- **Macro Osc and Timestretch cannot build on this Mac.** Both need GCC's
  arithmetic runtime. Only the Windows release compiler profile pins
  `lib/gcc/bfin-elf/8.0.0/libgcc.a` in `profiles/toolchains.json`; the
  `darwin-arm64` and `linux-x86_64` profiles pin no runtime
  (`docs/toolchain.md:70`). A build with either machine stops at compile with
  `This compiler profile has no authenticated arithmetic runtime`, and no
  delivery is written. The other five -- fm2op, Karplus, Chords, Ring Mod and
  Ping Pong -- compile here. `build --plan` cannot show this, because a plan
  runs no compiler. Build the full set on a Windows x86_64 computer, or keep a
  candidate of the five on this Mac with `build --proposed`.
- A new or changed catalog entry needs the hardware CPU readout with average and
  peak. `recipe.json` `evidence` records where that measurement is.
