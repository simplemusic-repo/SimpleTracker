# Simple Tracker: Manual

[Back to the front page](README.md) · [Deutsche Anleitung](ANLEITUNG.md)

## Keys

| Key | Function |
|---|---|
| Z–M / Q–P (Y–M on German keyboards) | Notes (lower / upper octave) |
| F1, F2 | Octave down, up |
| F3, F4, F5 | Pattern, tracks, notes |
| F6–F10 | Row 0, 16, 32, 48, 63 in the pattern (F6–F8 in the note editor too) |
| F9 | Inspector on and off (Shift + F9 in the pattern) |
| F10 | Mixer on and off (Shift + F10 in the pattern) |
| Space | Start and stop, as in Cubase |
| `*` | Recording on and off |
| `/` (keypad) | Loop on and off |
| Shift + Space | Enter notes while stopped |
| Shift + mouse wheel | Zoom horizontally |
| Ctrl + mouse wheel | Zoom in the track view, scroll sideways in the note editor |
| Enter (keypad), right Amiga | Play song |
| 0 (keypad) | Stop |
| A | Switch between pencil and mouse in the note and drum editor |
| 1, 8, 4 | Mouse (arrow), pencil and glue, as in Cubase. 1 and 4 also work in the track view |
| F | Enter the volume of the selected notes, or of new notes if none is selected |
| Right Alt | Play pattern |
| Cursor, Tab | Move, next track or next part |
| Shift + cursor left/right | Change position |
| Ctrl + cursor left/right | Move the selected parts or notes on the grid |
| Cursor with selected notes | Up/down transposes, with Shift by an octave, left/right goes to the next note |
| Alt + X | Split at the cursor |
| Del, Backspace | Delete the selection. In the pattern without a selection: clear cell, remove row |
| Return | Insert row |
| Esc | Select nothing |
| Key left of Z (`<` on German keyboards) | Note off (`===`) |

With Amiga or Ctrl: **N** new, **O** open, **S** save, **Z** undo, **Shift Z** or **Y** redo,
**X**, **C**, **V** cut, copy, paste, **D** duplicate, **A** select all, **Shift A** select nothing, **T** split, **L** samples, **I** instruments, **E** sample editor, **M** macro, **K** SID synthesizer, **Q** quit.

The arrows next to a value change it in larger steps with the right mouse button. The mouse wheel scrolls lists and views
and changes values (with a driver that follows the NewMouse standard).

## Selecting, moving, copying

Editing follows Cubase and works the same for parts, notes and drum hits, with the arrow tool.

| Action | Effect |
|---|---|
| Click | Select |
| Shift + click | Add or remove |
| Drag a frame on an empty area | Select several, with Shift in addition to the selection |
| Drag | Move the whole selection |
| Alt + drag | Copy |
| Alt + Shift + drag | Linked copy (parts only) |
| Ctrl + drag | Only sideways or only up and down |
| Ctrl + C, then Ctrl + V | Paste at the cursor. The cursor jumps behind it, so repeated Ctrl + V lines up the copies |
| Ctrl + D | Insert the same again right behind |
| `Edit > Repeat...` | Several copies in a row |

A click in the ruler or on an empty spot sets the cursor. A click on a part or a note does not move it.

**Copies are independent:** when you change one, the original stays as it is. Only copies made with Alt + Shift are linked, then a change to the
contents applies to all of them. They show a `=` at the top right. `Part > Convert to independent copy` removes the link.

**In the pattern** you mark a block of rows and tracks by dragging the mouse, with Shift + cursor up/down or with Alt + cursor keys.
The same keys apply to it, and right-click opens its menu. Pasted blocks overwrite what is there.

Undo goes back 12 steps.

## Hints

Rest the pointer on an icon or a track button for a moment to see its name and its key.

## Language

The program starts in English. `File > Settings` (the cog) switches to German and remembers the choice.

## Effects

`3xx` slide to note, `4xy` vibrato, `Axy` volume up/down, `Cxx` volume, `Exx` fine tune

## Tracks

