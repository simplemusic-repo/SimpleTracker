# Simple Tracker

**A tracker for the Amiga that works like a sequencer.**
Free parts on a timeline, a piano roll, a drum editor and a C64 synthesizer, plus classic scrolling patterns.
Runs on graphics cards with Picasso96 and on the Amiga chipset. Songs can be saved as **MOD** and **TFMX**.

![Track view with seven tracks, loop bar and playback running](docs/tracks.png)

[Manual](MANUAL.md) · [Program](bin) · [Versions](docs/Release/README.md) · [Deutsche Anleitung](ANLEITUNG.md)

## All features

| Area | What it does |
|---|---|
| **Tracks** | 4, 7 or 8 tracks. Move, copy, shorten, extend, overlap and name parts |
| **Tools** | Scissors and glue for parts and notes, pencil and selection frame in the editors, twelve undo steps |
| **Note selection** | Select notes or drum hits with a frame, then move them, set their volume or add a filter |
| **Notes** | Piano roll with the mouse, with nine values to paint below it, such as volume and vibrato |
| **Drums** | Drum editor with 16 samples, one or two hits at a time |
| **SID** | C64 synthesizer with 256 sounds and knobs |
| **Chords** | Whole chords on one track, from a menu or from your own keys. Joins several tracks into one, or turns a chord into an arpeggio |
| **Effects** | Filter, chorus, distortion and reverb per note or track, calculated into the samples, so a plain A1200 is enough |
| **Stereo** | Wide stereo and ping-pong delay using a second track on the other side |
| **Merging** | Calculates two tracks into one, for example bass drum and hi-hat, and frees a track |
| **Mixer** | Faders and meters, filter, left or right, pumping with the bass drum, docked or as a window |
| **Inspector** | Everything about the selected track: transpose, shift, swing and effects |
| **Delay** | Echo per track, saved as real notes |
| **Sample search** | Type to search all folders at once, 24 groups such as kick, strings and voice |
| **Samples** | Audition with the arrow keys, cut, fade, loop, ADSR envelope, automatic tuning, slice loops to drum pads |
| **Pattern** | Scrolling patterns with keyboard entry as in ProTracker |
| **Recording** | Play along live, note lengths are recorded too |
| **Tempo** | 32 to 255 BPM, grid from 1/16 to 4 bars |
| **Loop** | Its own bar, can be set during playback |
| **Zoom** | Shift + mouse wheel in tracks and notes |
| **Formats** | MOD with 4 and 8 tracks, TFMX with 4 and 7 voices, load and save both |
| **Interface** | English and German, seven color schemes, any resolution, chip and fast RAM display |

## Track view

Parts sit freely on the timeline and may overlap. The tracker splits them into patterns behind the scenes.

- **Drag** parts to move them, with **Alt** to copy. Select several with a frame or **Shift**, use **Ctrl + C, V, D** as in Cubase. Drag its edges to make it shorter or longer, up to 256 rows.
- **Scissors** and **glue** in the icon bar cut and join.
- The field on the left of a track sets what kind of track it is: **sample**, **SID synthesizer** or **drum track**.
  The button with the small picture next to it opens the matching editor, a right-click on it loads a new sample.
- **M** mutes a track, **S** plays it alone and **D** switches its delay.
- Drag in the **loop bar** above to set the range that repeats.

![The menu of a track with sample, synthesizer and drum track](docs/track-menu.png)

## Mixer and inspector

`F10` shows the mixer at the bottom, `F9` the inspector on the left. Both also work on a plain A1200, and the result is contained in saved MOD and TFMX files.

![Mixer below and inspector next to the tracks](docs/mixer.png)

## Chords and effects

Right-click selected notes for a chord, a filter, chorus, distortion or reverb. The tracker calculates a sample from it, so a chord needs
only one track and plays in every MOD player. The thin lines show the other notes of each chord.

![Four chords on one track](docs/chords.png)

## Note editor

Double-click a part to open the piano roll. With the **pencil** a click places a note that fills exactly one grid cell. Drag it to move it,
drag its right end to change its length, right-click to delete it. `Volume` at the top sets how loud new notes are. The strip below shows one of nine values to paint with the mouse.

![Note editor with piano roll and volume](docs/notes.png)

