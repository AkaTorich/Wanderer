# Wanderer

Wanderer is a monophonic synthesizer: a VST3 plugin, an Audio Unit (macOS) and a standalone app. Three oscillators with
a continuously variable wave, noise, an external input, a mixer, two ladder filters, two envelopes, an LFO with
sample-and-hold and two modulation busses. Its structure and front panel follow the manual of a classic rack analog
synthesizer; the name and the mark are its own. The sound engine is built on the code of the Vital synthesizer (by
Matt Tytel, through the Corpuscular fork), so Wanderer is free software under the GNU GPL v3. The ARP tab, the memory
of presets with its PRESETS tab and the look made of pictures are shared by the synths of the line (Lyserginum,
Wanderer, Expanse, Polaris).

Version 0.1.5. Author of the changes: AkaTorich, 2026.

## The window's tabs

A strip over the panel switches three tabs:

- **SYNTH**: the front panel (below).
- **ARP**: a sequencer in front of the synth with the Melody Atoms melody generators and a piano roll, taken from
  Corpuscular. With **ON** lit, a key held on the track (or a keyboard) is the tonic and the pattern plays from it
  into the synth; in a playing host it follows the tempo and the bar grid. **LATCH** keeps it going after the key.
  - Row one writes a melody: MODE (PSY ARP, ARP, ARP STYLED, BASS, PAD), KEY, SCALE GROUP and SCALE, four settings of
    the mode, HARMONIC with CHORDS (the melody is laid over chords of the scale), **GENERATE**. A control with a list:
    click its middle for the list, its sides to step.
  - Row two plays and edits: RATE, OCTAVE, GATE, VELOCITY (how far the notes' strength follows the music), LENGTH,
    zoom, FIT, UNDO / REDO, CLEAR, SAVE and SAVED ARP (patterns kept as files), DRAG MIDI (drag the pattern into the
    host as a clip; a click saves it as a MIDI file). A MIDI clip dropped on the tab becomes the pattern.
  - The roll: click an empty cell for a note, drag a note to move it, its right edge to lengthen it, right-click or
    double-click to delete, Shift+drag to select; the ruler moves the pattern's end; the lane under the notes is
    their strength. Wheel, Shift+wheel, Ctrl+wheel, Alt+wheel scroll and zoom; Delete, Ctrl+A/C/V/D/Z/Y and the
    arrows work on the selection.
  - The synth has one voice: of the notes of a chord (PAD) it plays the one its Keyboard Mode picks.
  - The pattern is kept with the project, in its own files and in the presets you save, with its ON and LATCH, so a
    preset handed to someone plays the same melody. The factory presets carry none: trying them leaves the melody
    playing.
- **PRESETS**: the memory. It is a row of banks, each as long as the presets put into it: neither the number of
  banks nor the length of a bank is fixed. The banks stand down the left (the wheel scrolls the list), the shown
  bank's places in four columns, sixty-four to a page, the pages under them (the wheel turns them). A click on a
  place loads it; a right click offers to store the panel's sound there or to delete the place (a factory sound can
  be replaced but not deleted). A right click on a bank of your own renames or deletes it (its file goes to the
  Recycle Bin). Under them: **New Bank**, **Load Bank** (a bank file comes in as one more bank; nothing is
  replaced), **Save Bank** (the shown bank to a file), Load / Save Preset File, **Store As New** (the panel's sound
  becomes a new place at the end of the shown bank), **Init Preset** (the plain sound a new one is started from, put
  on the panel; the memory is not touched), Factory Presets (the factory sounds go back to their places; what you
  added stays). Its messages show on the display and at the right end of the tab strip.

## The panel

41 knobs, 12 switches, 7 buttons, a display and 6 lamps, left to right as on the instrument:

- **LFO:** RATE 0.2–50 Hz with its lamp, LFO SYNC (OFF/EXT, MIDI, KB, ENV. GATE), FINE TUNE ±2 semitones, GLIDE RATE.
- **MODULATION BUSSES:** the wheel's bus (MW) and the pedal's bus (P): SOURCE, DESTINATION, SHAPING, AMOUNT.
- **The display and its buttons:** PANEL, EDIT, MASTER, ENTER, CURSOR, −1, +1: the menus, as in the instrument's manual.
- **OSCILLATORS:** OCTAVE and WAVE for all three; FREQUENCY ±7 for 2 and 3; 1-2 SYNC, 3-1 FM, 3 KB CONT, 3 FREQ.
- **MIXER:** EXTERNAL, OSCILLATOR 1–3, NOISE: a level and a switch each; a lamp for the input's overdrive.
- **FILTERS:** CUTOFF 20 Hz–12 kHz, SPACING ±3 octaves, RESONANCE (past 8 the filter sings), KB CONT. AMNT, MODE (HP/LP
  or DUAL LP).
