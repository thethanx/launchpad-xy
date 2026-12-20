# Drop steps in odd meter

A settings extension: only `extension.json`, declaring the SDK's `odd_meter`
capability. It links one small GUI/sequencer unit, `odd_meter`, and no machine
code. It does not depend on the Launchpad extension.

Stock's sequencer always runs a 16-step bar. This extension makes each bar play
only its first steps for the project's time signature:

| Time signature | Steps played | Step timing |
| --- | --- | --- |
| 3/4 | 12 | sixteenth notes |
| 4/4 | 16 | stock, unchanged |
| 5/4 | 10 | eighth notes |
| 6/8 | 12 | sixteenth notes |
| 7/8 | 14 | sixteenth notes |
| 12/8 | 12 | eighth notes |

The remaining steps in each 16-step bar are skipped. After the last played step,
playback jumps to step 1 of the next bar. Notes in dropped steps do not play;
notes in later bars keep their stock positions. For example, in 3/4 a note at
step 13 does not play, and a note at step 17 (bar 2, step 1) plays at the start
of bar 2. A multi-bar pattern loops after the last played step of its last bar.

Playback only: project and pattern bytes stay in stock's 16-step layout. The
extension reads the low nibble of byte `0x1f` of the live project header (stock
getter `8d584418`; time signature 0 = 3/4, 1 = 4/4, 2 = 5/4, 3 = 6/8, 4 = 7/8,
5 = 12/8). The same field is byte `0x1c` in a serialized `.xy`. In 4/4, or with
no project or an unknown signature, it does nothing.

For 5/4 and 12/8, when a track still has stock's default 1/1 track scale, the
extension uses 1/2 scale so the shortened bar keeps its full duration. A track
scale you set yourself is kept. 3/4, 6/8 and 7/8 use stock's sixteenth-note steps.

Select it in the builder's Extensions step, or build it beside your machines:

```sh
python ../open-xy/sdk.py build --machine <folder> ... --extension extensions/drop_steps_odd_meter --stock-os <stock os.ldr> --out <dir>
```

`odd_meter` is a build capability, so `sdk.py settings apply` cannot add it to an
existing image. Needs the SDK's `odd_meter` capability. OS 1.2.1 only.