The key **A** switches between the pencil and the **mouse**. With the mouse you drag a frame around notes and move them together.
A right-click sets their volume from 0 to 127 or one of five filters. This works in the drum editor too.
A filtered note gets its own, already filtered sample, so it sounds the same in every MOD player.

![Selected notes with the menu for volume and filter](docs/select.png)

## Drum track

Any track can become a drum track. The samples are listed on the left, a click sets a hit, dragging keeps painting.
It uses one track or two. With two tracks, bass drum and hi-hat sound at the same time, and the tracker distributes the hits.

![Drum editor with bass drum, snare and hi-hat](docs/drums.png)

## SID synthesizer

A separate window in the style of a plugin creates C64 sounds in six groups: Bass, Lead, Pad, Arp, Pluck and Drums.
The arrow keys step through 256 sounds, the knobs change pulse width, filter, envelope and more.
The result is a normal sample that plays in every MOD player.

![SID synthesizer with preset list and knobs](docs/sid.png)

## Delay

The **D** button gives a track an echo with adjustable time, volume and number of repeats. When saving, it is turned into real,
quieter notes, so it also works as a MOD in every player.

![Delay settings of a track, with a two-voice drum track above](docs/delay.png)

## Finding and editing samples

In the sample window, up and down change the sample, left and right change the folder. You hear it at once, even while the song plays.
`Cancel` brings the old sample back.

![Sample window with selected sample and waveform](docs/samples.png)

The search goes through all folders at once while you type. Group buttons show only kicks, strings, voices and so on,
and can be combined with the text. Groups are recognized by the file names.

![Searching for "syn" with the group Bass switched on](docs/search.png)

The sample editor cuts, copies and fades ranges, sets loops and turns selections into new instruments.
Drag the points of the ADSR envelope directly.

![Sample editor with waveform and ADSR curve](docs/sample-editor.png)

## Patterns and macros

If you prefer typing, use the pattern view. Every instrument can also be edited as a TFMX macro, command by command.

![Pattern view with seven tracks](docs/pattern.png)

## Menus, colors, resolution

Almost every function is in the menus, the most important ones are in the icon bar too.

![The open View menu](docs/menu.png)

The settings offer seven color schemes, the mixing rate, the resolution and the language. Changes apply at once, even while the song plays.

![Settings with color schemes, mixing rate, resolution and language](docs/settings.png)

## Important keys

| Key | Function |
|---|---|
| Space | Start and stop |
| `*` | Record |
| `/` (keypad) | Loop on and off |
| F3, F4, F5 | Pattern, tracks, notes |
| F9, F10 | Inspector, mixer |
| A | Pencil or mouse in the note and drum editor |
| 1, 8, 4 | Mouse, pencil, glue |
| F | Volume of the selected notes |
| Shift + mouse wheel | Zoom |
| Amiga or Ctrl + L, E, K | Samples, sample editor, SID synthesizer |
| Amiga or Ctrl + Z | Undo |

Rest the pointer on an icon to see its name and key. All keys, effects and limits are in the **[manual](MANUAL.md)**.

## Requirements

- Kickstart 2.0 and a 68020 or better
- Graphics card with Picasso96 recommended, 640x480 or more with 256 colors. Without a card the tracker runs in 640x512 on the chipset.
- Samples are kept in chip RAM. With a graphics card, a few MB of fast RAM should be available in addition to 2 MB of chip RAM.

## Getting started

1. Copy the [`bin`](bin) folder to the Amiga and start `SimpleTracker` from its icon.
2. Open the sample window and choose a sample, or pick a sound in the SID synthesizer.
   A folder named `ST-XX` next to the program or on `SYS:` opens by itself.
3. Double-click an empty spot in the track view. Then double-click the new part and place notes.
4. Press Space to play. Songs are saved in the `Songs` folder next to the program.

The program starts in English. German can be selected in the settings.

## Status

v0.24. Tested in an emulator: as an A1200 with Kickstart 3.1 on the chipset, with Picasso96 (uaegfx) and under AROS.
Not yet tested on real hardware. See [Versions](docs/Release/README.md) for what has changed.

## Building it yourself

`sh src/build.sh` (needs `gcc-m68k-linux-gnu` and `python3`). Notes on the fonts: [`src/FONTS.txt`](src/FONTS.txt)
