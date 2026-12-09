# This environment against the Open-XY documentation

The setup in this folder comes from one private working document. This page
compares it with the rules that `open-xy` publishes, so nothing we do conflicts
with them. Read the originals:

- `open-xy/AGENTS.md` — which task goes where.
- `open-xy/CONTRIBUTING.md` — branch workflow, checks, pull requests, issues.
- `open-xy/docs/build.md` — toolchain, stock files, build, install.
- `open-xy/docs/catalog.md` — machine and extension entries, submission.
- `open-xy/docs/extensions.md` — extension repository and registry.
- `open-xy/docs/profiling.md` — the hardware CPU readout.
- `open-xy/docs/toolchain.md` — the release host.
- `open-xy/.github/workflows/ci.yml` — the `main` branch gate.

## Clause by clause

| The working document says | What the Open-XY docs say | What this environment does |
| --- | --- | --- |
| Keep one authoritative combined recipe | There is no recipe file upstream. Work is branches, pull requests and the catalog | `recipe.json` is private, outside every checkout, and never enters a pull request |
| A shared SDK integration branch holds approved SDK changes | `staging` is the one integration branch; work branches from `origin/staging` and its pull request targets `staging` (`CONTRIBUTING.md#branch-workflow`) | The recipe pins an `origin/staging` commit. Feature work uses `feature new` from `origin/staging`. No second long-lived integration branch exists |
| Record each machine's exact commit and source location | Catalog entries hold `repository`, `tag`, the full `commit` and `path`; a machine lives in its own repository (`docs/catalog.md#entries`) | Recipe entries copy those fields. Published machines keep their catalog commits |
| Record firmware target and authenticated stock inputs | Exact stock OS 1.2.1 `os.ldr` from the device, outside every checkout; the stock content is hash-checked (`docs/build.md`) | `firmware.stock_os` names that external path; the helper refuses to build without it |
| Record machine IDs, screen IDs and reservations | Reserve an ID only when you intend to publish. Engine, effect and page numbers come from each build's `layout.json` (`docs/catalog.md#submit-a-machine`) | `ids.reserved` lists held IDs. The helper passes the previous delivery's `layout.json` so numbers stay |
| Record required content, artwork and preset packaging | The build writes `candidate/` with only the device files (`docs/build.md#5-install`) | `builds/<delivery>/install/` is that `candidate/` tree, byte for byte |
| A build is immutable and made from checkpoints | Use a new `--out` for every build; a failed build leaves none | A delivery folder is never overwritten; a failed build leaves no delivery |
| Reject changed source during compilation | The build checks stock and tool hashes and reconstructs its output | The helper checks every pinned tree before and after the build and stops on any change |
| Use focused tests and previews between device builds | `sdk.py test`, `sdk.py preview`, `sdk.py check`; hardware CPU profiling before submitting a machine | Same commands in the worktrees; macOS `check` uses the Docker replica |
| One build and delivery entry point | `sdk.py build` is that entry point; `sdk.py device push` copies files, and only on instruction | `tools/opxy.py build` wraps `sdk.py build` and adds no build logic of its own. It never operates the device |
| Building must not operate the device | Builds contact no device; device operations need a separate instruction (`docs/build.md`) | Same. A receipt says `"device_tested": false` until a person writes otherwise |
| Promote approved work to the recipe | Upstream, a maintainer reviews and merges the pull request | A local promotion is not an upstream merge. A pull request still needs review and merge |
| Keep repositories and backups private | A contribution to `open-xy` is public by nature | The recipe, history and deliveries stay private. Only the code, tests and docs that belong upstream go into a pull request |

## Pull request rules the helper now checks

`python3 tools/opxy.py contrib check <feature>` reads a feature worktree and
applies the published rules:

- The branch is a feature branch, not `main` or `staging`.
- The branch contains `origin/staging`; otherwise run `feature integrate`.
- The branch has commits that the base lacks.
- A pull request that targets `main` changes only `catalog/machines.json` and
  `catalog/extensions.json`. Everything else targets `staging`; CI enforces
  this (`.github/workflows/ci.yml`).
- No firmware, private file or build output is in the change: `.ldr`, `.tfw`,
  `.zfw`, `.bin`, `.elf`, `.zip`, `.exe`, `.dll`, `local/`, `private/`,
  `build/`, `dist/`, `.env`.
- A catalog-only change is told to target `main` instead.

Then it reminds you of the parts a person writes:

- Open or pick an issue and write `Closes #<issue>` (`CONTRIBUTING.md`).
- Fill the pull request template: Change, then Checks with the commands and
  outcomes. Keep firmware, stock artwork and private logs out.
- Report a device observation with the exact image and asset hashes. A build
  that succeeds is not a hardware timing measurement.

## Where this environment deliberately stops short

These are limits of the local tooling, not disagreements with the docs:

- **Reference bytes.** `docs/toolchain.md#hosts` says only the `windows-x86_64`
  release host reproduces reference module bytes. This Mac (`darwin-arm64`)
  produces a valid module with a different instruction order. A personal image
  is fine; a published package or browser kit comes from the release host, and
  `sdk.py kit` refuses to run here.
- **Release verification.** A native change needs
  `sdk.py check --native-package` on the release host
  (`docs/build.md#release-verification`). This environment's delivery receipt
  does not replace that step. A personal build does not need it.
- **Catalog CPU readout.** A new or changed catalog entry needs the
  revision-bound hardware readout with both `block_percent` and
  `peak_percent` (`docs/profiling.md`), added to the entry. The receipt has no
  such field: measure it and record it in `recipe.json` `evidence` and in the
  catalog entry.
- **New extension events, claims or actions.** They are a separate SDK pull
  request against `staging` (`docs/extensions.md#add-an-extension`). A feature
  that needs one cannot be finished in its own repository alone.
- **Machine submissions.** A published machine's pull request changes only its
  one catalog entry and comes from its own repository. Our pins follow that;
  the recipe never replaces it.
