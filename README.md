# Simple Tracker

**Ein Tracker für den Amiga, der sich wie ein Sequencer bedienen lässt.**
Freie Parts auf einer Zeitleiste, Klavierrolle, Drum-Editor und ein C64-Synthesizer, dazu klassische scrollende Patterns.
Läuft auf Grafikkarten mit Picasso96 und auf dem Amiga-Chipsatz. Songs lassen sich als **MOD** und **TFMX** speichern.

![Spuransicht mit sieben Spuren, Loop-Leiste und laufender Wiedergabe](docs/spuren.png)

[Anleitung](ANLEITUNG.md) · [Programm](bin) · [Versionen](docs/Release/README.md)

## Alle Funktionen

| Bereich | Das geht |
|---|---|
| **Spuren** | 4, 7 oder 8 Spuren. Parts verschieben, kopieren, kürzen, verlängern, überlappen lassen und benennen |
| **Werkzeuge** | Schere und Kleber für Parts und Noten, zwölf Schritte zurück |
| **Noten** | Klavierrolle mit der Maus, darunter neun Werte zum Malen, etwa Lautstärke und Vibrato |
| **Drums** | Drum-Editor mit 16 Samples, ein oder zwei Schläge gleichzeitig |
| **SID** | C64-Synthesizer mit 256 Klängen und Drehreglern |
| **Delay** | Echo pro Spur, wird als echte Noten gespeichert |
| **Samples** | Durchhören mit den Pfeiltasten, schneiden, blenden, Schleifen, ADSR-Hüllkurve |
| **Pattern** | Scrollende Patterns mit Tastatureingabe wie im ProTracker |
| **Aufnahme** | Live mitspielen, die Notenlänge wird mit aufgenommen |
| **Tempo** | 32 bis 255 BPM, Raster von 1/16 bis 4 Takte |
| **Loop** | Eigene Leiste, lässt sich bei laufender Wiedergabe setzen |
| **Zoom** | Shift + Mausrad in Spuren und Noten |
| **Formate** | MOD mit 4 und 8 Spuren, TFMX mit 4 und 7 Stimmen, beides laden und speichern |
| **Oberfläche** | Sieben Farbschemen, frei wählbare Auflösung, Anzeige für Chip- und Fast-RAM |

## Spuransicht

Parts liegen frei auf der Zeitleiste, auch übereinander. Die Aufteilung in Patterns erledigt der Tracker unsichtbar.

- **Ziehen** verschiebt einen Part, mit **Shift** wird kopiert. An den Rändern wird er kürzer oder länger, bis 256 Zeilen.
- **Schere** und **Kleber** in der Iconleiste schneiden und verbinden.
- Links hat jede Spur ihr Instrument, dazu **M** (stumm), **S** (solo) und **D** (Delay).
- In der **Loop-Leiste** darüber zieht man den Bereich auf, der wiederholt wird.

## Noten-Editor

Ein Doppelklick auf einen Part öffnet die Klavierrolle. Klicken setzt eine Note, die genau ein Rasterfeld füllt, ziehen verschiebt sie,
am rechten Ende ziehen ändert die Länge, Rechtsklick löscht. Die Leiste darunter zeigt einen von neun Werten zum Malen mit der Maus.

![Noten-Editor mit Klavierrolle und Lautstärke](docs/noten.png)

## Drumspur

Jede Spur lässt sich in eine Drumspur verwandeln. Links stehen die Samples, ein Klick setzt den Schlag, ziehen malt weiter.
Sie nutzt wahlweise eine Spur oder zwei. Mit zwei Spuren klingen Bassdrum und HiHat gleichzeitig, das Verteilen erledigt der Tracker.

![Drum-Editor mit Bassdrum, Snare und HiHat](docs/drums.png)

## SID-Synthesizer

Ein eigenes Fenster im Stil eines Plugins macht C64-Klänge in sechs Gruppen: Bass, Lead, Pad, Arp, Pluck und Drums.
Die Pfeiltasten schalten durch 256 Klänge, die Drehregler verändern Pulsbreite, Filter, Hüllkurve und mehr.
Heraus kommt ein normales Sample, das in jedem MOD-Player läuft.

