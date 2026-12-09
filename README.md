# Personal Open-XY firmware

The combined recipe for one person's OP-XY firmware, and the commands that
build it.

- `recipe.json` is the authority: which SDK commit, which machine and extension
  commits, which firmware target and build settings.
- `workflow.md` has the commands and the rules.
- `tools/opxy.py` does recipe checks, feature worktrees, pull request checks,
  builds and receipts.
- `upstream-alignment.md` compares this setup with the published Open-XY rules,
  so work and pull requests follow them.

```sh
python3 tools/opxy.py recipe validate
python3 tools/opxy.py recipe show
python3 tools/opxy.py build --plan
```

This repository stays private. It holds no firmware: every delivery is under
`builds/`, which git ignores, and every firmware input stays outside all
checkouts.
