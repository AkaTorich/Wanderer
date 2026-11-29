# Wanderer

Wanderer is a monophonic synthesizer: a VST3 plugin, an Audio Unit (macOS) and a standalone app. Three oscillators with a continuously
variable wave, noise, an external input, a mixer, two ladder filters, two envelopes, an LFO with sample-and-hold and
two modulation busses. Its structure and front panel follow the manual of a classic rack analog synthesizer; the name
and the mark are its own. The sound engine is built on the code of the Vital synthesizer (through the Corpuscular
fork), so Wanderer is free software under the GNU GPL v3 (see `LICENSE`).

Version 0.1.3. Author of the changes: AkaTorich, 2026.

## Install on macOS

The macOS build is universal (Intel and Apple silicon) and runs on macOS 10.13 and later, Sequoia included.
Download `Wanderer-macOS.zip` from the [releases](https://github.com/AkaTorich/Wanderer/releases) and unpack it.
The build is not notarized by Apple, so after copying each part the quarantine mark has to be cleared in Terminal.

### VST3

Copy `Wanderer.vst3` to `~/Library/Audio/Plug-Ins/VST3`, then:

```
xattr -cr ~/Library/Audio/Plug-Ins/VST3/Wanderer.vst3
codesign --force --deep --sign - ~/Library/Audio/Plug-Ins/VST3/Wanderer.vst3
```

In Live: Settings > Plug-Ins, turn on Use VST3 Plug-In System Folders, hold Option and click Rescan. Holding
Option matters: Live remembers a plugin that failed its first scan and does not try it again on a plain rescan.

### Audio Unit

Since v0.1.2 there is an Audio Unit version; use it if the VST3 does not show up in your host. Copy
`Wanderer.component` to `~/Library/Audio/Plug-Ins/Components`, then:

```
xattr -cr ~/Library/Audio/Plug-Ins/Components/Wanderer.component
codesign --force --deep --sign - ~/Library/Audio/Plug-Ins/Components/Wanderer.component
```

In Live: Settings > Plug-Ins, turn on Use Audio Units, hold Option and click Rescan. It appears under
Plug-Ins > Audio Units > AkaTorich > Wanderer.

### Standalone

Copy `Wanderer.app` to Applications, then:

```
xattr -cr /Applications/Wanderer.app
```

### If the plugin still does not appear in Live

Look at what Live wrote about it during the scan and attach the lines to an issue:

```
grep -i wanderer ~/Library/Preferences/Ableton/Live\ 12*/Log.txt
```

## The window's tabs

A strip over the panel switches three tabs:

- **SYNTH**: the front panel (below).
- **ARP**: a sequencer in front of the synth with the Melody Atoms melody generators and a piano roll, taken from
  Corpuscular. With **ON** lit, a key held on the track (or a keyboard) is the tonic and the pattern plays from it
  into the synth; in a playing host it follows the tempo and the bar grid. **LATCH** keeps it going after the key.
  - Row one writes a melody: MODE (PSY ARP, ARP, ARP STYLED, BASS, PAD), KEY, SCALE GROUP and SCALE (the library in
    `data/scales.json`), four settings of the mode, HARMONIC with CHORDS (the melody is laid over chords of the
    scale), **GENERATE**. A control with a list: click its middle for the list, its sides to step.
  - Row two plays and edits: RATE, OCTAVE, GATE, VELOCITY (how far the notes' strength follows the music), LENGTH,
    zoom, FIT, UNDO / REDO, CLEAR, SAVE and SAVED ARP (`Documents\Wanderer\Arps\*.wandererarp`), DRAG MIDI (drag
    the pattern into the host as a clip; a click saves a `.mid` in `Arps\MIDI`). A MIDI clip dropped on the tab
    becomes the pattern.
  - The roll: click an empty cell for a note, drag a note to move it, its right edge to lengthen it, right-click or
    double-click to delete, Shift+drag to select; the ruler moves the pattern's end; the lane under the notes is
    their strength. Wheel, Shift+wheel, Ctrl+wheel, Alt+wheel scroll and zoom; Delete, Ctrl+A/C/V/D/Z/Y and the
    arrows work on the selection.
  - The synth has one voice: of the notes of a chord (PAD) it plays the one its Keyboard Mode picks.
  - The pattern is kept with the project and in its own files, not in the presets: changing the sound leaves the
    melody playing.
- **PRESETS**: the memory. It is a row of banks, each as long as the presets put into it: neither the number of
  banks nor the length of a bank is fixed. The banks stand down the left (the wheel scrolls the list), the shown
  bank's places in four columns, sixty-four to a page, the pages under them (the wheel turns them). A click on a
  place loads it; a right click offers to store the panel's sound there or to delete the place (a factory sound can
  be replaced but not deleted). A right click on a bank of your own renames or deletes it (its file goes to the
  Recycle Bin). Under them: **New Bank**, **Load Bank** (a bank file comes in as one more bank; nothing is
  replaced), **Save Bank** (the shown bank to a file), Load / Save Preset File, **Store As New** (the panel's sound
  becomes a new place at the end of the shown bank), **Init Preset** (the plain sound a new one is started from, put
  on the panel; the memory is not touched), Factory Presets (the factory sounds go back to their places;
  what you added stays).

## The panel

41 knobs, 12 switches, 7 buttons, a display and 6 lamps, left to right as on the instrument:

| Section | What it holds |
|---|---|
| LFO | RATE 0.2–50 Hz with its lamp, LFO SYNC (OFF/EXT, MIDI, KB, ENV. GATE), FINE TUNE ±2 semitones, GLIDE RATE |
| MODULATION BUSSES | the wheel's bus (MW) and the pedal's bus (P): SOURCE, DESTINATION, SHAPING, AMOUNT |
| Display and buttons | PANEL, EDIT, MASTER, ENTER, CURSOR, −1, +1: the menus, as in the instrument's manual |
| OSCILLATORS | OCTAVE and WAVE for all three; FREQUENCY ±7 for 2 and 3; 1-2 SYNC, 3-1 FM, 3 KB CONT, 3 FREQ |
| MIXER | EXTERNAL, OSCILLATOR 1–3, NOISE: a level and a switch each; a lamp for the input's overdrive |
| FILTERS | CUTOFF 20 Hz–12 kHz, SPACING ±3 octaves, RESONANCE (past 8 the filter sings), KB CONT. AMNT, MODE (HP/LP or DUAL LP) |
| ENVELOPES | FILTER and VOLUME: ATTACK, DECAY, SUSTAIN, RELEASE (1 ms–10 s); AMOUNT TO FILTER; ENV. GATE |
| OUTPUT | MASTER VOLUME, HEADPH. VOLUME, PANEL BRIGHTNESS, POWER |

Three controls belong to the hardware and have a role of their own here: **POWER** silences the instrument and puts
the panel's light out, **PANEL BRIGHTNESS** sets the blue backlight, **HEADPH. VOLUME** turns but changes nothing
(there is no separate headphone output).

**EXTERNAL** is the plugin's side input: a sound from another track goes through the mixer and the filters (a host
shows it as the instrument's side-chain). To let it through without keys, set ENV. GATE to ON/EXT.

Octaves follow the instrument: **4′** sounds at the MIDI pitch, 8′ an octave below, 16′ two.

Controllers: 1 the wheel (bus MW), 2 MOD1 (bus P, rests at full), 4 MOD2 (the ON/MOD2 source), 64 Release, 65 Glide.

### Menus

- **A click on the display** opens the list of every preset, bank by bank; choosing one loads it.
- **A right click on the display** opens a plain menu of everything the buttons reach, by name: load, save (here,
  to another place, or as a new place of any bank), rename (typed over the display), reload, recall, init; every EDIT setting with its choices
  listed and the current one ticked; banks and preset files; the skin; Quick Mode and Parameter Display
  (`src/ui/context_menu.cpp`). The buttons under the display stay and do the same.
- **PANEL**: the preset's number in its bank, the bank's name and the preset's name; −1/+1 step through the memory,
  from the last place of one bank into the first of the next; ENTER brings the stored sound back. PANEL again: Quick Mode, Parameter Display (the display shows a knob's stored and new value), Glide Function,
  Release Function.
- **EDIT**: Compare to Preset, Recall last Sound, Pitch Bend Amt., the programmable sources and destinations of the
  busses, PGM Shaping 1 and 2, Keyboard Modes (Lower / Higher / Last / 1 Key Only), Trigger Modes, the poles of
  filters A and B (1–4), the envelopes' gate sources, Pot Mapping (4 links), LFO Clock Divider, Init. Parameters,
  Preset Name, Save Preset.
- **MASTER**: Key Transpose, Load Bank / Save Bank, Load Preset / Save Preset File, Factory Presets, **Skin**,
  **Export Skin**, Copyright Info, Software Version.

Left out is only what a plugin cannot have: the touch surface and its inputs, the insert jack between the mixer and
the filters, the display's contrast, MIDI channels and SysEx.

## A look made of pictures (skins)

The whole window can be drawn with pictures. A skin is a folder in `Documents\Wanderer\Skins` with a `skin.xml` and
PNG files.

1. **MASTER → Export Skin** writes the built-in look to `Skins\Template` (`Template 2`, … when it exists):
   `panel.png` and `panel_off.png` (the panel without its moving parts, lit and with the power off), `knob.png`,
   `knob_big.png`, `switch_blue_on/off.png`, `switch_red_on/off.png`, `switch_power_on/off.png`,
   `button_up/down.png`, `lamp_on/off.png`, and a `skin.xml` with the place of every knob, switch, button, lamp and
   of the display.
2. Redraw the pictures in any program (or have them drawn from the template) and put them in the folder under the
   same names. Any pixel size will do: places in `skin.xml` are in the panel's own units (`width`/`height` in the
   first line) and a picture is stretched onto its place. A knob is drawn **pointing straight up**; the program
   turns it. A strip of frames, top to bottom, works too (`frames="64"`).
3. When a new panel has its knobs elsewhere, change `x`, `y` (the centre), `w`, `h` of that `control` in `skin.xml`;
   `sweep` is how many degrees the knob turns from end to end.
4. **MASTER → Skin** chooses the skin (Built-in is the drawn look). While a skin is on, the window reads the folder
   again whenever a file in it changes: drop a new picture in and see it.

`skin.xml` is described in full at the top of `src/ui/skin.h`.

## What is where

| Path | What is there |
|---|---|
| `src/vital/` | taken from Vital and marked "Modified for Wanderer, 2026": the processing framework (`processor*`, `poly_*`, `utils`, `futils`), the half-band filters that bring the rate down (`iir_halfband_decimator.*`), the parameter table (`synth_parameters.*`). Nothing else of Vital is kept: its envelope, ladder filter, router and the rest are removed |
| `src/engine/param_list.h` | **every parameter, once**: the table, the engine's numbers and the host's parameters are made from it; new ones go to the end |
| `src/engine/calibration.h` | **every number of the sound**: the knob ranges from the manual and the depths set by ear; tune the sound here |
| `src/engine/analog_oscillator.h` | the oscillator, its wave made as the instrument's waveshaping circuit makes it: a sawtooth folded at a point WAVE moves (triangle → sawtooth), then faded out while a comparator's pulse widens (→ square → narrow pulse); sync, FM |
| `src/engine/transistor_ladder.h` | the filter: a transistor ladder modelled from its circuit (four stages that each bend the signal, feedback through an amplifier that flattens) |
| `src/engine/modulators.h` | noise, the LFO with sample-and-hold, the smoothing of knob moves |
| `src/engine/key_assigner.h` | which held key sounds and when the envelopes start again |
| `src/engine/contour.h` | an envelope as the instrument makes it: straight segments with a soft landing |
| `src/engine/dual_filter.h` | the two ladders together: Dual LP, and HP/LP where the highpass is the signal minus filter B's output, as the instrument's coupling circuit does it; 1–4 poles by tapping the ladder |
| `src/engine/voice.*` | the voice: busses, oscillators, mixer, filters, amplifier, sample by sample at four times the output rate |
| `src/engine/engine.*` | the engine: keys, gates, envelopes, Pot Mapping, silence |
| `src/plugin/` | the plugin: host parameters (`parameters.*`), the processor (`plugin_processor.*`), presets and the memory: banks without a fixed number or length (`presets.*`); `factory_presets.cpp` reads the factory banks from the bank files the plugin carries |
| `data/banks/*.wandererbank` | **the factory banks**: ordinary bank files, one a bank, put into the plugin at build time. The number a file's name starts with is the bank's place in the row; the bank's name is inside the file. To change a factory sound: change it in the synth, Save Bank, put the file here under its name, build |
| `tools/bank_recipes/` | the C++ recipes the first bank files were written from (not built and not read any more) and `glass_sand_rain.py`, which writes the Glass Sand Rain bank file |
| `src/ui/layout.*` | where everything sits on the panel |
| `src/ui/art.*` | the built-in look: the plate, the backlit lettering, knobs, switches, the display |
| `src/ui/skin.*` | the look made of pictures: reading a skin folder, writing the template |
| `src/ui/controls.*`, `menu.*`, `plugin_editor.*` | knobs and switches, the display's menus, the window with its strip of tabs |
| `src/ui/arp_page.*`, `arp_piano_roll.*` | the ARP tab and its piano roll (from Corpuscular's `arp_section` and `arp_piano_roll`, redone without OpenGL) |
| `src/ui/preset_page.*`, `tab_look.h` | the PRESETS tab; the colours of the tabs |
| `src/arp/` | the ARP tab's sequencer (`arp_sequencer.*`) and the strength of its notes (`arp_dynamics.*`), from Corpuscular |
| `src/melody_atoms/`, `data/scales.json` | the Melody Atoms melody generators and their scale library, copied from Corpuscular as they are |
| `fonts/`, `tools/FontMaker/` | the window's own fonts (the panel lettering, the display's dot letters) and the program that draws them |
| `tests/` | the test program `WandererTest` |

Vital's voice handler is not used: there a new note always takes the voice, while this instrument needs
lower/higher/first-key priority and sound without keys (gate ON). There is one permanent voice, and
`key_assigner.h` rules the keys.

## Data

`Documents\Wanderer`: `Banks\` is the memory shared by every copy of the plugin, one `.wandererbank` file a bank,
written at once on every change (drop a bank file into the folder and it is there at the next start). The factory
banks are files there like any other: the plugin writes them from the copies it carries when they are missing.
A factory bank's file you have not changed is written anew when a later version brings other factory sounds; one
you have changed is left alone, and Factory Presets puts the factory sounds back into their places in it.
Single presets (`.wanderer`) and copies of banks go to files of your choice through the PRESETS tab or the MASTER
menu. A `Memory.wandererbank` left by an earlier version is not read any more; Load Bank brings it in as a bank.
`Skins\` holds skins; `Arps\` holds saved arps (`.wandererarp`) and, in `Arps\MIDI`, the clips DRAG MIDI wrote. Settings (Quick Mode, Parameter Display, the chosen skin) are in `%APPDATA%\Wanderer\Wanderer.settings`.

There are twelve factory banks, 1152 sounds: Bass, Rolling & Acid Bass, Lead, Hard Lead, Pluck & Keys, Pad & Strings,
Effects, Percussion (sixty-four each), **Psy Leads** (128 more leads: full-on and goa leads, acid lines, leads run
by the clock, FM, sync, vowels, whistles, the dark forest, hi-tech, stabs), **Psy Effects** (128 more effects:
risers, falls, sweeps, zaps, liquids, alien voices, alarms, glitches, rhythms run by the clock, drones, impacts,
wobbles, chaos, weather, creatures, transitions), **Psy Effects 2** (128 more) and **Glass Sand Rain** (256
effects in the manner of 2000s psytrance: zaps, bubbles, buzzers and the rest, each of glass, clean and ringing; of
sand, noise and grit; of rain, wet and resonant). They are banks for psychedelic trance: rolling
and acid basses, squelching, talking, sync and FM leads, plucks and blips for arpeggios, atmospheres and drones,
risers, zaps and night-forest sounds, trance drums. Every sound is its own recipe (its own oscillators, filter,
envelopes and modulation), not a version of another. `WandererTest --bank data\banks dir` plays them all once, evens
their loudness out and lists the pairs that measure alike.

Things the sounds use that are worth knowing when making your own:
- the wheel's bus is silent until the mod wheel goes up; the pedal's bus is fully on while no pedal is connected;
- a pitch drop (kicks, zaps): the pedal's bus with SOURCE at PGM (PGM Pedal Source: Filter Env) and DESTINATION
  at PITCH;
- a sound that repeats under a held key: ENV. GATE at ON/EXT, Fil. ENV Gate SRC at MIDI Clock or S&H Gate, Amp.
  ENV Gate SRC at Keyboard Gate (the "Auto" sounds; LFO Clock Divider 12 is sixteenths, 24 eighths);
- a bus working upside down: PGM Shaping 1 at Fixed Value −64 with the bus's SHAPING at ON/PGM;
- the filter as a voice: RESONANCE past 8 and KB CONT. AMOUNT at 10; CUTOFF at 4.02 sings the key's own pitch,
  5.10 an octave above it, 6.19 two octaves.

## Build

```
powershell -File build.ps1                everything (Release): VST3, the app, WandererTest
powershell -File build.ps1 WandererTest   the test program only
```

Needs Visual Studio 2026 and the shared JUCE 8.0.15 in `Code\Libraries\JUCE` (left untouched). The build runs from
drive **X:** (shared with Corpuscular: never build the two at once). Results:
`build\Wanderer_artefacts\Release\VST3\Wanderer.vst3`, `...\Standalone\Wanderer.exe`,
`build\WandererTest_artefacts\Release\WandererTest.exe`.

Fonts: compile `tools\FontMaker\*.cs` with `csc` (as GlacierSans in PluginDesign does), then `FontMaker.exe fonts`.

## Checks

```
WandererTest test_out      every check; window snapshots and the first presets' sound go to the folder
WandererTest --probe       raw measurements of the engine (the numbers in calibration.h come from them)
WandererTest --profile     processor share: silent and playing
WandererTest --window      a live window: its processor share
WandererTest --bank data\banks dir   the bank files in one pass: even their loudness out (the files are written
                           again) and list the sounds that sound alike (dir\bank_report.txt)
WandererTest --export-banks dir      write the factory banks the program carries to bank files
WandererTest --skin-template dir     write the built-in look as a skin's pictures
WandererTest --shots dir   window snapshots only
```

Measured at 48 kHz: oscillators in tune to hundredths of a cent; stray tones of a high sawtooth at −134 dB; the
filter falls 12.0 dB per pole over two octaves; the filter starts to sing at RESONANCE 8 and sings within 3 cents
of the pitch CUTOFF shows from 37 Hz to 6 kHz; playing takes about 3.4 % of one core, silence 0.001 %.

## What was checked against the instrument's schematics

The schematics of the Analog Board (11-404P, 2002) were read for the oscillators and the filters:

- **Waveshaping** (sheets 9–11): the core's sawtooth is shifted by the WAVE voltage and folded by a transistor
  stage (triangle when folded in the middle, sawtooth when the fold is at the edge); a transconductance amplifier
  whose gain WAVE turns down fades that wave out towards the square; a comparator on the same sawtooth adds the
  pulse. `analog_oscillator.h` does the same. The exact voltages are not modelled: the marks (triangle 0, sawtooth
  3.3, square 6.7, narrow pulse 10) are placed as on the panel.
- **Filters** (sheets 4 and 5): two identical four-stage transistor ladders on CA3086 arrays with 150 nF
  capacitors; poles chosen by tapping the ladder; resonance fed back from the fourth stage through an LM13700.
  `transistor_ladder.h` follows the published circuit model of this ladder (D'Angelo and Välimäki, 2013).
- **Filter coupling** (sheet 3): in HP/LP mode filter B stays a lowpass with its resonance off and its output is
  subtracted from the mixer's signal; the difference goes into filter A. `dual_filter.h` does the same, so the low
  side of the band falls gently (6 dB an octave), as on the instrument.

- **Envelopes** (sheets 6 and 7): a transconductance amplifier (LM13700) charges a 220 nF capacitor towards the
  stage's target and is driven far past its linear range, so its current is steady: attack, decay and release
  are straight lines that round off only over the last three percent before the target; a comparator ends the
  attack at the top. `contour.h` does the same. So a decay here is not the quick exponential drop of older
  designs: half of the height is still there at half of the time.
- **Output amplifiers** (sheet 8): the envelope, the volume and the level controls are each turned to a
  logarithm, summed and turned back, which multiplies them: the loudness follows the volume envelope in a
  straight line. The engine multiplies the same way. The capacitors drawn for smoothing that sum are not on the
  boards as built (the factory's notes), so the sound's own loudness is not smoothed; only a jump of the MASTER
  VOLUME knob from the host is led to its new place over a few milliseconds, a plugin's own need. The diodes
  that hold the outputs inside ±5 V lie eleven decibels above one oscillator at full level and volume (0.95 V AC
  at the jack, the calibration guide): out of reach in use. The plugin has the host's full scale to stay under
  instead and keeps a ceiling of its own: untouched up to `cal::kOutputCeilingKnee`, held under
  `cal::kOutputCeiling` (a decibel below full scale, the room the change of rate needs).
- **Glide** (sheet 12): an amplifier with two diodes across its inputs charges a capacitor with a steady
  current: the pitch moves at a steady rate, so a wide interval takes longer than a narrow one, and lands softly
  over the last 0.6 of a semitone. `voice.cpp` does the same (`soft.h`). The filter follows the glided key, as
  on boards with the factory's "filter glide" change.
- **Noise** (sheet 13): a transistor's noise through two amplifiers whose feedback networks colour it: nothing
  under 159 Hz, even to 870 Hz, 15 dB down by 4.8 kHz, and the low end lifted again under 329 Hz. `NoiseSource`
  in `modulators.h` is those networks; its level follows the calibration guide (0.75 V AC, about four decibels
  under an oscillator).
- **LFO, sample-and-hold** (sheet 13): triangle and square from one integrator, as here; RATE at its middle is
  one cycle in 350 msec (the calibration guide), doubling from mark to mark. The smoothed sample-and-hold is
  two amplifier-and-capacitor stages one after the other, their rate tied to the LFO's: so it is here.
- **Modulation busses** (sheets 14, 15): source → amplifier → destination, the depth being AMOUNT times the
  wheel (or pedal) times SHAPING; the lists of sources and destinations are the engine's.
- **External input** (sheet 3): EXTERNAL LEVEL opens the channel over its first third and, all the way, raises
  the gain of a preamplifier from one half to a hundred; the preamplifier bends the signal the opposite way to
  the mixer's amplifier, so the two are straight together up to the preamplifier's supply and flat beyond: a
  hard clip. `voice.cpp` and `calibration.h` do the same; the lamp lights at the clip.
- **Capacitors in the signal's way** (sheets 4, 5, 9–11): each oscillator's wave leaves through 220 nF (about
  6.5 Hz), the ladder is entered through 1 µF (4.7 Hz) and left through 4.7 µF (3.4 Hz), the resonance comes
  back through 22 µF. A low square's flat tops sag; oscillator 3 in its low range gives clicks rather than a
  slow steady wave (the factory's test says so too: "a clicking sound should be heard").
- **Resonance** (sheet 4): the amplifier's current grows in a straight line with the knob and is nothing at 0,
  the control voltages running from −5 V to +5 V (the digital board). With the singing starting at 8, the
  feedback at 10 is a quarter more: just past 8 the ladder sings quietly, near 10 loudly, as built.
- **Envelope times**: the calibration guide trims ATTACK at its middle to a rising line 100 msec long: the
  engine's law gives exactly that.
- **The two filters** are the same circuit on different parts. The schematics give no values for that; the
  eight capacitors are taken as off by small fixed amounts (`cal::kLadderSpreadA`, `B`), filter A's adding up
  to nothing.

- **Oscillator core** (sheets 9–11, left halves): an exponential converter on a matched transistor array charges
  a 3.9 nF capacitor, a comparator and a switch reset it: a plain sawtooth, which is what the engine makes.
  3–1 FM enters the converter's reference current, so it is linear FM, as in the engine. On its way out the
  folded wave meets the waveshaping amplifier at a level where that is not quite linear: the sawtooth's tips are
  pressed in a little (`cal::kShaperDrive`, `analog_oscillator.h`).
- **Mixer** (sheet 2): each source has its own amplifier (LM13700) behind a 100:1 divider, where it works almost
  in a straight line; their output currents are simply added. So the sources do not distort one another in the
  mixer: the overdrive at high levels comes at the ladder's input, where the engine has it. The level controls
  are smoothed over a millisecond or two, as here.

Read and left as it is: the comparator's hysteresis in the waveshaper (half a percent of pulse width); the
capacitor at the folding stage's follower, which slows only falling steps while the sawtooth's step there is a
rise; sheet 1 (connectors only). The file's other pages are the digital board (the control voltages' ±5 V come
from there), the left-hand controller, the panel and touch boards, the power supply, and a later issue of the
analog board with the changes its notes page lists; the changes that bear on the sound are in.

Not taken from the schematics, because they do not give it: how far 3–1 FM goes (the path is there, the level
of oscillator 3 in it is not), how hard a full mixer drives the ladder, the law of the glide knob, how much a
bus's amplifier rounds a large source, and the full swing of a bus. One thing the schematics do give and the
engine does not follow yet: a bus moves the pitch and the filter by the same amount per volt, while here the
filter's swing is 5/3 of the pitch's (the factory sounds are tuned to that; changing it means retuning them).
All of these are set by ear in `calibration.h`. From Vital the engine now uses the
SIMD framework (`poly_float`, `Processor`), the half-band filters and the parameter table; nothing else of Vital is in `src/vital`.

Set by ear, not taken from the manual or the schematics: the depths of the modulation busses, how hard the mixer
drives the ladder, the glide time, the travel of KB CONT. AMNT (10 is one to one). All
of it is in `src/engine/calibration.h`.

## License

Wanderer is free software: you can redistribute it and/or modify it under the terms of the GNU General Public
License version 3. It comes with no warranty. The engine code in `src/vital` is from Vital, Copyright 2013-2019
Matt Tytel, and every changed file says "Modified for Wanderer, 2026". "Vital" is a trademark of its owner and is
not used as this program's name.
