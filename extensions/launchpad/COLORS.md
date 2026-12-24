# Launchpad colors

The Launchpad Mini MK3 has a fixed palette of 128 LED colors, numbered 0 to 127. Launch XY sends one palette number for each pad or button. It sends the color as static (channel 1) or pulsing (channel 3); it does not use flashing (channel 2).

Use the number when you ask for a color. The names and hex values below are guides for the screen. The real LEDs can look different.

## Palette

![Launchpad Mini MK3 color palette](launchpad-palette.png)

The hex values are converted from Novation's 6-bit RGB palette (0 to 63 per channel) to 8-bit hex for preview. The palette numbers and layout match the Launchpad Mini [MK3] Programmer's Reference Manual, page 11.

## Colors used now

| Area | Item | Current color |
| --- | --- | --- |
| Top buttons | Active Session, Scene, Keys or User button | Green (21) |
| Top buttons | Session in Performance page | Amber (9) |
| Top buttons | Other mode buttons | Dim white (1) |
| Top buttons | Active arrow | Green (21) |
| Top buttons | Other arrow | Dim white (1) |
| Pattern grid | Existing empty pattern | Dim white (1); pulses when playing (light blue-green (33) on the selected track) |
| Pattern grid | Missing pattern, or slot below the last pattern without Shift | Off (0) |
| Pattern grid | Next pattern pad only, Shift held | Red (5) |
| Pattern grid | Pattern with notes, tracks 1 to 8 on other track columns | Light blue (37); pulses when queued or playing |
| Pattern grid | Pattern with notes, tracks 9 to 16 on other track columns | Purple (49); pulses when queued or playing |
| Pattern grid | Selected track column, playing pattern | Light blue-green (33), pulsing |
| Pattern grid | Selected track column, other pattern pads with notes | Dim light blue-green (35); pulses when queued |
| Pattern grid | Muted track column | Red (5); pulses when queued or playing |
| Pattern delete view | Existing pattern with notes | Red (5); held pad pulses once delete is armed |
| Pattern delete view | Existing empty pattern | Amber (9); held pad pulses once delete is armed |
| Pattern delete view | Missing or create pad | Off (0) |
| Pattern and Keys right column | Bar 1 to 4, not playing | White (3) |
| Pattern and Keys right column | Bar 1 to 4 playing now | Light blue (37), pulsing |
| Pattern and Keys right column | Bars 5 to 8 while playing, not current | Pink (82) |
| Pattern and Keys right column | Bars 5 to 8 playing now | Pink (82), pulsing |
| Pattern and Keys right column | Armed length target (first tap, bars 1 to 4 or 5 to 8) | Only the target pad on: Red (5), pulsing; all other bar pads Off (0) |
| Pattern and Keys right column | Send 1 button (Keys Expanded view and loopview: Off) | Light pink (56); pulses while its fader view is active |
| Pattern and Keys right column | Send 2 button (Keys Expanded view and loopview: Off) | Light blue (37); pulses while its fader view is active |
| Pattern and Keys right column | Mixer button (Keys Expanded view and loopview: Off) | Amber (9); pulses while its fader view is active |
| Pattern and Keys right column | Shift pad | Red (5) |
| Performance page | Percussion punch-in FX pads | Red (5); pulse while held; white while sounding |
| Performance page | Melodic punch-in FX pads | Amber (9); pulse while held; white while sounding |
| Performance page | Tape keys | Purple (49); pulse while held; white while sounding |
| Performance page | Send preview rows, lower 40% / top 80% | Green (21) / Light blue (37) |
| Mixer faders | Lit range below the level | Dim white (1) |
| Mixer faders | Current volume level | Light blue (37) |
| Mixer faders | Mute pad, unmuted / muted | Dim red (7) / Red (5) |
| Send faders | Lit range below the level | Dim white (1) |
| Send faders | Send 1 level / Send 2 level | Light pink (56) / Light blue (37) |
| Scene mode | Used current scene | Green (21) |
| Scene mode | Other used scene | Purple (49) |
| Scene mode | Queued scene, current / other | Green (21) / Purple (49), pulsing |
| Scene mode | Written scene in delete view | Red (5), pulsing |
| Scene mode | Unused scene | Off (0) |
| Keys mode | Root pitch class | Light blue (37) |
| Keys mode | Other note | White (3) |
| Keys mode | Note playing now / playing while recording | Green (21) / Red (5) |
| Keys mode | Note outside Brain scale (chromatic) | Off (0) |
| Keys mode | Drum pad / drum pad playing / muted drum pad | Light blue (37) / White (3) / Red (5) |
| Keys mode | Drum pad without a sample | Off (0) |
| Keys mode | Pitch bend up or down pad (instrument), or drum velocity up or down modifier (drum) / held | Green (21); pulse while held |
| Keys mode | Undo pad above the Clear pads (column 7 row 4), undo available / undo not available / 0.4 s hold armed | Red (5) / Dim red (7) / Red (5), pulsing |
| Keys mode | Keys page and Drum Keys Clear notes / Clear parameters pads (column 7 rows 5 and 6), idle / 0.4 s hold armed | Dim amber (10) / Dim amber (10), pulsing |
| Keys mode | Arpeggiator page toggle and hold pad, off / on | Dim white (1) / Purple (49) |
| Keys mode | Arpeggiator page rate, type and range option pads, arp off / on | Dim white (1) / Purple (49) |
| Keys mode | Filter page on/off pad, on / off | Green (21) / Dim white (1) |
| Keys mode | Filter page type left and right pads, filter on / off | Light blue (37) / Dim white (1) |
| Keys mode | Filter page selected target Frequency / Resonance / Envelope / Key | Amber (9) / Pink (82) / Green (21) / Light blue (37) |
| Keys mode | Filter page fader pads left of current level / right of current level | Dim white (1) / Off (0) |
| Keys mode | Column 8 velocity / volume / FX I / FX II fader current row | Light blue-green (33) / Light blue (37) / Light pink (56) / Light blue (37) |
| Keys mode | Column 8 fader rows below current level / rows above | Dim white (1) / Off (0) |
| Keys mode | Column 8 volume mute pad, unmuted / muted | Dim red (7) / Red (5) |
| Keys mode | Column 8 pattern pages 1 to 8 or 9 to 16, with notes / playing or queued / existing empty / next pattern pad while Shift is held / missing | Light blue (37), pulsing while queued or playing / Light blue (37), pulsing / Dim white (1), pulsing while playing / Red (5) / Off (0) |
| Keys mode | Column 8 pattern pages on a muted track | Red (5); pulses while queued or playing |
| Keys mode | Left / Right arrows for the top-corner page, arpeggiator / filter | Purple (49) / Light blue (37) |
| Keys mode | Left / Right arrows outside a top-corner page | Off (0) |
| Loopview Keys | Send fader FX I / FX II current level row | Light pink (56) / Light blue (37) |
| Loopview Keys | Cutoff / resonance fader current level row | Amber (9) / Pink (82) |
| Loopview Keys | Fader rows below current level / rows above | Dim white (1) / Off (0) |
| Loopview Keys | Filter on/off pad, on / off | Green (21) / Dim white (1) |
| Loopview Keys | Selected filter / other filter | Light blue (37) / Dim white (1) |
| Loopview Keys | Filter envelope / key marker | Green (21) / Light blue (37) |
| Loopview Keys | Loop mute, muted / existing unmuted / no loop | Red (5) / Dim red (7) / Off (0) |
| Loopview Keys | Unused left-side pads and cells | Off (0) |
| User settings | White key / Black key | White (3) / Purple (49) |
| User settings | White key / Black key outside chosen key/scale | Dim white (1) / Dim purple (51) |
| User settings | Scale pad / Quantization buttons | Light blue (37) / Dim white (1) |
| User settings | New pattern length, 1 / 2 / 3 / 4 / 5 / 6 / 7 / 8 bars | Green (21) / Light blue (37) / Purple (49) / Amber (9) / Pink (82) / Bright pink (95) / Bright magenta (53) / Bright orange (96) |
| User settings | Selected root, scale or active quantization button | Green (21) |
| User settings | Brain pad, off / on | Amber (9) / Green (21) |
| User settings | Custom scale edit: root / included note / off note | Green (21) / White (3), pulsing / Dim red (7) |
| User settings | Scene order, descending / ascending | Purple (49) / Light blue (37) |

