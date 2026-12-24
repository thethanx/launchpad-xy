# Launch XY Instruction Manual

Launch XY turns a Launchpad Mini MK3 into a controller for the OP-XY. You can launch patterns, scenes and notes from the pads. Plug the Launchpad into the USB-C port on the OP-XY. The OP-XY runs the pad directly. You do not need a computer. Launch XY is on by default.

## 1. The five views

| View | How to open | Main use |
| --- | --- | --- |
| Pattern view | Press and release Session. | Launch, create, copy and delete patterns. Set pattern length, sends, volume and mute. |
| Performance page | Release Session while Pattern view is already open. | Play punch-in effects and tape keys, and preview sends. |
| Scene mode | Press Scene. | Select, save and delete scenes. |
| Keys mode | Press Keys. | Play notes and drums, use the top-corner arpeggiator and filter pages, pitch bend, drum velocity modifiers and loopview controls. |
| User settings mode | Press User. | Set root, scale, Brain, custom scale, quantization, pattern length and scene order. |

The active mode button is green. Session is amber while the Performance page is open. The other mode buttons are dim white.

## 2. Pattern view

Pattern view shows all 16 tracks and their patterns. The top four buttons of the right column show and set the length of the active pattern: tap one to arm the target, then tap the pulsing pad again to confirm it. The next three buttons open the sends and the mixer. The bottom button is the Shift pad.

### Track banks and pages

Each track holds up to 16 patterns. The pad shows 8 tracks at once and 8 patterns per page.

- Columns are the tracks in the current bank. Bank 1 is tracks 1 to 8. Bank 2 is tracks 9 to 16.
- Rows are the patterns on the current page. Page 1 is patterns 1 to 8. Page 2 is patterns 9 to 16.
- Press Right to select bank 2 (tracks 9 to 16). Press Left to select bank 1 (tracks 1 to 8).
- Press Up to select page 1. Press Down to select page 2.
- The active bank arrow and the active page arrow are green. The other arrows are dim white.

### Pad colours

| Colour | Meaning |
| --- | --- |
| Dark | The track does not hold this pattern, or it is a slot below the last pattern without Shift held. A press on a missing pattern does nothing. |
| Dim white | The pattern exists and is empty. It pulses while it plays. |
| Light blue | The pattern has notes (tracks 1 to 8, other track columns). |
| Purple | The pattern has notes (tracks 9 to 16, other track columns). |
| Pulsing light blue or purple | The pattern is queued or playing now. |
| Light blue-green (pulsing) | The playing pattern in the XY's selected track column. An empty pattern playing there pulses light blue-green. |
| Dim light blue-green | Another pattern with notes in the XY's selected track column. It pulses when queued. |
| Red | The track is muted. The whole column is red, including empty, missing and create pads. A queued or playing pad pulses red. |
| Red (with Shift held) | The next pattern pad only. Press it to create and launch the next pattern. |

### Launching a pattern

Press a pattern pad to launch that track's pattern. The launch uses the launch quantization setting, so it can start at once or wait for the next beat, bar or pattern end. See [Launch quantization](#launch-quantization) for the choices.

The XY screen does not change, and the transport does not stop. A launch also writes the current scene, so the change saves with the project. Pressing a playing pad does not mute it. The active pattern is the last pattern you launched on the pad, or the pattern that is playing on the XY's selected track.

### Adding a pattern

Hold the Shift pad. Only the next pattern pad turns red. Press it to create and launch the next pattern. The new pattern copies the last pattern, clears its notes, takes the new pattern length and raises the track's pattern count. Other slots below the last pattern stay dark and do nothing, with or without Shift held. No create pad shows when the track already holds 16 patterns.

### Cloning a pattern

Hold the pad of a used pattern, then press an empty pad in the same track. The empty pad can be an existing empty pattern or the red Shift next-pattern pad. The copy fills that slot without launching it. Release the held source pad to end the copy. A non-empty pad is not overwritten; it launches normally.

### Deleting patterns

