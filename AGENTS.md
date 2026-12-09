# Agent entry: personal firmware environment

Work on OP-XY firmware in this workspace starts here:

1. `open-xy-personal/recipe.json` — the authoritative combined recipe. It says
   which SDK commit and which machine and extension commits a build uses.
2. `open-xy-personal/workflow.md` — the commands: validate the recipe,
   integrate the shared baseline, promote a feature, build and deliver, find
   evidence and rollback checkpoints.
3. `open-xy-personal/tools/opxy.py` — the one build and delivery entry point.

Read them before you change firmware-related code, including in an old chat.
Keep the four states apart: implemented on a branch, promoted to the recipe,
included in a delivery, tested on the device. Do not imply that one establishes
the next.

The checkouts keep their own instructions: `open-xy/AGENTS.md` and the core
machines' `AGENTS.md`.