## How to ask for a change

Name the pad or function, the palette number, and whether it should pulse. For example:

- "Make the Shift create pad green (21)."
- "Make the Shift pad light blue (37), pulsing when held."
- "Make the mute pad dim red (7)."

## Full palette

Approximate color names are for orientation only. The number is the exact palette entry.

| Index | Color | Preview hex | Index | Color | Preview hex |
| ---: | --- | --- | ---: | --- | --- |
| 0 | off | `#000000` | 1 | dim white | `#1c1c1c` |
| 2 | grey | `#7d7d7d` | 3 | white | `#ffffff` |
| 4 | bright red | `#ff4949` | 5 | red | `#ff0000` |
| 6 | dark red | `#550000` | 7 | dim red | `#180000` |
| 8 | bright orange | `#ffba69` | 9 | amber | `#ff5100` |
| 10 | dark orange | `#551c00` | 11 | very dark orange | `#241800` |
| 12 | bright yellow | `#ffff49` | 13 | bright yellow | `#ffff00` |
| 14 | dark yellow | `#555500` | 15 | very dark yellow | `#181800` |
| 16 | bright green | `#86ff49` | 17 | bright green | `#51ff00` |
| 18 | dark green | `#1c5500` | 19 | very dark green | `#102800` |
| 20 | bright green | `#49ff49` | 21 | green | `#00ff00` |
| 22 | dark green | `#005500` | 23 | very dark green | `#001800` |
| 24 | bright green | `#49ff5d` | 25 | bright green | `#00ff18` |
| 26 | dark green | `#00550c` | 27 | very dark green | `#001800` |
| 28 | bright green | `#49ff86` | 29 | bright green | `#00ff55` |
| 30 | dark green | `#00551c` | 31 | very dark green | `#001c10` |
| 32 | bright green | `#49ffb6` | 33 | bright green | `#00ff96` |
| 34 | dark green | `#005535` | 35 | very dark mint | `#001810` |
| 36 | bright light blue | `#49c2ff` | 37 | light blue | `#00a6ff` |
| 38 | dark light blue | `#004151` | 39 | very dark light blue | `#000c18` |
| 40 | bright light blue | `#4986ff` | 41 | bright light blue | `#0055ff` |
| 42 | dark light blue | `#001c55` | 43 | very dark blue | `#000418` |
| 44 | bright blue | `#4949ff` | 45 | bright blue | `#0000ff` |
| 46 | dark blue | `#000055` | 47 | very dark blue | `#000018` |
| 48 | bright purple | `#8649ff` | 49 | purple | `#5100ff` |
| 50 | dark purple | `#180061` | 51 | dim purple | `#0c002d` |
| 52 | bright magenta | `#ff49ff` | 53 | bright magenta | `#ff00ff` |
| 54 | dark magenta | `#550055` | 55 | very dark magenta | `#180018` |
| 56 | bright pink | `#ff4986` | 57 | bright pink | `#ff0051` |
| 58 | dark pink | `#55001c` | 59 | very dark pink | `#200010` |
| 60 | bright red | `#ff1400` | 61 | orange | `#963500` |
| 62 | orange | `#755100` | 63 | dark lime | `#416100` |
| 64 | dark green | `#003900` | 65 | dark green | `#005535` |
| 66 | light blue | `#00517d` | 67 | bright blue | `#0000ff` |
| 68 | dark mint | `#00454d` | 69 | purple | `#2400ca` |
| 70 | grey | `#7d7d7d` | 71 | dim white | `#1c1c1c` |
| 72 | bright red | `#ff0000` | 73 | bright lime | `#baff2d` |
| 74 | bright lime | `#aeeb04` | 75 | bright green | `#61ff08` |
| 76 | green | `#0c8a00` | 77 | bright green | `#00ff86` |
| 78 | bright light blue | `#00a6ff` | 79 | bright blue | `#0028ff` |
| 80 | bright purple | `#3d00ff` | 81 | bright purple | `#7900ff` |
| 82 | pink | `#ae1879` | 83 | dark orange | `#3d2000` |
| 84 | bright orange | `#ff4900` | 85 | bright lime | `#86df04` |
| 86 | bright green | `#71ff14` | 87 | bright green | `#00ff00` |
| 88 | bright green | `#39ff24` | 89 | bright green | `#55ff6d` |
| 90 | bright mint | `#35ffca` | 91 | bright light blue | `#598aff` |
| 92 | blue | `#3151c2` | 93 | bright blue | `#867de7` |
| 94 | bright magenta | `#d21cff` | 95 | bright pink | `#ff0059` |
| 96 | bright orange | `#ff7d00` | 97 | yellow | `#b6ae00` |
| 98 | bright lime | `#8eff00` | 99 | orange | `#825904` |
| 100 | dark yellow | `#392800` | 101 | dark green | `#10490c` |
| 102 | dark green | `#0c4d35` | 103 | very dark blue | `#141428` |
| 104 | dark blue | `#141c59` | 105 | orange | `#653918` |
| 106 | red | `#a60008` | 107 | red | `#db513d` |
| 108 | orange | `#d76918` | 109 | bright yellow | `#ffdf24` |
| 110 | bright lime | `#9edf2d` | 111 | lime | `#65b20c` |
| 112 | very dark blue | `#1c1c2d` | 113 | bright lime | `#dbff69` |
| 114 | bright green | `#7dffba` | 115 | bright blue | `#9a96ff` |
| 116 | bright purple | `#8e65ff` | 117 | dark grey | `#3d3d3d` |
| 118 | grey | `#717171` | 119 | mint | `#dfffff` |
| 120 | red | `#9e0000` | 121 | dark red | `#350000` |
| 122 | green | `#18ce00` | 123 | dark green | `#044100` |
| 124 | yellow | `#b6ae00` | 125 | dark yellow | `#3d3100` |
| 126 | orange | `#b25d00` | 127 | dark orange | `#491400` |

Source: Novation Launchpad Mini [MK3] Programmer's Reference Manual (color palette, page 11) and Novation RGB Palette color values.