Long press Session in Pattern view to open the Pattern delete view. Existing patterns with notes turn red, empty patterns turn amber and missing pads stay dark. Long press a pattern pad until it pulses, then release it to delete that pattern. Later patterns on the track shift down, and scene references are updated to match. Deleting the last pattern empties it instead of removing the slot. Releasing Session keeps the delete view open; press Session again or press another mode button to leave it.

### Changing pattern length

The top four buttons of the right column set the active pattern's length in two taps, so an accidental press does not change it. Tap Bar 1 to 4 once to arm the target: every other bar pad stays dark, and only the target bar pad pulses red. Hold the Shift pad while you tap Bar 1 to 4 to arm 5 to 8 bars instead; the target bar pad still pulses red. Tap the same pulsing pad again to confirm the length. Tap another bar pad to arm a different target, or release the pad without a second tap to keep the old length. Pressing a pattern pad while a target is armed launches that pattern normally and changes no length. The four buttons show the active pattern's length at all times: the playing bar pulses, and bars 5 to 8 show pink.

### Shift pad

The red bottom button of the right column is the Shift pad. Hold it while you press another button to use that button's other action. With Shift held at the first bar press, Bar 1 to 4 arm bars 5 to 8, and only the target bar pad pulses red. The Shift pad does nothing by itself and does not close an open fader page.

### Sends (FX I and FX II)

The fifth right-column button (light pink) opens the Send 1 (FX I) fader page, and the sixth button (light blue) opens the Send 2 (FX II) fader page. Press one to show its fader page on every track column at once. The button pulses in its colour while its fader page is active. In a send fader, the bottom pad is off and the top pad is 100%. The current level is light pink for FX I and light blue for FX II.

Release the button without changing a value to keep the page open. Tap the same button again, or tap another send or mixer button, to close or switch the page. If you change a value while you hold the button, release restores all previous values and the page does not stay open. Values you set on a kept-open page are saved and stay set.

### Mixer and mute

The seventh right-column button (amber) opens the mixer page and pulses amber while its page is active. Each track column becomes a volume fader with seven equal steps from near zero to maximum. The default volume is on the third row from the top. The bottom row toggles that track's mute: dim red when unmuted, bright red when muted. A tap on the mixer button does not change any mute.

A mute applies to the whole track. Its entire grid column turns red, including empty and missing pads. The mute stays on when the pattern changes. Only the mute pad changes it. The mixer page uses the same rule as the send pages: release without a change keeps it open, and changing a value while holding restores the previous values on release.

### Right column reference

| Button from top | Colour | What it does |
| --- | --- | --- |
| 1 to 4 | White / pink (target pulsing red) | Arm and confirm the active pattern's length: tap once to arm 1 to 4 bars (Shift held at that tap for 5 to 8 bars), then tap the pulsing pad again to confirm. |
| 5 | Light pink | FX I (Send 1) fader page. |
| 6 | Light blue | FX II (Send 2) fader page. |
| 7 | Amber | Mixer fader page. |
| 8 (bottom) | Red | Shift pad. |

## 3. Scene mode

Scene mode gives you 64 scenes, one per grid pad. Press Scene to enter it. The Scene button is green while Scene mode is active.

### Selecting and launching scenes

Each pad is one scene: scene 1 to scene 64. Press a pad to select that scene on the XY. The launch uses the scene launch quantization setting, so it can start at once or wait for the next beat, bar or pattern end.

The current used scene is green. Other used scenes are purple. Unused scenes are dark. A queued scene pulses: green when it is the current scene, purple otherwise. The right column and the arrows are dark in Scene mode.

### Saving (adding) a scene

Hold Scene and tap an empty scene pad to save the active scene there. Hold Scene and tap Session to save the active scene to the next empty scene. Release Scene after a save to return to Pattern view. A scene stays dark until you save something to it.

### Deleting a scene

Long press Scene while Scene mode is already open to enter the Scene delete view. Every written scene pad turns red and pulses. Tap a scene pad to delete that scene. Press Scene again to return to normal Scene mode; another mode button also leaves the delete view.

