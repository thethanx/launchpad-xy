# Launch XY — Quick Guide

> Draft for the current feature set. Last updated: 2026-12-24.
> Feature names are subject to change. See [Naming choices](#naming-choices) at the end.

![Launch XY banner](guide-assets/00-cover.png)

## What Launch XY does

Launch XY turns a Launchpad Mini MK3 into a hardware MIDI controller for the
OP-XY. Plug the Launchpad into the OP-XY USB-C port. No computer is needed.

Use it to launch patterns, choose scenes, play Keys, run punch-in FX, change
sends and track volume, and set performance options on the pads. The Launchpad
sends MIDI notes and control changes; Launch XY maps them to OP-XY actions.

## Controller areas

![Launch XY controller map](guide-assets/01-controller-map.png)

| Area | Where it is | Main use |
| --- | --- | --- |
| **Top row** | 8 buttons above the grid: Up, Down, Left, Right, Session, Scene, Keys, User | Choose the mode and change page, track bank, octave, top-corner page or grid column 8 view |
| **Grid** | 8 × 8 pads | Notes, patterns, scenes or settings, depending on the mode |
| **Grid column 8** | Rightmost pad column of the grid | Shows the active column 8 view in Drum Keys and Keys page; its dedicated fader side stays active on the filter page |
| **Right button column** | 8 buttons beside the grid | Bars, sends, mixer and Shift pad in Pattern view and Keys mode. In Keys mode, sends and mixer open grid column 8 for the active track |

**Columns** run 1 to 8 from left to right. **Rows** run 1 to 8 from top to bottom.

## Modes at a glance

| Mode | Open it | Main use |
| --- | --- | --- |
| **Pattern view** | Press Session | Launch, create and copy patterns |
| **Performance page** | Press and release Session while in Pattern view | Punch-in FX, tape keys and send previews |
| **Scene mode** | Press Scene | Select, save and delete scenes |
| **Keys mode** | Press Keys | Play notes, drum pads, loopview controls and column 8 views |
| **User settings mode** | Press User | Set root, scale, Brain, custom scale, quantization, lengths and scene order |

The active mode button is green. The Session button is amber in the
Performance page.

### Top buttons and arrows

| Button / arrow | Action |
| --- | --- |
| **Up / Down arrows** | Pattern view: select page 1 (patterns 1–8) or page 2 (patterns 9–16). Keys mode: move the active track's octave up or down. Other modes: no action |
| **Left / Right arrows** | Pattern view: select track bank 1 (tracks 1–8) or bank 2 (tracks 9–16). Drum Keys and Keys page: switch the top-corner pages (arpeggiator, filter) and show the page colour. Shift + Left / Right cycles the column 8 views. Expanded view, Loopview Keys, Scene mode and User settings mode: no action |
| **Session** | Select Pattern view on release. In Pattern view, press and release again to open the Performance page. Hold 0.4 s in Pattern view to open the Pattern delete view |
| **Scene** | Select Scene mode. Hold Scene while tapping a pad or Session to save the active scene. Hold 0.4 s in Scene mode to open the Scene delete view |
| **Keys** | Select Keys mode. On an instrument track, press Keys a second time while in Keys mode to switch from the Keys page to Expanded view |
| **User** | Select User settings mode |

In User settings mode, Session, Scene, Keys and User still change mode. The
arrows and right button column do nothing there.

## Pattern view

![Pattern view](guide-assets/02-pattern-view.png)

- Columns are the tracks in the current track bank. Rows are the patterns on
  the current page.
- Press a pattern pad to launch that track's pattern.
- Hold the **Shift pad**. Only the next pattern pad turns red. Press it to copy
  the last pattern, clear its notes, set the new pattern length and launch it.
  Other pads below the last pattern stay dark and inert.
- Hold a used pattern pad, then press an empty pad or the red Shift
  next-pattern pad to copy the pattern without launching it. Release the held
  pad to end the copy.
- The bottom button of the right button column is the **Shift pad**. Hold it
  while pressing another control to use its alternate function.
- A muted track turns its whole grid column red. The mute stays when the
  pattern changes.
- The XY's selected track column is highlighted: its playing pattern is light
  blue-green (33, pulsing) and its other patterns with notes are dim light
  blue-green (35). Existing empty patterns are dim white and pulse when they
  play (light blue-green on the selected track). Missing patterns are dark;
  only the next pattern pad is red, and only while Shift is held.
- The active pattern is the last pattern you launch on the pad, or the current
  pattern of the selected track. Selecting another track on the XY switches the
  active pattern to that track's current pattern. The bar buttons show its
  length: tap a bar button to arm a target, then tap the pulsing pad again to
  confirm it.

### Pattern view right button column

| Button | Name | Action |
| --- | --- | --- |
| 1–4 | **Bar buttons** | Show the active pattern's length and set it in two taps: tap once to arm 1–4 bars (hold the **Shift pad** at that tap for 5–8 bars), then tap the pulsing pad again to confirm |
| 5 | **Send 1 button (FX I)** | Show the Send 1 fader page. Press again to latch or close it. Pulses light pink while its fader is active |
| 6 | **Send 2 button (FX II)** | Show the Send 2 fader page. Press again to latch or close it. Pulses light blue while its fader is active |
| 7 | **Mixer button** | Show the Mixer page for track volume and mute. Pulses amber while its fader is active |
| 8 | **Shift pad** | Hold while pressing another control for its alternate function. Shift pad + Bar 1–4 arms 5–8 bars |

The top four bar buttons always show the active pattern's length: bars 1 to 4
are white, and when bars 5 to 8 play the bar pads show pink. The playing bar
pulses, and bars past the length are dark. Tap a bar once to arm the target: every other bar pad stays dark, and only the
target pad pulses red. Shift + Bar 1–4 arms 5–8 bars the same way. Tap the same pad again to confirm; tap another bar pad to
replace the armed target. Release changes no length, and pressing a pattern pad
while a target is armed launches it normally without changing its length.

### Fader pages

![Pattern view fader pages](guide-assets/03-fader-pages.png)

Send 1, Send 2 and Mixer use the grid as a temporary fader page:

- **Send fader page:** each column is a track. Rows set the send level: bottom
  row is off, top row is 100%.
- **Mixer page:** each column is a track. Rows 1 to 7 set track volume in equal
  steps. The bottom pad toggles that track's mute. Dim red means unmuted; red
  means muted.
- Press a Send or Mixer button to show its fader page. Release without
  changing a value to keep the page open (latch it). If you change a value
  while holding the button, release restores the old values.
- With a page latched, values you set are saved and stay after the page closes.
- The active Send or Mixer button pulses in its colour while its page is open.
- Tap the same button again or tap another Send or Mixer button to close or
  switch the page.

### Pattern delete view

Hold Session for 0.4 s in Pattern view. The grid shows patterns you can delete.
Hold a pattern pad for 0.4 s and release it to delete that pattern. Press
Session again, or another mode button, to leave. See [Delete views](#delete-views).

## Scene mode

![Scene mode](guide-assets/05-scene-mode.png)

- All 64 pads are scenes 1 to 64. Press a pad to select its scene.
- Green is the current used scene. Purple is another used scene. Dark is an
  unused scene. A queued scene pad pulses like a queued pattern: green when
  current, purple otherwise.
- **Save the active scene:** hold Scene and tap an empty scene pad. Or hold
  Scene and tap Session to save to the next empty scene slot.
- Releasing Scene after a save returns to Pattern view.
- **Scene order:** descending is the default (scene 1 top-left). Ascending
  starts scene 1 at bottom-left. Change it in User settings mode.
- **Scene delete view:** hold Scene for 0.4 s while in Scene mode. Written
  scene pads turn red and pulse. Tap a scene pad to delete it. Press Scene again,
  or another mode button, to leave.

## Delete views

![Delete views](guide-assets/04-delete-views.png)

- **Pattern delete view:** hold Session 0.4 s in Pattern view. Red pads have
  notes, amber pads are existing empty patterns, and dark pads are missing or
  create slots. Hold a pattern pad for 0.4 s and release it to delete that
  pattern.
- **Scene delete view:** hold Scene 0.4 s in Scene mode. Written scenes are red
  and pulsing; unused scenes are dark. Tap a scene pad to delete that scene.
- Press the same mode button again, or another mode button, to leave.

## Performance page

![Performance page](guide-assets/06-performance-page.png)

Open the Performance page by pressing and releasing Session while in Pattern
view. Press and release Session again, or press another mode button, to leave.

- **Bottom three rows: 24 punch-in FX.** Bottom-left 4 × 3 is 12 Percussion FX
  (red). Bottom-right 4 × 3 is 12 Melodic FX (amber). Hold a pad to run its
  effect; several held pads combine.
- **Next three rows up: 24 tape keys** for the tape track (purple). The lowest
  note is bottom-left. Pads rise left to right, then up. They pulse while held
  and turn white while sounding.
- **Top two rows: send preview pads.** Each column is one track, tracks 1 to 8.
  The lower row previews both sends at 40% (green). The top row previews both
  sends at 80% (light blue). Release restores the previous values.

## Keys mode

Keys mode plays notes on the XY's active track, tracks 1 to 16. Select the
active track on the XY; Keys mode follows it. The right button column does not
select a track.

The right button column keeps its Pattern view controls for the active track:
- **Top four buttons:** show the active track's current pattern length and set
  it in two taps: tap once to arm 1–4 bars (hold Shift at that tap for 5–8 bars),
  then tap the pulsing pad again to confirm.
- **Send 1 (FX I), Send 2 (FX II) and Mixer:** switch grid column 8 to that
  fader view for the active track. Tap again to close it, or tap another button
  to switch. The active button pulses in its colour. Hold the button and press
  column 8 pads to change the live value only; release restores it and the
  previous column 8 view.
- **Shift pad:** hold it to arm bars 5–8, or to show and use the next-pattern
  create pad in column 8 pattern views.

Send 1, Send 2 and Mixer are dark and do nothing in Expanded view and Loopview
Keys, because column 8 has no fader view there. The bar buttons and Shift pad
still work.

Use **Up / Down** to move the active track's octave by one octave per press.
Each track keeps its own octave. Track 3 starts one octave down; the other
tracks start at the normal octave.

On an instrument track, Keys mode has two layouts:

- **Keys page** (always the starting layout): a 6 × 6 note grid with extra controls.
- **Expanded view:** hides the other controls and shows just the 8 × 8 note grid.
  Send 1, Send 2 and Mixer in the right column are dark and do nothing.

Keys mode always starts on the Keys page on an instrument track. Press Keys a
second time while already in Keys mode to switch to Expanded view; press Keys
again to return. Leaving Keys mode resets the switch, so the next Keys press
starts on the Keys page again. Changing to another instrument track also returns
to the Keys page. A drum track always uses **Drum Keys**; a loopview track uses
**Loopview Keys**.

### Expanded view

![Keys mode: Expanded view](guide-assets/07-keys-full.png)

- The bottom-left pad is the root; pads move to the right and up in the grid.
- Light blue is the root. White is another scale note. Green is a note that is
  playing now; while recording is active (armed or Record held), playing notes
  turn red. Dark is out of the scale or outside MIDI range.
- Press a pad to play its note. Release it to release the note.
- With scale `chromatic`, notes in the XY Brain's current scale are bright
  white; other notes are dark.
- Expanded view ignores Left / Right. Use User settings mode to choose the scale,
  root and Brain.

### Keys page

![Keys mode: Keys page](guide-assets/08-keys-hybrid.png)

Keys page is always the starting layout for instrument tracks. Use Keys again
in Keys mode to switch to Expanded view.

- **Top-corner pages, rows 1–2 columns 1–7:** Left / Right switch
  **Arpeggiator** (default) and **Filter**. The arrows show the page colour:
  purple and light blue. There are no top-left pattern bar pads.
- **Undo, column 7 row 4:** red **Undo** pad above the Clear pads. Bright red
  when undo is available, dim red when it is not. Hold 0.4 s until it pulses,
  then release to undo the last recorded playing.
- **Column 7, rows 5–6:** dim amber **Clear notes** and **Clear parameters** pads,
  next to the pitch bend pads at rows 7–8. They work on both top-corner pages
  and on the drum page. Hold one for 0.4 s until it pulses, then release. Press
  the same pad again to clear; press the other Clear pad to cancel. Clear notes
  removes the pattern notes and keeps locks; Clear parameters zeroes step locks,
  masks, union mask, slide and lock-derived automation lists and keeps notes.
- **Arpeggiator page:** a 2 × 4 grid in columns 1–4 for the active XY track.
  Column 1 row 1 is the toggle (purple when on, dim white when off); column 1
  row 2 is Hold. Column 2 rows 1–2 are rate up/down, column 3 rows 1–2 are
  type up/down and column 4 rows 1–2 are range up/down. Option pads are
  purple while the arpeggiator is on and dim white while it is off; presses do
  nothing while it is off except the toggle.
- **Filter page:** row 1 columns 1–7 are On/off (green on, dim white off), type
  left, type right, Frequency, Resonance, Envelope and Key. The selected target
  uses its colour (cutoff amber, resonance pink, envelope green, key light
  blue). Row 2 columns 1–7 are a seven-pad horizontal fader for the selected
  target; its current level uses the target colour, pads to its left are dim
  white and pads to its right are dark. Column 8 keeps the active column 8 view.
- **Bottom-left 6 × 6 pads:** the note grid, with the same root, scale and
  octave as Expanded view.
- **Column 7, rows 7–8:** pitch bend up (row 7) and down (row 8) on an
  instrument track. Both pads are green and pulse while held. On a drum track
  these are the green velocity modifiers.
- **Grid column 8:** the active column 8 view (pattern launch by default).
  Shift + Left / Right cycles the views. See [Column 8 views](#column-8-views).

### Drum Keys

![Keys mode: Drum Keys](guide-assets/09-keys-drum.png)

Drum Keys is used when the active track is a drum track.

- **Top-corner pages:** the same Arpeggiator and Filter pages as Keys page.
  Left / Right switch the page and show the page colour. The dim amber Clear notes /
  Clear parameters pads are in column 7 rows 5–6 on the drum page too, with the
  red Undo pad at row 4; hold 0.4 s until a Clear pad pulses, then release;
  press the same pad again to clear or the other Clear pad to cancel.
- **Bottom-left 6 × 4 pads:** 24 drum pads, light blue (rows 5–8). A pad
  without a sample stays dark and silent. A drum pad turns white while its
  note plays. Rows 3–4 of columns 1–6 are dark.
- **Velocity modifiers:** column 7 rows 7–8. A drum hit normally sends velocity
  96. Hold the upper green pad (row 7) while you press a drum pad to add 48
  (127 at the default), or the lower green pad (row 8) to subtract 48 (48 at
  the default). The result is clamped to 1 to 127; hold both for the normal
  velocity. The column 8 velocity view sets the drum level separately, from
  row 0 (16) to row 7 (127), defaulting to row 5 (96).
- **Drum mute:** hold the Shift pad and tap a drum pad to mute it (pad level
  set to muted -30 dB and live hits blocked; the pad turns red). Hold Shift and
  tap the muted pad again to restore the saved level, or 0 dB after a project
  reload.
- **Grid column 8:** the active column 8 view (pattern launch by default).
  Shift + Left / Right cycles the views. See [Column 8 views](#column-8-views).

### Loopview Keys

![Keys mode: Loopview Keys](guide-assets/10-keys-loopview.png)

Send 1, Send 2 and Mixer in the right column are dark and do nothing in
Loopview Keys; the bar buttons and Shift pad still work.

When the Keys track's machine is loopview, Keys mode shows a control layout
instead of the note grid.

- **Grid columns 1–4, top two rows:** the filter on/off pad (top-left) and five
  filter choices: SVF, ladder, z lowpass, z hipass and dynamic. Selecting a
  filter does not turn the filter on or off.
- **Grid columns 1–4, bottom row:** loop 1 to 4 mute/unmute. Red is muted, dim
  red is an existing unmuted loop, and dark means there is no loop.
- **Grid columns 5 and 6:** cutoff (amber) and resonance (pink) faders.
- **Grid columns 7 and 8:** Send 1 (FX I, light pink) and Send 2 (FX II, light blue)
  faders.
- Each fader uses all eight rows. Press a row to set that level. The current
  level row is the role color; lower rows are dim white and higher rows are
  dark. The other left-side pads are dark.
- Change track or leave Keys mode to return to the normal Keys grid.

### Column 8 views

![Grid column 8 views](guide-assets/11-column8-views.png)

In **Drum Keys** and **Keys page**, Shift + Left / Right cycles what grid
column 8 does. Without Shift, Left / Right switch the top-corner page
(arpeggiator, filter); the arrows show that page's colour. Tapping Send 1,
Send 2 or Mixer selects that column 8 view and makes that button pulse in its
colour. The column 8 views wrap in this order:

1. **Pattern launch** — default. **Patterns 1–8** first (top pad pattern 1,
   bottom pad pattern 8), then **Patterns 9–16** (top pad pattern 9, bottom
   pad pattern 16) when the track has notes there. Press an existing pattern
   pad to launch it. Hold Shift to make the next pattern pad red; press it to
   create and launch the next pattern.
2. **Velocity** — rows 0 to 7 give 16, 32, 48, 64, 80, 96, 112 and 127. Keys
   tracks default to row 7 (127); drum tracks have their own level, defaulting
   to row 5 (96). Current level is light blue-green.
3. **General volume** — rows 1 to 7 set the track volume; the bottom pad
   toggles track mute. Current level is light blue.
4. **Send 1 volume** — rows set the stored FX I send level. Current level is
   light pink.
5. **Send 2 volume** — rows set the stored FX II send level. Current level is
   light blue.

The keys and drum pads keep their normal colours. In Expanded view, Loopview
Keys and other modes without a column 8 view the arrows are dark.

Pattern views use the Pattern view pad colours: light blue for a pattern with
notes (pulsing while queued or playing), dim white for an existing empty pattern
(pulsing while it plays), red only on the next pattern pad while Shift is held,
and dark for missing pads. Hold Shift and press the red next-pattern pad to
create and launch the next pattern; pads after it do nothing. Without Shift,
the next slot and later pads stay dark and inert.

For faders, rows below the current level are dim white and rows above are dark.
Velocity rows run from 16 at the bottom to 127 at the top. Send rows run from
off at the bottom to 100% at the top.

Column 8 returns to Pattern launch when the XY active track changes, when you
toggle between Keys page and Expanded view, or when you leave Keys mode. The
top corner also returns to the Arpeggiator page and the filter target returns to
Frequency. **Expanded view ignores Left / Right.** Patterns 9–16 is also
skipped if it becomes empty.

## User settings mode

![User settings mode](guide-assets/12-user-settings.png)

Press User to open the settings grid.

| Where | Setting / control | What it does |
| --- | --- | --- |
| Rows 1–2 | **Root keys** (white and black) and **Brain** | Sharps sit above their naturals (C# above C, D# above D, F#/G#/A# above F/G/A). Keys outside the chosen key/scale are dimmed. Press a key to set the root note and turn Brain off. Press Brain to follow the XY Brain track's root and scale |
| Row 2, last pad | **Custom scale** | Tap to select the custom scale. Hold to edit the 12-note keyboard: press note pads to turn notes off or on. The root stays on. Selecting Custom while Brain is on copies Brain's last key and mask |
| Row 3 | **Scale** | Choose chromatic, major, dorian, phrygian, lydian, mixolydian, minor or locrian and turn Brain off |
| Row 6, pad 1 | **Launch quantization** | Cycle: off, 1/32, 1/16, 1/8, 1/4, 1/2, 1 bar, pattern |
| Row 6, pad 2 | **New pattern length** | Cycle 1 to 8 bars (default 1) for newly created patterns |
| Row 6, pad 4 | **Scene launch quantization** | Same choices as launch quantization |
| Row 6, pad 5 | **Scene order** | Descending (default, purple) or ascending (light blue) |

Other pads are dark. When you change a setting, a short popup appears on the
OP-XY screen. Settings are saved on the OP-XY.

**Defaults:** root C, scale chromatic, Brain off, launch quantization 1/32, new
pattern length 1 bar, scene launch quantization 1/32, scene order descending.
Launch XY is on by default. The enable setting has no Launchpad pad now and is
reserved for the COM menu. Row 6, pad 7 (the old Keys layout setting) is dark.

## Good to know

- Keys mode follows the XY's active track across all 16 tracks.
- Notes outside MIDI 0 to 127 are dark. In chromatic scale, notes outside the
  Brain scale are dark.
- Notes play on the active XY track and record when that track is armed.
- If you hold several pads that map to the same note, the note plays until the
  last pad is released.
- While Launch XY is on, any MIDI source on channel 1 that sends grid notes 11
  to 88 or button messages can control it. When Launch XY is off, other modes
  blank the pads; only User still opens User settings mode.

## Naming choices

This guide uses one name per function. Other names appear in older notes or
nearby docs. Pick one from each row and update this guide and the diagrams if
you change a term.

| Used in this guide | Other names you may see | Notes |
| --- | --- | --- |
| **Launch XY** | Launchpad extension, Launchpad session | The controller experience on the Launchpad |
| **Pattern view** | Pattern mode, Patterns view | Session button mode |
| **Performance page** | Performance mode | Opened from Pattern view with Session |
| **Scene mode** | Scene view, Scenes | Scene button mode |
| **Scene button** | Drums button, Scene/Drums button | The mode button between Session and Keys |
| **Keys mode** | Keys view | Keys button mode |
| **Right button column** | Right column | The 8 physical buttons beside the grid. In Pattern view and Keys mode they are the bar buttons, send buttons, mixer button and Shift pad. In docs, "right column" sometimes means this column, not grid column 8 |
| **Grid column 8** | Column 8 | The rightmost pad column in the 8 × 8 grid. In Keys mode docs, "column 8" means this pad column |
| **Keys page** | Hybrid Keys, hybrid layout, Hybrid instrument Keys mode | Instrument track Keys layout with the 6 × 6 grid and extra controls. Keys mode always starts here |
| **Expanded view** | Expanded layout, Full Keys, full layout, full 8 × 8 layout | Instrument track Keys layout with only the 8 × 8 note grid. Shown by pressing Keys a second time in Keys mode |
| **Drum Keys** | Drum page, drum track layout, Drum Keys mode | Drum track Keys layout |
| **Loopview Keys** | Loopview layout, Loopview machine Keys mode, loopview control layout | Keys layout for a track whose machine is loopview |
| **Column 8 view** | Column 8 function, column 8 mode | One of the views grid column 8 shows (Pattern launch includes pages 1–8 and 9–16) |
| **Armed length target** | Pending length, bar target, pulsing bar pad | First tap on a right-column bar button turns every other bar pad dark and pulses only the target pad red; the second tap on that pad confirms the length |
| **General volume** | Track volume, volume fader, volume view | Column 8 track volume view. The Pattern view equivalent is the **Mixer page** |
| **Velocity** | Keys velocity, velocity fader, velocity view | Column 8 view that sets the velocity of notes sent to the Keys track in Keys mode |
| **Send 1 volume** | Send 1, FX I, FX I send, Send 1 fader | Column 8 FX I send level view |
| **Send 2 volume** | Send 2, FX II, FX II send, Send 2 fader | Column 8 FX II send level view |
| **Patterns 1–8** | Page 1 | First column 8 pattern view; also the Pattern view page name |
| **Patterns 9–16** | Page 2 | Second column 8 pattern view; skipped when empty |
| **Bar buttons** | Pattern length buttons, loop length buttons | Top four buttons of the right button column in Pattern view and Keys mode. Tap once to arm, tap the pulsing pad again to confirm |
| **Send 1 button (FX I)** | FX I button, Send 1 button, FX I fader button | Fifth button of the right button column in Pattern view and Keys mode |
| **Send 2 button (FX II)** | FX II button, Send 2 button, FX II fader button | Sixth button of the right button column in Pattern view and Keys mode |
| **Mixer button** | Mixer, volume button | Seventh button of the right button column in Pattern view and Keys mode |
| **Mixer page** | Mixer faders, volume page | Fader page opened by the Mixer button |
| **Shift pad** | Shift button, Shift modifier, red bottom button | Bottom button of the right button column in Pattern view and Keys mode. Hold it while pressing another control for its alternate function |
| **Create pad** | Create pad for the next pattern, next-pattern pad | The single red next-pattern pad while Shift is held in Pattern view or a Keys column 8 pattern view |
| **Clear notes / Clear parameters** | Clear pads, clear pattern pads | Dim amber column 7 rows 5–6 pads in Keys page and Drum Keys; hold 0.4 s to arm, then press the same pad to clear or the other Clear pad to cancel |
| **Undo** | Undo pad, undo button | Red column 7 row 4 pad above the Clear pads in Keys page and Drum Keys; bright red when undo is available, dim red when not. Hold 0.4 s until it pulses, then release to undo the last recorded playing |
| **Fader page** | Temporary fader page, preview page, latched page | Send or Mixer overlay on the grid |
| **Pattern delete view** | Pattern delete mode | Opened by holding Session 0.4 s in Pattern view. Hold a pattern pad 0.4 s until it pulses, then release to delete it |
| **Scene delete view** | Scene delete mode | Opened by holding Scene 0.4 s in Scene mode |
| **Punch-in FX** | Punch-in effects | Performance page effects |
| **Percussion FX** | Drum effects, percussion effects | Bottom-left 4×3 punch-in group in Performance page |
| **Melodic FX** | Instrument effects, melodic effects | Bottom-right 4×3 punch-in group in Performance page |
| **Tape keys** | Tape track keys, chromatic tape keys | 24 purple keys in Performance page |
| **Send preview pads** | Send preview rows | Top two rows of Performance page (40% and 80%) |
| **Arpeggiator toggle** | Arp toggle, arpeggiator button, arpeggiator on/off | Column 1 row 1 on the Arpeggiator top-corner page in Keys page and Drum Keys |
| **Arpeggiator Hold** | Hold pad, arp hold | Column 1 row 2 on the Arpeggiator top-corner page in Keys page and Drum Keys |
| **Arpeggiator rate / type / range pads** | Arp options, arp option pads | Column 2 rows 1/2 for rate up/down, column 3 rows 1/2 for type up/down and column 4 rows 1/2 for range up/down on the Arpeggiator top-corner page |
| **Filter page** | Filter controls, filter top-corner page | Top row columns 1–7: On/off, type left, type right, Frequency, Resonance, Envelope and Key; row 2 columns 1–7: seven-pad horizontal fader for the selected target |
| **Pitch bend pads** | Pitch bend up and down pads | Column 7 rows 7 and 8 in Keys page on an instrument track |
| **Drum velocity modifiers** | Velocity up/down pads, green velocity buttons | Column 7 rows 7 and 8 in Drum Keys. Hold one while playing a drum pad to add or subtract 48 from the hit velocity (default drum hit 96: up 127, down 48). Not the same as the **Pitch bend pads** |
| **Drum mute** | Drum mute modifier, drum mute shortcut | In Drum Keys, hold the Shift pad and tap a drum pad to mute or unmute it. Not the same as the **Mute pad** on fader pages |
| **Mute pad** | Bottom mute pad | Bottom row of a fader page or General volume view |
| **User settings mode** | User mode, Settings mode, User settings | User button mode |
| **Brain** | XY Brain, Brain setting | Follows the XY Brain track's root and scale |
| **Custom scale** | Custom, custom scale edit | Row 2 last pad; tap to select, hold to edit |
| **Keys layout setting** | Default Keys layout, default key mode, default key mode setting | Removed setting for the next Keys press. Keys mode always starts on the Keys page; press Keys a second time for Expanded view |

## Editing this guide

- Edit this file (`GUIDE.md`) for text changes. Sections use plain Markdown.
- Edit `guide_diagrams.py` to change a diagram layout, label or color. Run it
  with Python 3 to regenerate all SVG and PNG files in `guide-assets/`.
- The diagrams are grouped by feature, so adding a mode or control only needs
  one section and one diagram change.
- Keep the naming in [Naming choices](#naming-choices) in sync with the rest of
  the guide, and update the "Last updated" date when features change.
- The cover banner (`00-cover.png`) is generated artwork; the pad maps are
  generated from the script so labels and layout stay accurate.
