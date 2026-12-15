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

## Grenzen

- 4 Spuren, 31 Instrumente, 128 Positionen, höchstens 127 verschiedene Spur-Patterns pro Song
- Fremde TFMX-Songs lassen sich nicht öffnen. Das Raster für die Bearbeitung steckt als Anhang in der mdat-Datei.

## Bauen

`sh src/build.sh` (braucht `gcc-m68k-linux-gnu` und `python3`)