### Scene order

The scene order setting chooses the layout. Descending is the default: scene 1 is the top-left pad and scene 64 is the bottom-right pad. Ascending starts scene 1 at the bottom-left pad and runs up to scene 64 at the top-right. Change it in User settings mode with the scene order pad.

## 4. Performance page

The Performance page is a live performance view. Release Session while Pattern view is already open to open it. Release Session again, or press any other mode button, to leave. The Session button is amber while the page is open.

### Punch-in effects

The bottom three rows hold 24 punch-in effects on the punch-in FX track. The bottom-left 4x3 square holds the 12 percussion (drum) effects in red. The bottom-right 4x3 square holds the 12 melodic (instrument) effects in amber. Hold a pad to run its effect and release it to stop. You can hold several pads at once to combine effects. A held pad pulses; it turns white while its effect sounds.

### Tape keys

The three rows above the effects hold 24 chromatic keys for the tape track (track 14, MIDI notes 53 to 76). The bottom-left pad is the lowest note, and the notes rise left to right and upward row by row. The keys are purple, pulse while held and turn white while sounding.

### Send previews

The top two rows preview the FX I and FX II sends for tracks 1 to 8. Each column is one track, from track 1 on the left to track 8 on the right. The lower row sets both sends to 40% (green). The top row sets both sends to 80% (light blue). The preview changes the live sends while you hold the pad. When you release it, the previous values come back. The right column is dark.

## 5. Keys mode

Keys mode plays notes and drums on the XY's active track. Press Keys to enter it.

### Active track and right column

Keys mode follows the active track of the XY, tracks 1 to 16. Select the active track on the XY; the Keys view changes to that track. The right column does not select a track.

The right column keeps its Pattern view controls for the active track:

- The top four buttons show and set the active track's current pattern length: tap Bar 1 to 4 once to arm 1 to 4 bars (or hold Shift at that tap for 5 to 8 bars), then tap the pulsing pad again to confirm.
- Send 1 (FX I, light pink), Send 2 (FX II, light blue) and Mixer (amber) switch column 8 to that fader view for the active track. Tap the same button again to close the view, or tap another button to switch. The active send or mixer button pulses in its colour.
- Hold Send 1, Send 2 or Mixer and press column 8 pads to change the live value only. Release the button to restore the live value and the previous column 8 view.
- The bottom red button is the Shift pad. Hold it for alternate functions, including the next-pattern create pad in column 8 pattern views and Shift + Left/Right to change column 8 views.

In Expanded view and loopview Keys, column 8 is not a fader view. Send 1, Send 2 and Mixer are dark and do nothing there. The bar buttons and Shift pad still work.

### Keys page (instrument track)

On an instrument track, Keys mode always starts on the keys page. The keys page gives you a 6x6 note grid plus the pads around it.

#### Note grid

The bottom-left 6 columns and bottom 6 rows form a note grid. The bottom-left pad is the root note. Each pad to the right is the next scale step, and each row up starts 3 scale steps above the row below. With the chromatic scale, one pad right is one semitone. The root pad is light blue and other notes are white. With the chromatic scale, notes outside the Brain scale are off. A note that is playing turns green; a note that is playing while recording turns red. Notes outside MIDI 0 to 127 are dark.

Press a pad to play its note on the active XY track, and release it to release the note. Notes use the XY's normal live note path, so they sound on the active track and record when that track is armed. If two held pads play the same note, the note plays until you release the last one.

#### Top-corner pages

The top corner has two pages in row 1 and row 2 of columns 1 to 7. Press Left or Right to switch the page. The pages wrap in this order: arpeggiator controls (default) and filter controls. There are no top-left pattern bar controls. Hold Shift and press Left or Right to change the column 8 view instead. Changing the XY active track, switching between the keys page and expanded view, or leaving Keys mode returns the top corner to the arpeggiator page.

The Left and Right arrows show the current top-corner page colour: purple for arpeggiator controls and light blue for filter controls.

#### Clear pads

