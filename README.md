# Simple Tracker

**Ein Tracker für den Amiga, der sich wie ein Sequencer bedienen lässt.**
Freie Parts auf einer Zeitleiste, eine Klavierrolle mit Werte-Leiste und trotzdem scrollende Patterns wie im ProTracker.
Speichert TFMX mit 4 oder 7 Stimmen und normale MODs mit 4 oder 8 Spuren.

![Spuransicht mit sieben Spuren, Parts und Lautstärke-Leiste](docs/spuren.png)

## Auf einen Blick

| | |
|---|---|
| **Spuren** | Parts zeilengenau verschieben, kopieren, kürzen, teilen und überlappen lassen |
| **Noten** | Klavierrolle mit der Maus, darunter Lautstärke, Tonhöhe, Vibrato und mehr |
| **Pattern** | Scrollende Patterns und Noteneingabe wie im ProTracker |
| **Instrumente** | Samples laden (RAW und IFF 8SVX), je Spur oder je Part zuweisen, eigene TFMX-Makros |
| **Formate** | TFMX (4 und 7 Stimmen), MOD (4 und 8 Spuren), beides laden und speichern |
| **System** | Kickstart 2.0 oder neuer, ab 68000 |

## Spuransicht

Parts liegen frei auf der Zeitleiste, auch krumm und übereinander. Wo der obere Part leer ist, klingt der untere durch.
Die Aufteilung in Patterns erledigt der Tracker unsichtbar beim Abspielen und Speichern.

- **Ziehen** verschiebt einen Part, mit **Shift** wird kopiert. An den Rändern ziehen kürzt oder verlängert.
- **Rechtsklick** gibt einem Part einen Namen, zum Beispiel Break oder FX.
- **M** und **S** schalten jede Spur stumm oder solo.
- **Strg + Z** nimmt bis zu zwölf Schritte zurück.

Ganz links bekommt jede Spur ihr Instrument: auf den Namen klicken, Sample auswählen, fertig.

![Auswahl des Instruments für eine Spur](docs/instrument.png)

## Noten-Editor

Ein Doppelklick auf einen Part öffnet die Klavierrolle. Links klicken setzt eine Note. Ihr Balken lässt sich überall
anfassen und verschieben, am rechten Ende ziehen ändert die Länge, rechts klicken löscht.
Unten links lässt sich für genau diesen Part ein anderes Instrument wählen.

![Noten-Editor mit Klavierrolle und Lautstärke](docs/noten.png)

Die Leiste unter den Noten zeigt einen von neun Werten. Das Dropdown wählt, welchen: Lautstärke, Tonhöhe, Instrument,
Feinstimmung, Gleiten, Vibrato-Tempo, Vibrato-Tiefe, Ein-/Ausblenden oder Lautstärke-Effekt. Mit der Maus ziehen malt die Werte.

![Dropdown mit den neun Werten](docs/werte.png)

## Patterns und Makros

Wer lieber tippt, nimmt die Pattern-Ansicht. Sie zeigt dieselbe Musik mit 4, 7 oder 8 Spuren nebeneinander.
Auf der Seite `MAKRO` lässt sich jedes Instrument als TFMX-Makro Befehl für Befehl bearbeiten.

![Pattern-Ansicht mit sieben Spuren, rechts der Makro-Editor](docs/pattern.png)

## Farben und Klang

`SETUP` bietet sechs Farbschemen (drei dunkle, drei hellere) und die Mischrate für 7 und 8 Spuren, von 11 bis 28 kHz.
Beides bleibt gespeichert.

![Noten-Editor im Farbschema Graphit, rechts die Einstellungen](docs/setup.png)

## Formate

Der Knopf `MODUS` legt fest, mit wie vielen Spuren gearbeitet wird:

| Modus | Speichern als |
|---|---|
| 4 Spuren | TFMX oder MOD |
| 7 Spuren | TFMX |
| 8 Spuren | MOD |

## Loslegen

1. [`bin/SimpleTracker`](bin/SimpleTracker) auf den Amiga kopieren und in der Shell starten.
2. `SAMPLES` anklicken und ein Sample laden. Liegt ein Ordner `SYS:ST-XX` auf der Platte, öffnet er sich automatisch.
3. `SPUREN` anklicken, ins Leere doppelklicken und Noten setzen.
4. `SONG >` spielt ab, `SPEICHERN` legt den Song im Ordner `Songs` neben dem Programm ab.

Tasten, Effekte, Makro-Editor und Grenzen stehen in der **[Anleitung](ANLEITUNG.md)**.

## Stand

Version 0.6. Getestet im Emulator als A1200 mit 2 MB Chip, 8 MB Fast und Kickstart 3.1, auf echter Hardware noch nicht.

## Selbst bauen

`sh src/build.sh` (braucht `gcc-m68k-linux-gnu` und `python3`)