- For selecting, moving and copying parts see [Selecting, moving, copying](#selecting-moving-copying). They fit on any track, also between
  drum tracks and normal tracks. On a track with a fixed instrument they play that instrument.
  Drag the left or right edge to shorten or extend it (up to 256 rows). The pointer turns into a double arrow where you can grab.
- Tools in the icon bar: **arrow** for everything normal, **scissors** cut where you click, **glue** joins a part with the next one
  on the same track. Scissors and glue also work on notes. Esc returns to the arrow.
- The info line at the top shows name, start, length, pitch and instrument of the selected part. All of them can be changed there.
  `Grid` applies to parts, notes and drums alike and is chosen as a note value: 1/16, 1/8, 1/4, 1/2, 1/1, 2 or 4 bars.
  One row is a sixteenth, as in a MOD at default speed.
- Parts may overlap. The one moved last is on top. Where it is empty, the lower one can be heard.
- Right-click a part for its menu, which also has the name (up to 11 characters). Double-click opens the note editor, Return opens the pattern.
  Double-click an empty spot to create a part.
- Kind of track: click the field on the left. At the top you choose between `Sample`, `Synthesizer (SID)` and `Drum track`.
  `Sample` opens the sample window, `Synthesizer` creates a SID sound right away and opens its window. You can switch at any time.
- The button with the small picture next to it shows what is on the track: a wave for a sample, a keyboard for the SID synthesizer,
  a drum for a drum track. Click it to open the matching editor, click it again to close it. If the track uses several sounds, a list appears.
- Load another sample for a track: right-click that button, or choose `Sample: load a new one` in the menu of the track.
  Other tracks that use the same sample keep it.
- Track instrument: the same field lists the instruments that are already loaded. `Per note` uses the instruments from the pattern.
  An instrument set for a part takes priority. Such parts have a dark dot at the top right.
- `Split at cursor` cuts the selected parts at the yellow cursor line.
- Width of the track column: drag its right edge, there is a handle in the ruler. Height of all tracks: drag the lower edge of a track,
  best in the number column. `View > Automatic track size` resets both.
- Undo goes back up to twelve steps.

## Mixer

F10 or the icon with the bars shows the mixer at the bottom of the window. Drag its upper edge to change the height, `As window` turns it
into a window of its own and `Dock at the bottom` brings it back.

- **Fader:** volume of the track from 0 to 100 %. Right-click sets 100 %, the mouse wheel works too. The **Master** fader is for all tracks.
- **M** mute, **S** solo, **D** delay (right-click: settings).
- **F** filter and effects for the whole track, see [Chords and effects](#chords-and-effects). Right-click switches both off.
- **L / R** side of the track. The Amiga has two channels on each side, so another track moves over in return. Only with 4 tracks,
  because with 7 and 8 tracks all tracks from 4 upwards share one channel.
- **P** pump: the track gets quieter with every bass drum and comes back. The menu sets strength, time and the sound that triggers it.
- **LED** the filter built into the Amiga. It makes all tracks sound softer. It is saved with the song and in a MOD as `E00` or `E01`.

Faders and pumping are contained in saved MOD and TFMX files. In a MOD they use the effect column, so on rows that already have
an effect a change may be missing. The LED filter does not exist in TFMX, other TFMX players ignore it.

## Inspector

F9 or the icon next to the cog shows the inspector on the left. It always belongs to the selected track and is available next to
tracks and notes, not in the pattern.

- **Channel:** volume, mute, solo and side as in the mixer.
- **Transpose:** -24 to +24 semitones for the whole track, right-click changes by an octave. The keyboard follows.
- **Shift:** plays the track a little earlier or later, in steps of 20 ms at 125 BPM.
- **Swing:** every second sixteenth or eighth comes a little later, for the whole song.
- **Effects:** the small box switches an effect on or off, a click on its name opens the settings.

Transpose, shift and swing are contained in saved files. A MOD stores shift and swing as the effect `EDx`, so a note with another
effect on the same row stays on the grid.

## Adding a track

The `+` above the tracks selects the next free track. If there is none, the tracker says why and suggests what helps, for example
two tracks whose parts never play at the same time.

## Notes

There are two ways of working. The pointer shows which one is active, the key **A** or the icon bar switches.

**Pencil:** A click places a note that fills exactly one grid cell and ends there. `Grid` in the info line sets the note length (default 1/4).
Drag the right end to make the note longer or shorter. It only sounds longer than its sample if the sample has a loop.
A track plays one note at a time, so a note ends at the next one at the latest. A sound with a loop also ends with its part.
On the keyboard a sound with a loop lasts as long as you hold the key. Clicking or stepping through
sounds only gives a short preview of about a third of a second, for long samples too. To hear more, play the sound on the keyboard.
Hold several keys to play chords: as many notes as the song has tracks (4, 7 or 8). While the song plays, only tracks that are empty or muted
are used for this, so nothing is missing from the song. During live recording you hear one note at a time, because a track holds one note at a time.
Drag a note to move it in grid steps, right-click to delete it. Hold Shift and drag to select notes with a frame.

**Mouse:** A double-click on an empty spot places a note. Selecting, moving and copying works as described above.
Both ends of a note can be dragged, the right end changes the length of all selected notes. If the part is too short for pasted notes,
it grows as long as there is room behind it. The note editor starts with this tool.
Right-click a selection for its menu:

- **Volume:** from 0 to 127, as a fixed value, louder or quieter. The formats know 16 steps, so the value is rounded to steps of 8.
- **Filter:** three low-pass and two high-pass filters. The Amiga has no filter per voice, so the tracker creates a filtered copy
  of the sample for these notes. It needs chip RAM and one of the 31 MOD instruments, and it sounds the same in every player.
  If you change the original sound, the copies follow. Filtered notes have a small dot.
- **Chord...** and **Effect...** see [Chords and effects](#chords-and-effects).

`Volume` in the info line at the top sets the volume of new notes (default 80) and is remembered. Click the number to type a value.
In a MOD a volume below 127 uses the effect column of that row. If the row already has an effect, the effect takes priority.

If a part does not fit on the screen, a scroll bar appears at the right above the value strip. Ctrl + mouse wheel scrolls as well.
Cursor up/down scrolls, with Shift by an octave.

The value strip at the bottom is available in both views. The selector above it chooses the value. Drag to paint, right-click to clear.
Each row can hold one effect. Rows that are taken show a small dot.

## Chords and effects

An Amiga channel plays one sample at a time and has no effect unit. The tracker therefore calculates a new sample from the original
one. It plays on any A1200 and in every MOD or TFMX player, without extra work for the processor.

**Chords:** select notes, right-click and choose `Chord...`: major, minor, seventh chords, sus 4, diminished, fifth or octave.
`New: play it on the keyboard...` takes your own chord: hold the keys, and it is used when you release them. A song holds 12 own chords.
Thin lines above a note show the other notes of its chord. One track is enough for a whole chord.

**Join tracks into chords:** put the same sound on two or more tracks, click the part that should stay and choose
`Part > Join tracks into chords...`. Notes that start on the same row become one chord and the other tracks become free. This cannot be undone.

**Arpeggio:** select notes that have a chord, right-click and choose `Arpeggio from the chord...`: up, down, up and down or over two octaves.
Each chord becomes a run of single notes, one per grid cell, so set `Grid` first. These are normal notes and need no extra samples.

**Effects:** chorus, distortion and reverb, each in two strengths, and a slight detuning. For single notes with `Effect...` in the right-click menu, for a whole
track with `F` in the mixer or `Sound` in the inspector. Filter, effect and chord can be combined.

**Memory:** every combination needs its own sample in chip RAM and one of the 31 instruments of a MOD. After each change the tracker shows
its size, the free chip RAM and how many MOD samples are left. If something does not fit, it says what is missing.

**Render into the samples...** in the track menu turns the result into normal instruments. The track is then free for another effect,
and the sound can be edited further in the sample editor.

## Wide stereo and ping-pong

Both use a second track on the other side. You find them in the menu of `Sound` in the inspector and of `F` in the mixer, ping-pong also in the
delay window.

- **Wide stereo:** the second track plays the same notes slightly detuned. If the track already has an effect, it plays a little later instead.
- **Ping-pong delay:** the echoes alternate between left and right. Set time and volume of the delay first.

Both tracks share their notes, so a change in one part applies to both. With 4 tracks the tracker swaps sides if the free track is on the wrong
one. With 7 and 8 tracks only tracks 2 and 3 play on the right, so one of them must be free. To undo it, delete the parts of the second track
and switch off the delay.

## Merging two tracks

`Part > Merge two tracks into one...` calculates notes that start on the same row, such as bass drum and hi-hat, into one sample.
The second track is free afterwards. A drum track with two tracks becomes one with a single track.

- Each different combination of sound, pitch and volume needs its own sample, at most 16. The tracker shows the number before it starts.
- Sounds with a loop cannot be merged, because they never end by themselves.
- A sound still ringing is cut off by the next note. Two loud sounds together become a little quieter, because one channel cannot play louder.
- This cannot be undone, so save first.

## Drum track

- To create one, click the instrument of a track on the left and choose `Drum track`. The tracker asks once for one or two tracks.
  - **1 track:** a new hit replaces the previous one.
  - **2 tracks:** two hits can sound at the same time. The second track is added automatically and the tracker distributes the hits.
    One track has to be free for this.
- You can switch at any time in the same place. Nothing is lost when going down to one track: hits that no longer sound are shown as outlines.
- Double-click a part to open the drum editor. Each of the 16 rows is a sample. Click its name to hear it. The arrow next to it
  chooses another sample, loads a new one, picks a SID drum or changes the pitch.
- With the pencil, click the grid to set or clear a hit, drag to keep painting. `Grid` sets the spacing.
- With the mouse (key A) you select hits with a frame and move them, also to another row. The right-click menu for volume and filter
  is the same as in the note editor.
- The value strip shows the hits of the selected row, for example their volume.
- The keys from Z (Y on German keyboards) play the 16 samples. While recording or entering notes they also set hits.

## Delay

The **D** button next to M and S switches the delay of a track on and off. Right-click opens its settings: time as a note value,
volume per echo and repeats. The note editor keeps showing only your own notes, the pattern view also shows the echoes.
When saving, they are written into the tracks as quieter notes and therefore work in every player. Your own notes take priority,
an echo only sounds where the track is free.

## Samples

Cursor up/down selects and plays a sample, left/right changes to the neighbouring folder (for example the next ST disk),
Backspace goes up one level to the list of drives. Return applies, Esc brings the old sample back.

### Finding samples

The right half of the sample window searches all folders at once.

- Click the search field or press **Tab**, then type a part of the name. The list gets shorter with every letter.
  Several words narrow it down further, a word can also be the name of a folder: `bass st-01`.
- The group buttons show all kicks, strings, voices and so on. They can be combined with the text. Click the button again to switch it off.
  The tracker recognizes groups by the file name, including usual short forms such as `bd`, `hh` or `str`. Names that say nothing are under `Other`.
- Cursor up/down plays the results even while you are typing. Cursor left/right changes the group, without a group it turns the page.
- **Tab** switches between typing and playing. While the field is active, the letters go into the search, otherwise they play notes.
- Esc clears the text, then leaves the field. `All` or Backspace returns to the folders.
- The first search reads all folders once, which can take a minute or more on an A1200. The list is then kept next to the program
  in `Samples.idx`. After adding samples, click `Read folders again`. To search another place, open its folder first and click the same button.
  10,000 samples need about 200 KB of memory.

### Sample editor

- Select a range with the mouse. Without a selection the commands in the second row affect the whole sample.
- `Cut`, `Copy`, `Paste`, `Crop` (keep only the selection), `Silence`
- `Fade in`, `Fade out`, `Normalize`, `Reverse`, `New instrument` (puts the selection into a free instrument)
- `Loop selection` sets the loop. Drag the arrows at the top to move its ends.
- `Undo` goes back up to eight steps. Mouse wheel or `+` and `-` zoom.
- `Tune automatically` finds the pitch of the sample and sets `Pitch` and `Fine tune` so that it fits the other sounds.
  A right-click only corrects the fine tuning and keeps the note. Drums and noises usually have no clear pitch, then nothing changes.
- `Slice to pads...` cuts a drum loop, or the selection, into pieces and puts them on free rows of the drum editor: at its hits or into 4, 8 or 16
  equal parts. The original stays as it is.
- ADSR: drag the points or set the values. Times run in steps of 20 ms up to 5 seconds.
  The note volume is kept in eight levels. A long note needs a loop in the sample.

A sample can be at most 131070 bytes long.

## SID synthesizer

`Instrument > SID synthesizer` (Amiga K or the chip in the icon bar) creates C64 sounds as samples.

- 256 sounds in six groups: Bass, Lead, Pad, Arp, Pluck, Drums. Cursor up/down changes and plays the sound, left/right changes the group.
- Knobs: drag up or down with the mouse or use the mouse wheel. Right-click restores the preset value.
- Waveforms: triangle, saw, pulse, noise and two combinations. Plus a second voice, ring modulation, sync, arpeggios and three filters.
- `Random` rolls a sound from the selected group, `As new instrument` creates a copy.
- A new sound goes into a free instrument. It is a normal sample and plays in every MOD player. The knob settings are stored
  in the file as well, until it is saved with another program. Editing the sample in the sample editor separates it from its settings.
- On an A1200 without an accelerator, calculating a sound takes one to two and a half seconds.

## Recording

`*` or the red button starts playback and recording. Notes you play land on the nearest row of the selected track, releasing the key
ends the note. In the note and drum editors you record into the open part. `*` ends recording while the song keeps playing,
Space stops both.

## Loop

The bar at the very top of the track and note views sets the loop: drag to set the range, move its ends or its middle,
click it to switch it on and off, right-click to clear it. Playback continues and only jumps back at the end of the loop.

## Tempo

The tempo is shown at the bottom in BPM, from 32 to 255. New songs start at 120. The arrows change it by 1, with the right mouse button by 10.
Click the number to type a value. In a MOD it becomes the command `Fxx`, in a TFMX file the tempo in the header.
Envelopes and vibrato follow the same clock. Other programs play 7-track TFMX at the right tempo only between 55 and 183 BPM.

## Memory display

The top right corner shows how much chip and fast RAM is in use. From 85 percent on the bar turns red. A click shows the free KB.
Samples are always kept in chip RAM because Paula can only play from there. On narrow screens only chip RAM is shown, a click shows both.

## Modes and formats

| Mode | Save as |
|---|---|
| 4 tracks | TFMX or MOD (M.K.) |
| 7 tracks | TFMX (7-voice mode) |
| 8 tracks | MOD (8CHN) |

With 7 or more tracks, track 4 and up are mixed in software onto one Paula channel, at a rate from 11 to 28 kHz.
When you switch to fewer tracks, the others are only hidden.

MOD has no sound macros. Envelopes and volumes are therefore calculated when saving and written as volume commands, one value per row.
Vibrato from the sample editor is lost in a MOD, vibrato in the pattern (`4xy`) is kept.
MOD supports 31 instruments and the notes C-1 to B-3, other notes are moved by octaves.

`File > Open` also loads foreign MODs with 4 or 8 tracks. Notes, samples, the initial tempo, position jumps and the effects 3, 4, A and C
are imported.

## Resolution

Settings (the cog) or `View > Resolution`: the list shows all 256-color modes of the graphics card from 640x480 up and the Amiga chipset.
The screen changes at once. `Save` remembers the choice, `Use` keeps it until you quit. Without an answer it reverts after 10 seconds.

## Macro editor

Click a row and change the command or its parameters in hexadecimal. Return inserts a row, Del removes it, Tab plays a test note,
Esc closes. Without a custom macro, the sample editor creates the macro automatically. Clicking `Custom macro` goes back to that.
Sample addresses count from the start of the sample.

## Foreign TFMX songs

`File > Open` converts foreign songs (`mdat.*` with the matching `smpl.*`) into patterns, always the first subsong.
The macros are kept. The original is not changed unless you save under the same name.

## Limits

- Drums and delay are stored in a MOD as normal notes. Simple Tracker also keeps the settings in the file,
  other programs drop them when saving.
- Songs with parts longer than 64 rows can only be edited again with v0.9 or later, all others also with v0.8
- 127 instruments, 400 parts, 128 positions of 64 rows
- TFMX: at most 127 different sections (track × position), MOD: at most 100 patterns
- Random and SID macro commands are stored but not played
- Importing: one effect per row, very long songs are shortened