- **ENVELOPES:** FILTER and VOLUME: ATTACK, DECAY, SUSTAIN, RELEASE (1 ms–10 s); AMOUNT TO FILTER; ENV. GATE.
- **OUTPUT:** MASTER VOLUME, HEADPH. VOLUME, PANEL BRIGHTNESS, POWER.

Three controls belong to the hardware and have a role of their own here: **POWER** silences the instrument and puts
the panel's light out, **PANEL BRIGHTNESS** sets the blue backlight, **HEADPH. VOLUME** turns but changes nothing
(there is no separate headphone output).

**EXTERNAL** is the plugin's side input: a sound from another track goes through the mixer and the filters (a host
shows it as the instrument's side-chain). To let it through without keys, set ENV. GATE to ON/EXT.

Octaves follow the instrument: **4′** sounds at the MIDI pitch, 8′ an octave below, 16′ two.

Controllers: 1 the wheel (bus MW), 2 MOD1 (bus P, rests at full), 4 MOD2 (the ON/MOD2 source), 64 Release, 65 Glide.

### Menus

- **A click on the display** opens the list of every preset, bank by bank; choosing one loads it.
- **A right click on the display** opens a plain menu of everything the buttons reach, by name: load, save (here, to
  another place, or as a new place of any bank), rename (typed over the display), reload, recall, init; every EDIT
  setting with its choices listed and the current one ticked; banks and preset files; the skin; Quick Mode and
  Parameter Display. The buttons under the display stay and do the same.
- **PANEL**: the preset's number in its bank, the bank's name and the preset's name; −1/+1 step through the memory,
  from the last place of one bank into the first of the next; ENTER brings the stored sound back. PANEL again: Quick
  Mode, Parameter Display (the display shows a knob's stored and new value), Glide Function, Release Function.
- **EDIT**: Compare to Preset, Recall last Sound, Pitch Bend Amt., the programmable sources and destinations of the
  busses, PGM Shaping 1 and 2, Keyboard Modes (Lower / Higher / Last / 1 Key Only), Trigger Modes, the poles of
  filters A and B (1–4), the envelopes' gate sources, Pot Mapping (4 links), LFO Clock Divider, Init. Parameters,
  Preset Name, Save Preset.
- **MASTER**: Key Transpose, Load Bank / Save Bank, Load Preset / Save Preset File, Factory Presets, **Skin**,
  **Export Skin**, Copyright Info, Software Version.

Left out is only what a plugin cannot have: the touch surface and its inputs, the insert jack between the mixer and
the filters, the display's contrast, MIDI channels and SysEx.

## The factory banks

Twelve banks, 1152 sounds: Bass, Rolling & Acid Bass, Lead, Hard Lead, Pluck & Keys, Pad & Strings, Effects,
Percussion (sixty-four each), **Psy Leads** (128 more leads: full-on and goa leads, acid lines, leads run by the clock,
FM, sync, vowels, whistles, the dark forest, hi-tech, stabs), **Psy Effects** (128 more effects: risers, falls,
sweeps, zaps, liquids, alien voices, alarms, glitches, rhythms run by the clock, drones, impacts, wobbles, chaos,
weather, creatures, transitions), **Psy Effects 2** (128 more) and **Glass Sand Rain** (256 effects in the manner of
2000s psytrance: zaps, bubbles, buzzers and the rest, each of glass, clean and ringing; of sand, noise and grit; of
rain, wet and resonant). They are banks for psychedelic trance: rolling and acid basses, squelching, talking, sync and
FM leads, plucks and blips for arpeggios, atmospheres and drones, risers, zaps and night-forest sounds, trance drums.
Every sound is its own recipe (its own oscillators, filter, envelopes and modulation), not a version of another.

The banks are kept as files, one a bank, shared by every copy of the plugin and written at once on every change. The
factory banks are built into the plugin and written out when their files are missing; a factory bank you have not
changed is written anew when a later version brings other factory sounds, one you have changed is left alone, and
Factory Presets puts the factory sounds back into their places in it.

Things the sounds use that are worth knowing when making your own:
- the wheel's bus is silent until the mod wheel goes up; the pedal's bus is fully on while no pedal is connected;
- a pitch drop (kicks, zaps): the pedal's bus with SOURCE at PGM (PGM Pedal Source: Filter Env) and DESTINATION
  at PITCH;
- a sound that repeats under a held key: ENV. GATE at ON/EXT, Fil. ENV Gate SRC at MIDI Clock or S&H Gate, Amp.
  ENV Gate SRC at Keyboard Gate (the "Auto" sounds; LFO Clock Divider 12 is sixteenths, 24 eighths);
- a bus working upside down: PGM Shaping 1 at Fixed Value −64 with the bus's SHAPING at ON/PGM;
- the filter as a voice: RESONANCE past 8 and KB CONT. AMOUNT at 10; CUTOFF at 4.02 sings the key's own pitch,
  5.10 an octave above it, 6.19 two octaves.

## A look made of pictures (skins)

The whole window can be drawn with pictures. A skin is a folder of pictures with a description of where every knob,
switch, button, lamp and the display stand. **MASTER → Export Skin** writes the built-in look as such a folder to
start from: the panel without its moving parts (lit and with the power off), a knob, the big knob, the three kinds of
switch on and off, a button up and down, a lamp on and off, and the place of every part. Redraw the pictures in any
program (or have them drawn from the template); any pixel size will do, a picture is stretched onto its place. A knob
is drawn **pointing straight up**; the program turns it (a strip of frames works too). When a new panel has its knobs
elsewhere, their places and turns are changed in the skin's description. **MASTER → Skin** chooses the skin (Built-in
is the drawn look); while a skin is on, the window reads its folder again whenever a picture in it changes.