Column 7 rows 5 and 6 hold the dim amber Clear notes and Clear parameters pads. The red Undo pad sits above them at row 4. The pitch bend or drum velocity pads are at rows 7 and 8. They are always active on the keys page and on the drum page, on either top-corner page. Hold a pad for 0.4 seconds; it starts to pulse when the action is armed. Release it, then press the same pad again to clear. Press the other Clear pad instead to cancel the armed action. A short press does nothing.

- **Clear notes** removes every note from the active track's current pattern. Parameter locks stay.
- **Clear parameters** zeroes the pattern's step locks, lock masks, union mask, slide and lock-derived automation lists. Notes stay.

Both actions mark the project changed.

The red Undo pad at column 7 row 4 is bright red when an undo is available and dim red when it is not. Long press it for 0.4 seconds until it pulses, then release to undo the last recorded playing. A press or hold when the pad is dim does nothing.

#### Arpeggiator page

The default top-corner page is a 2x4 arpeggiator grid in columns 1 to 4. The arpeggiator controls act on the active XY track.

- Column 1 row 1: arpeggiator toggle. It is dim white when off and purple when on. Turning it on selects the arpeggio player for the track and starts it; turning it off stops the sounding notes first.
- Column 1 row 2: Hold. It is purple when Hold is on and dim white when Hold is off or the arpeggiator is off. Press it while the arpeggiator is on to toggle Hold.
- Column 2 rows 1 and 2: rate up and rate down.
- Column 3 rows 1 and 2: type up and type down.
- Column 4 rows 1 and 2: range up and range down.

While the arpeggiator is on, the option pads are purple and cycle their settings with wrap. While it is off, the option pads and Hold are dim white, and only the toggle has an effect.

#### Filter page

Press Right once from the arpeggiator page to show the filter page; press Right again or press Left to return. Row 1 uses all seven pads of columns 1 to 7:

- Column 1: filter on/off. It is green when the filter is on and dim white when it is off.
- Column 2: filter type left. Column 3: filter type right. These step through the five filters with wrap and publish the new type. The type pads are light blue while the filter is on and dim white while it is off.
- Column 4: Frequency. Column 5: Resonance. Column 6: Envelope. Column 7: Key. These choose the target of the row 2 fader. The selected target uses its colour (cutoff amber, resonance pink, envelope green, key light blue); the other targets are dim white.

Row 2 columns 1 to 7 are a seven-pad horizontal fader for the selected target. The left pad is the minimum and the right pad is the maximum, in seven linear steps. The current level uses the target colour, pads to its left are dim white and pads to its right are dark. The fader writes stored values for cutoff (Frequency), resonance, envelope or key to the active track. Column 8 is not part of the filter page; it keeps the active column 8 view.

#### Pitch bend and drum velocity

The bottom two pads of column 7 bend an instrument track up and down. The pad at row 7 bends up and the bottom pad at row 8 bends down. Both pads are green and pulse while held. The bend moves at 600 cents per second up to 200 cents up or down, then returns to centre when you release the pad. Changing the XY active track stops the old track's bend at once.

On a drum track these two green pads are velocity modifiers instead. A drum hit normally sends velocity 96. Hold the upper pad (row 7) to add 48 (127 at the default), or hold the lower pad (row 8) to subtract 48 (48 at the default). The result is clamped to 1 to 127. Hold both pads for the normal velocity. The column 8 velocity view sets the drum hit level separately from the Keys default of 127; its default drum row is row 5 (96).

#### Column 8

