# Simple Tracker

Musik-Tracker für den Amiga, der TFMX-Dateien schreibt (`mdat.name` + `smpl.name`).
Bedienung wie ProTracker, graue Oberfläche im FastTracker-Stil, dazu eine Spuransicht
mit Blöcken und einer Lautstärke-Leiste unter den Noten.

Kickstart 2.0 oder neuer, ab 68000. Getestet im Emulator: A1200, 2 MB Chip, 8 MB Fast, Kickstart 3.1.
Das fertige Programm liegt in `bin/SimpleTracker`.

## Tasten

| Taste | Funktion |
|---|---|
| Y–M / Q–P | Noten (untere / obere Oktave) |
| F1–F3 | Oktave |
| F6–F10 | Zeile 0, 16, 32, 48, 63 |
| Leertaste | Stop / Edit an und aus |
| Cursor, Tab | bewegen, nächste Spur |
| Shift + Cursor links/rechts | Position wechseln |
| Entf, Backspace, Return | löschen, Zeile zurück, Zeile einfügen |
| Taste links neben Y (<) | Note loslassen (`===`) |
| rechte Amiga / rechte Alt | Song / Pattern spielen |

Rechte Maustaste auf `-` und `+` ändert in Zehnerschritten. Klick auf einen Spurkopf schaltet die Spur stumm.

## Effekte

`3xx` zur Note gleiten, `4xy` Vibrato, `Axy` lauter/leiser, `Cxx` Lautstärke, `Exx` Feinstimmung

## Spuransicht

Block anklicken = auswählen, ziehen = verschieben, mit Shift = kopieren, Doppelklick = Pattern öffnen.
Unten die Lautstärke jeder Note mit der Maus ziehen.

## 7 Stimmen

Der Knopf `7 STIMMEN` schaltet von 4 auf 7 Spuren. Spur 4 bis 7 werden per Software auf einen
Paula-Kanal gemischt (17,5 kHz ab 68020, 8 kHz auf dem 68000), wie beim 7-Stimmen-Modus von TFMX.

## Makro-Editor

Seite `MAKRO`: Zeile anklicken und Befehl oder Parameter hexadezimal ändern. Return fügt eine Zeile ein,
Entf löscht sie, Tab spielt eine Probenote, Esc beendet. Ohne eigenes Makro erzeugt die Seite `KLANG` das Makro
automatisch. Ein Klick auf `EIGEN > AUTOMATIK` kehrt dahin zurück. Sample-Adressen zählen ab Anfang des Samples.

## Fremde TFMX-Songs

`SONG LADEN` setzt fremde Songs (`mdat.*` mit passender `smpl.*`) in Patterns um, immer den ersten Subsong.
Die Makros bleiben erhalten. Das Original wird nicht verändert, solange man nicht unter demselben Namen speichert.

## Grenzen

- 127 Instrumente, 128 Positionen, höchstens 127 verschiedene Spur-Patterns pro Song beim Speichern
- Zufalls- und SID-Makrobefehle werden gespeichert, aber nicht abgespielt
- Beim Import: ein Effekt pro Zeile, Songs mit BPM-Tempo werden auf 50 Hz gerundet, sehr lange Songs gekürzt

## Bauen

`sh src/build.sh` (braucht `gcc-m68k-linux-gnu` und `python3`)