## How it is modelled

The oscillators, filters, envelopes and the rest follow the schematics of the instrument's analog board:

- **Waveshaping:** the core's sawtooth is shifted by the WAVE voltage and folded by a transistor stage (triangle when
  folded in the middle, sawtooth when the fold is at the edge); an amplifier whose gain WAVE turns down fades that
  wave out towards the square; a comparator on the same sawtooth adds the pulse.
- **Filters:** two identical four-stage transistor ladders with 150 nF capacitors; poles chosen by tapping the
  ladder; resonance fed back from the fourth stage through an LM13700, following the published circuit model of this
  ladder (D'Angelo and Välimäki, 2013). In HP/LP mode filter B stays a lowpass with its resonance off and its output
  is subtracted from the mixer's signal before filter A, so the low side of the band falls gently, as on the
  instrument. The two filters are the same circuit on parts a little apart.
- **Envelopes:** an LM13700 charges a 220 nF capacitor with a steady current: attack, decay and release are straight
  lines that round off only over the last three percent; half of a decay's height is still there at half its time.
- **Output amplifiers:** the envelope, the volume and the level controls are each turned to a logarithm, summed and
  turned back, which multiplies them; the plugin keeps a ceiling a decibel under full scale.
- **Glide:** a steady current into a capacitor: a wide interval takes longer than a narrow one and lands softly over
  the last 0.6 of a semitone; the filter follows the glided key.
- **Noise, LFO, sample-and-hold, modulation busses, the external input** as the board has them: the noise coloured by
  its two amplifiers' networks, triangle and square from one integrator, the smoothed sample-and-hold as two
  amplifier-and-capacitor stages, the input's preamplifier clipping hard (its lamp lights at the clip).
- **Capacitors in the signal's way:** a low square's flat tops sag, and oscillator 3 in its low range clicks, as the
  factory's own test says it should.

Set by ear, as the schematics do not give them: the depths of the modulation busses, how far 3–1 FM goes, how hard
the mixer drives the ladder, the glide time, the travel of KB CONT. AMNT. The voice runs at four times the output rate
and is brought down by half-band filters; silence costs next to nothing.

## Installation

The release holds the plugin for Windows, macOS and Linux and the standalone app.

1. Put the VST3 plugin into the system's VST3 folder and rescan the plugins in the DAW; load Wanderer as an
   instrument. The standalone app runs from anywhere.
2. On macOS (a universal build, Intel and Apple silicon, macOS 10.13 and later) the build is not notarized: after
   copying the VST3 into the VST3 folder, the Audio Unit into the Audio Unit folder or the app into Applications,
   clear its quarantine mark in Terminal (`xattr -cr` on the copied plugin or app) and sign the plugin for this Mac
   (`codesign --force --deep --sign -` on it). In Live: turn on the VST3 system folders (or Audio Units) in the
   plug-in settings, hold Option and click Rescan: Live remembers a plugin that failed its first scan and does not try
   it again on a plain rescan. The Audio Unit appears under AkaTorich > Wanderer.
3. The factory banks are built into the plugin: at its first start Wanderer writes them, as bank files, into a
   Wanderer folder in your Documents. Your banks, saved arps and skins are kept there too.

## License

Wanderer is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License
version 3. It comes with no warranty. The engine code taken from Vital is Copyright 2013-2019 Matt Tytel, and every
changed file says "Modified for Wanderer, 2026". "Vital" is a trademark of its owner and is not used as this
program's name.