![SID-Synthesizer mit Presetliste und Drehreglern](docs/sid.png)

## Delay

Mit dem Knopf **D** bekommt eine Spur ein Echo mit einstellbarer Zeit, Lautstärke und Anzahl. Beim Speichern wird es in echte,
leisere Noten umgesetzt und klingt damit auch als MOD in jedem Player.

![Delay-Einstellungen einer Spur, darüber eine Drumspur mit zwei Stimmen](docs/delay.png)

## Samples durchhören und bearbeiten

Im Sample-Fenster wechseln die Pfeiltasten hoch und runter das Sample, links und rechts den Ordner. Man hört es sofort,
auch im laufenden Song. `Abbrechen` holt das alte Sample zurück.

![Sample-Fenster mit markiertem Sample und Wellenform](docs/samples.png)

Der Sample-Editor schneidet, kopiert und blendet Bereiche, setzt Schleifen und legt Ausschnitte als neues Instrument ab.
Die ADSR-Hüllkurve wird direkt an den Punkten gezogen.

![Sample-Editor mit Wellenform und ADSR-Kurve](docs/sample-editor.png)

## Patterns und Makros

Wer lieber tippt, nimmt die Pattern-Ansicht. Jedes Instrument lässt sich außerdem als TFMX-Makro Befehl für Befehl bearbeiten.

![Pattern-Ansicht mit sieben Spuren](docs/pattern.png)

## Menüs, Farben, Auflösung

Fast alle Funktionen stehen im Menü, die wichtigsten zusätzlich in der Iconleiste.

![Geöffnetes Menü Ansicht](docs/menue.png)

In den Einstellungen gibt es sieben Farbschemen, die Mischrate und die Auflösung. Sie wechselt sofort, auch während der Song läuft.

![Einstellungen mit Farbschemen, Mischrate und Auflösung](docs/setup.png)

## Wichtige Tasten

| Taste | Funktion |
|---|---|
| Leertaste | Start und Stopp |
| `*` | Aufnahme |
| `/` (Ziffernblock) | Loop an und aus |
| F3, F4, F5 | Pattern, Spuren, Noten |
| Shift + Mausrad | Zoom |
| Amiga oder Strg + L, E, K | Samples, Sample-Editor, SID-Synthesizer |
| Amiga oder Strg + Z | Zurücknehmen |

Alle Tasten, Effekte und Grenzen stehen in der **[Anleitung](ANLEITUNG.md)**.

## Voraussetzungen

- Kickstart 2.0 und ein 68020 oder neuer
- Grafikkarte mit Picasso96 empfohlen, ab 640x480 mit 256 Farben. Ohne Karte läuft der Tracker in 640x512 auf dem Chipsatz.
- Samples liegen im Chip-RAM. Mit Grafikkarte sollten zu 2 MB Chip-RAM einige MB Fast-RAM vorhanden sein.

## Loslegen

1. Den Ordner [`bin`](bin) auf den Amiga kopieren und `SimpleTracker` per Icon starten.
2. Das Sample-Fenster öffnen und ein Sample wählen, oder im SID-Synthesizer einen Klang aussuchen.
   Ein Ordner `ST-XX` neben dem Programm oder auf `SYS:` öffnet sich von selbst.
3. In der Spuransicht ins Leere doppelklicken. Dann den neuen Part doppelklicken und Noten setzen.
4. Mit der Leertaste abspielen. Songs landen im Ordner `Songs` neben dem Programm.

## Stand

Version 0.12. Getestet im Emulator: als A1200 mit Kickstart 3.1 auf dem Chipsatz, mit Picasso96 (uaegfx) und unter AROS.
Auf echter Hardware noch nicht getestet. Was sich geändert hat, steht unter [Versionen](docs/Release/README.md).

## Selbst bauen

`sh src/build.sh` (braucht `gcc-m68k-linux-gnu` und `python3`). Hinweise zu den Schriften: [`src/SCHRIFTEN.txt`](src/SCHRIFTEN.txt)