All eight pads of column 8 show the selected column 8 view. The default view is pattern launch. Hold Shift and press Left or Right to change the view. Tapping Send 1, Send 2 or Mixer in the right column selects that fader view for the active track. See [Column 8 views](#column-8-views) below.

### Expanded view

Press Keys a second time while Keys mode is already open to switch to expanded view. Expanded view hides the pads around the grid and shows only the 8x8 note grid. Press Keys again to return to the keys page. Leaving Keys mode resets the toggle, so the next press of Keys starts on the keys page again. Changing to another instrument track also returns to the keys page. Left and Right do nothing in expanded view; they change neither the top-corner page nor column 8. Send 1, Send 2 and Mixer in the right column are dark and do nothing in expanded view. A drum track always keeps its drum layout.

### Drum track

When the active track is a drum track, Keys mode shows a drum layout instead of the note grid.

- The bottom-left 6x4 box holds 24 light-blue drum pads (MIDI notes 53 to 76). Press a pad to play its drum sound. A drum pad with no sample stays dark and silent. A pad flashes white while its sound plays.
- The top corner uses the same arpeggiator and filter pages as the keys page. Left and Right switch the page and show the page colour. The dim amber Clear notes and Clear parameters pads are in column 7 rows 5 and 6 on the drum page too, with the red Undo pad above them at row 4.
- The bottom two pads of column 7 are the green velocity modifiers: hold the upper pad to raise a drum hit by 48, or the lower pad to lower it by 48. Hold both for the normal velocity of 96.
- To mute a drum, hold the Shift pad and tap the drum pad. The pad turns red and live hits are blocked. Hold Shift and tap the muted pad again to unmute it. Muting sets that drum note's pad level to muted (-30 dB); unmuting restores the saved level, or 0 dB after a project reload. The sample volume does not change.
- Column 8 shows the selected column 8 view (pattern launch by default). Hold Shift and press Left or Right to change the view.

### Loopview track

When the active track uses the `loopview` machine, Keys mode shows a control layout instead of the note grid. Send 1, Send 2 and Mixer in the right column are dark and do nothing here; the bar buttons and Shift pad still work.

- Columns 7 and 8 are the FX I (light pink) and FX II (light blue) send faders for that track.
- Columns 5 and 6 are the filter cutoff (amber) and resonance (pink) faders.
- Each fader uses all eight rows. Press a row to set that level. The current level is bright, rows below it are dim white and rows above it are dark.
- The top row of columns 1 to 4 holds the filter controls. The top-left pad turns the filter on and off (green when on, dim white when off). The other five pads choose the filter: SVF, ladder and z lowpass on the top row; z hipass and dynamic on the row below. The chosen filter is light blue and the others are dim white.
- The bottom row of columns 1 to 4 mutes and unmutes loops 1 to 4. A muted loop is bright red, an unmuted loop is dim red and an empty slot is dark.
- All other pads on the left side are dark and do nothing.

Change the XY active track or leave Keys mode to return to the normal Keys view.

### Column 8 views

On the keys page and the drum page, hold Shift and press Left or Right to cycle the column 8 views. Without Shift, Left and Right change the top-corner page. The view order is:

1. Pattern launch (default): patterns 1 to 8, then patterns 9 to 16 when the track has notes there
2. Velocity
3. Track volume
4. FX I send volume
5. FX II send volume

The Left and Right arrows show the current top-corner page colour: purple for arpeggiator and light blue for filter. Changing the XY active track, switching between keys page and expanded view, or leaving Keys mode returns column 8 to pattern launch and the top corner to the arpeggiator page.

- **Velocity:** rows 0 to 7 give velocities 16, 32, 48, 64, 80, 96, 112 and 127. On an instrument track the default is the top row (127). A drum track has its own level, defaulting to row 5 (96), so the velocity modifiers can raise and lower it. The current level is light blue-green, rows below are dim white and rows above are dark.
- **Volume:** rows 1 to 7 set the track volume. The current level is light blue, rows below are dim white and rows above are dark. The bottom pad toggles the track mute: dim red when unmuted, bright red when muted.
- **FX I and FX II:** rows 1 to 8 set the track's send level, from off on the bottom row to 100% on the top row. The current level is light pink for FX I and light blue for FX II; rows below are dim white.
- **Patterns 1 to 8 and patterns 9 to 16:** the top pad is the first pattern of the page and the bottom pad is the eighth. The pads use Pattern view colours: light blue for a pattern with notes, pulsing while queued or playing; dim white for an existing empty pattern, pulsing while it plays; red only on the next pattern pad while Shift is held; dark for missing pads. Press a pad with an existing pattern to launch it. Hold Shift and press the red next-pattern pad to create and launch the next pattern; without Shift, the next slot and later pads stay dark and do nothing. Patterns 9 to 16 only appears when the track has notes there.

### Octave

Press Up and Down to shift the active track by one octave (12 semitones) for each press. Each track keeps its own octave when you change tracks. Track 3 starts one octave down; the other tracks start at the normal octave. The octave range is 4 octaves down to 6 octaves up from the normal octave. Notes that fall outside MIDI 0 to 127 turn dark.

## 6. User settings mode

Press User to open the settings grid. In this mode the top two rows are root keys, the third row is the scale list and the sixth row holds the rest of the settings.

### Settings grid

| Row | Pads |
| --- | --- |
| 1 (top) | Black keys: C# above C (column 1), D# above D (column 2), F# above F (column 4), G# above G (column 5), A# above A (column 6). Brain is at column 8. Other pads are dark. |
| 2 | White keys C D E F G A B in columns 1 to 7. Custom is at column 8, below Brain. |
| 3 | Scales: chromatic, major, dorian, phrygian, lydian, mixolydian, minor, locrian in columns 1 to 8. |
| 4 and 5 | Dark. |
| 6 | Launch quantization (column 1), new pattern length (column 2), scene launch quantization (column 4), scene order (column 5). Other pads are dark. |
| 7 and 8 | Dark. |

### Root and scale

Press a white or black key to set the root note. Press a scale pad to set the scale. Both choices turn Brain off. The scale list is chromatic, major, minor, dorian, phrygian, lydian, mixolydian, locrian and custom. Keys outside the chosen key and scale are dimmed on the root keyboard, so you can see which notes belong to the scale. The selected root key and scale pad are green.

Root and scale save per project when the build includes `pattern_cc`. They also save as the config defaults, so a project without that saved section uses the defaults. The default is root C with the chromatic scale.

### Brain

Press Brain to follow the XY Brain track. Brain replaces both root and scale with the Brain's current song key and mode, so Keys mode plays the same notes as the Brain. While Brain is on, the root and scale pads are not selected. If the Brain scale is not available, the saved root note is kept and only the root pads light up. Pressing a root key or scale pad turns Brain off.

### Custom scale

The custom pad sits below Brain. Press it to select the custom scale. If Brain was on, it copies the Brain's last known key and note mask. Hold the custom pad to edit the scale: the 12-note keyboard turns white and pulses, the root stays green, notes in the scale pulse white and notes turned off show dim red. While holding, press a note pad to turn that note off or on. The root note cannot be turned off. Release the custom pad to end the edit. By default all 12 notes are on.

### Launch quantization

Press the launch quantization pad to cycle through the choices: off, 1/32 (default), 1/16, 1/8, 1/4, 1/2, 1 bar and pattern. `off` starts every pattern launch at once. Note divisions wait for the next point of that division. `pattern` waits for the track's current pattern to end. A launch pressed while stopped starts at once. The current choice is green.

### Scene launch quantization

Press the scene launch quantization pad to cycle through the same choices: off, 1/32 (default), 1/16, 1/8, 1/4, 1/2, 1 bar and pattern. Scene launches use this setting. The current choice is green.

### New pattern length

Press the new pattern length pad to cycle from 1 to 8 bars (default 1 bar). The Shift next-pattern pad in Pattern view makes new patterns at this length.

### Scene order

Press the scene order pad to switch between scenes descending and scenes ascending. Descending puts scene 1 at the top-left; ascending puts scene 1 at the bottom-left. The pad is purple for descending and light blue for ascending.

### Popups and saving

Each setting shows a short popup on the XY screen for about 2 seconds, such as `root note: C`, `scale: dorian`, `launch quantization: 1/8` or `scenes: ascending`. Quick presses apply in order. Leaving settings mode clears actions that are still waiting to apply.

All settings save in `user/launchpad.cfg` on the XY. Key and scale also save per project in the project companion (`open-xy.launchpad`) when the build includes `pattern_cc`. A project without that section uses the saved defaults in `launchpad.cfg`, and changing key or scale in User settings updates those defaults. Launch XY has no on/off pad key; its enable setting is on by default and is reserved for the COM menu.

## 7. Limits and notes

- Keys mode follows the XY's active track, tracks 1 to 16. The right column does not select a track.
- While Launch XY is on, it takes any MIDI input on channel 1 that sends a grid note (MIDI 11 to 88) or a top-button control change (CC 91 to 98). This includes input from another controller, not only the Launchpad.
- With Launch XY off, MIDI behaves as stock, except User (CC 98) still opens settings mode.
- Launch XY settings are in the Launchpad's User button, not in the XY's COM or System menus.

## 8. Quick reference

| Goal | Action |
| --- | --- |
| Launch a pattern | Pattern view: press the pattern pad. |
| Create a pattern | Pattern view: hold Shift, then press the red next-pattern pad below the track's last pattern. |
| Copy a pattern | Pattern view: hold a used pattern pad, then press an empty pad or the red Shift next-pattern pad in the same track. |
| Delete a pattern | Long press Session, then long press the pattern pad until it pulses and release. |
| Set pattern length | Pattern view: press Bar 1 to 4. With Shift held, press Bar 1 to 4 for 5 to 8 bars. |
| Open sends or mixer | Pattern view right column: FX I (light pink), FX II (light blue) or mixer (amber). |
| Save a scene | Hold Scene and tap an empty scene pad, or tap Session to use the next empty scene. |
| Delete a scene | In Scene mode: long press Scene, then tap the scene pad. |
| Open Performance page | Release Session while Pattern view is open. |
| Open the active track fader in Keys mode | Keys mode: press Send 1, Send 2 or Mixer in the right column. Column 8 shows that fader for the active track. |
| Switch keys page and expanded view | In Keys mode: press Keys again. |
| Change Keys octave | In Keys mode: press Up or Down. |
| Change top-corner page | Keys page or drum page: press Left or Right. |
| Change column 8 view | Keys page or drum page: hold Shift and press Left or Right. |
| Play pitch bend | Keys page on an instrument track: hold the bottom two pads of column 7 (down and up). |
| Change drum hit velocity | Drum page: hold column 7 row 7 to add 48 (default hit 96 becomes 127), or row 8 to subtract 48 (becomes 48), while you play a drum pad. |
| Turn the arpeggiator on or off | Arpeggiator page: press column 1 row 1. |
| Toggle arpeggiator Hold | Arpeggiator page: press column 1 row 2. |
| Change arpeggiator rate, type or range | Arpeggiator page: press column 2 (rate), column 3 (type) or column 4 (range), row 1 up or row 2 down. |
| Change the filter | Filter page: press column 1 (on/off), column 2 (type left) or column 3 (type right). |
| Change a filter value | Filter page: press column 4 (Frequency), column 5 (Resonance), column 6 (Envelope) or column 7 (Key), then press a pad in row 2 columns 1 to 7. |
| Clear notes or parameters | Keys page or Drum Keys: hold column 7 row 5 (notes) or row 6 (parameters) for 0.4 s until it pulses, then press the same pad again to clear or the other Clear pad to cancel. |
| Undo the last recorded playing | Keys page or Drum Keys: long press the red Undo pad at column 7 row 4 for 0.4 s until it pulses, then release. It is bright red when undo is available and dim red when it is not. |
| Set pattern length in Keys mode | Right column of Keys mode or Pattern view: tap Bar 1 to 4 once to arm (hold Shift at that tap for 5 to 8 bars), then tap the pulsing pad again to confirm. |
| Mute a drum note | Drum page: hold the Shift pad and tap a drum pad. Hold Shift and tap the muted pad again to unmute it. |
| Set root and scale | User settings: press a piano key and a scale pad. |
| Use Brain | User settings: press Brain. |
| Edit the custom scale | User settings: hold the custom pad and press note pads to turn notes off or on. |
| Change scene order | User settings: press the scene order pad (row 6, column 5). |
