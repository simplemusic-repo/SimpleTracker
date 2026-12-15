# Simple Tracker

**Ein Tracker für den Amiga, der sich wie ein Sequencer bedienen lässt.**
Freie Parts auf einer Zeitleiste, eine Klavierrolle mit Werte-Leiste, ein Sample-Editor mit ADSR und trotzdem scrollende Patterns.
Läuft auf Grafikkarten (Picasso96) in jeder Auflösung ab 640x480 und auf dem Amiga-Chipsatz.

![Spuransicht mit sieben Spuren und benannten Parts](docs/spuren.png)

## Auf einen Blick

| | |
|---|---|
| **Spuren** | Parts frei verschieben, kopieren, kürzen, teilen, überlappen lassen und benennen |
| **Noten** | Klavierrolle mit der Maus, darunter Lautstärke, Tonhöhe, Vibrato und mehr |
| **SID** | C64-Synthesizer mit 256 Klängen, Ergebnis ist ein normales Sample |
| **Drums** | Eigener Drum-Editor mit 16 Samples, ein oder zwei Schläge gleichzeitig |
| **Tempo** | 32 bis 255 BPM, Raster in Notenwerten von 1/16 bis 4 Takte |
| **Delay** | Pro Spur zuschaltbar, landet als echte Noten im Song |
| **Pattern** | Scrollende Patterns und Noteneingabe wie im ProTracker |
| **Samples** | Durchhören mit den Pfeiltasten, schneiden, blenden, Schleifen setzen, ADSR-Hüllkurve |
| **Formate** | TFMX (4 und 7 Stimmen), MOD (4 und 8 Spuren), beides laden und speichern |
| **System** | Kickstart 2.0 und 68020 oder neuer, Grafikkarte empfohlen |

## Spuransicht

Parts liegen frei auf der Zeitleiste, auch krumm und übereinander. Die Aufteilung in Patterns erledigt der Tracker unsichtbar.

- **Ziehen** verschiebt einen Part, mit **Shift** wird kopiert. An den Rändern ziehen kürzt oder verlängert, bis 256 Zeilen.
- **Schere** und **Kleber** in der Iconleiste schneiden und verbinden Parts und Noten.
- **Rechtsklick** gibt einem Part einen Namen, zum Beispiel Break oder FX.
- Links bekommt jede Spur ihr Instrument, dazu **M** (stumm) und **S** (solo).
- Breite und Höhe der Spuren lassen sich mit der Maus ziehen.

## Noten-Editor

Ein Doppelklick auf einen Part öffnet die Klavierrolle. Klicken setzt eine Note, die genau ein Rasterfeld füllt, ziehen verschiebt sie, am rechten Ende ziehen
ändert die Länge, Rechtsklick löscht. Die Leiste darunter zeigt einen von neun Werten zum Malen mit der Maus.

![Noten-Editor mit Klavierrolle und Lautstärke](docs/noten.png)

## Drumspur

Jede Spur lässt sich in eine Drumspur verwandeln. Links stehen die Samples, ein Klick setzt den Schlag, Ziehen malt weiter.
Wahlweise nutzt sie eine Spur oder zwei, dann klingen Bassdrum und HiHat gleichzeitig. Das Verteilen erledigt der Tracker.

![Drum-Editor mit Bassdrum, Snare und HiHat](docs/drums.png)

## Delay

Mit dem Knopf **D** bekommt eine Spur ein Echo mit einstellbarer Zeit, Lautstärke und Anzahl. Es wird beim Speichern als echte Noten
geschrieben und klingt damit auch als MOD in jedem Player.

## Samples durchhören und bearbeiten

Im Sample-Fenster wechseln die Pfeiltasten hoch und runter das Sample, links und rechts den Ordner. Man hört es sofort,
auch im laufenden Song. `Abbrechen` holt das alte Sample zurück.

![Sample-Fenster mit markiertem Sample und Wellenform](docs/samples.png)

Der Sample-Editor schneidet, kopiert und blendet Bereiche, setzt Schleifen und legt Ausschnitte als neues Instrument ab.
Die ADSR-Hüllkurve wird direkt an den Punkten gezogen und als TFMX-Makro gespeichert.

![Sample-Editor mit Auswahl und ADSR-Kurve](docs/sample-editor.png)

## SID-Synthesizer

Ein eigenes Fenster im Stil eines Plugins macht C64-Klänge: Bässe, Leads, Flächen, Arpeggios, Plucks und Drums. Die Pfeiltasten schalten
durch 256 Klänge, die Drehregler verändern sie. Heraus kommt ein normales Sample, das in jedem MOD läuft.

![SID-Synthesizer mit Presetliste und Drehreglern](docs/sid.png)

## Patterns und Makros

Wer lieber tippt, nimmt die Pattern-Ansicht. Jedes Instrument lässt sich außerdem als TFMX-Makro Befehl für Befehl bearbeiten.

![Pattern-Ansicht mit sieben Spuren](docs/pattern.png)

## Menüs, Farben, Auflösung

Alle Funktionen stehen im Menü, die Dateifunktionen und Fenster zusätzlich in der Iconleiste.

![Geöffnetes Menü Part](docs/menue.png)

In den Einstellungen gibt es sieben Farbschemen, die Mischrate und die Auflösung. Sie wechselt sofort, auch während der Song läuft.

![Farbschema Graphit mit den Einstellungen](docs/setup.png)

## Loslegen

1. Den Ordner [`bin`](bin) auf den Amiga kopieren und `SimpleTracker` per Icon starten.
2. In der Iconleiste das Sample-Fenster öffnen und ein Sample wählen. Ein Ordner `ST-XX` neben dem Programm oder auf `SYS:` öffnet sich von selbst.
3. In der Spuransicht ins Leere doppelklicken und Noten setzen.
4. Unten auf Abspielen klicken. Songs landen im Ordner `Songs` neben dem Programm.

Tasten, Effekte, Makros und Grenzen stehen in der **[Anleitung](ANLEITUNG.md)**.

## Stand

Version 0.12. Getestet im Emulator: als A1200 mit Kickstart 3.1 auf dem Chipsatz, mit Picasso96 (uaegfx) und unter AROS.
Auf echter Hardware noch nicht getestet. Mit Grafikkarte sollten zu den 2 MB Chip-RAM einige MB Fast-RAM vorhanden sein.

## Selbst bauen

`sh src/build.sh` (braucht `gcc-m68k-linux-gnu` und `python3`). Hinweise zu den Schriften: [`src/SCHRIFTEN.txt`](src/SCHRIFTEN.txt)
