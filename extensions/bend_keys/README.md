# Bend keys

A settings extension: only `extension.json`, declaring the SDK's `bend_keys`
capability. It links one small GUI-side unit, `bend_latch`, and no machine code.

Stock: `-` alone changes the octave, and Shift with `+` or `-` transposes the
track. With this extension, tap Shift twice: `-` and `+` become a momentary pitch
bend of the selected track, down and up, as far as the track's own bend range.
Hold a key to bend, let go to return, and tap Shift twice again to give the keys
back to stock. Each change shows `+/- pitch bend activated` or
`+/- pitch bend deactivated` in the middle of the screen.

Bend mode takes a press only when no other control and no Shift is held: with the
1-4 BAR button or Metronome down, `-` and `+` keep the job stock gives them there
(the bar count, the metronome), and with Shift down they go to stock's own shifted
handler, so bend mode overrides no other use of them. A keyboard key held down does
not stop a bend.

The bend is stock's own: the keys call the entry stock's strip dispatch calls,
so the track's bend range applies and the voices of any engine move, on any kind
of track. The latch stores no pitch, so no note is left bent, and a track you leave mid-bend
is cleared at once.

Select it in the builder's Extensions step, or build it into firmware beside your
machines:

```sh
python ../open-xy/sdk.py build --machine <folder> ... --extension extensions/bend_keys --stock-os <stock os.ldr> --out <dir>
```

`bend_keys` is a build capability, so `sdk.py settings apply` can't add it to an
existing image.

Needs the SDK's `bend_keys` capability. OS 1.2.1 only.
