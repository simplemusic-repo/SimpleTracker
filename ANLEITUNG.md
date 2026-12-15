# Simple Tracker: Anleitung

[Zurück zur Startseite](README.md)

## Tasten

| Taste | Funktion |
|---|---|
| Y–M / Q–P | Noten (untere / obere Oktave) |
| F1–F3 | Oktave |
| F4, F5 | Spuren, Noten |
| Strg + Z | zurücknehmen (Spuren, Noten, Werte) |
| F6–F10 | Zeile 0, 16, 32, 48, 63 |
| Leertaste | Stop / Edit an und aus |
| Cursor, Tab | bewegen, nächste Spur |
| Shift + Cursor links/rechts | Position wechseln |
| Entf, Backspace, Return | löschen, Zeile zurück, Zeile einfügen |
| Taste links neben Y (<) | Note loslassen (`===`) |
| rechte Amiga / rechte Alt | Song / Pattern spielen |

Rechte Maustaste auf `-` und `+` ändert in Zehnerschritten.

## Effekte

`3xx` zur Note gleiten, `4xy` Vibrato, `Axy` lauter/leiser, `Cxx` Lautstärke, `Exx` Feinstimmung

## Drei Ansichten

Pattern, `SPUREN` (F4) und `NOTEN` (F5). Derselbe Knopf noch einmal führt zurück zum Pattern.

### Spuren

Freie Parts auf einer Zeitleiste. Die Aufteilung in Patterns passiert unsichtbar beim Abspielen und Speichern.

- Part ziehen = verschieben, zeilengenau, auch auf eine andere Spur. Mit Shift beim Loslassen = kopieren.
  Am linken oder rechten Rand ziehen = kürzen oder verlängern (bis 64 Zeilen).
- `RASTER` links im Panel stellt ein, auf wie viele Zeilen Parts einrasten (1 bis 64).
- Parts dürfen sich überlappen. Der zuletzt bewegte liegt oben. Wo er leer ist, klingt der untere durch.
- Rechtsklick auf einen Part öffnet ein Feld für seinen Namen (bis 11 Zeichen). Return übernimmt, Esc bricht ab. Kopien behalten den Namen.
- `PART-TON` links verschiebt den gewählten Part in Halbtönen.
- Doppelklick auf einen Part öffnet ihn im Noten-Editor, Return im Pattern. Doppelklick ins Leere = neuer Part.
- Instrument der Spur: ganz links auf den Namen klicken und eins der geladenen Samples wählen. Es gilt für alle Noten der Spur.
  `je Note` nimmt wieder die Instrumente aus dem Pattern, zum Beispiel für Schlagzeug.
- Instrument eines Parts: Feld unten links unter dem Werte-Dropdown, auch im Noten-Editor. Es geht vor dem der Spur,
  `=SPUR` hebt es auf. Parts mit eigenem Instrument haben oben rechts einen grünen Punkt.
- `TEILEN` schneidet an der gelben Marke (Klickstelle). Kopien teilen sich den Inhalt, `TRENNEN` macht einen Part unabhängig.
- `POS.x2` verdoppelt die aktuelle Position auf allen Spuren.
- `ZOOM`: links klicken = größer, rechts = kleiner. Balken unter den Spuren = scrollen. Strg + Cursor schiebt den Part im Raster.
- `M` und `S` links: Mute und Solo je Spur. In der Pattern-Ansicht: Spurkopf links anklicken = Mute, rechts = Solo.
- `ZURUECK` oder Strg+Z nimmt bis zu zwölf Schritte zurück.

### Noten

Links klicken setzt eine Note. Der Balken zeigt, wie lange sie klingt: bis zur nächsten Note, bis Note-aus oder bis zum Ende des Parts.
Der Balken lässt sich überall anfassen und in Zeit und Tonhöhe verschieben. Am rechten Ende ziehen ändert die Länge, rechts klicken löscht.
Ein kurzer Klick auf den Balken hinter dem gelben Anfang setzt dort eine neue Note mit gleicher Tonhöhe.
Cursor hoch/runter scrollt, mit Shift um eine Oktave, Tab springt zum nächsten Part. Strg+Z geht auch hier.

### Werte-Leiste

Unten in beiden Ansichten. Das Dropdown links unten wählt den Wert: Lautstärke, Tonhöhe, Instrument,
Feinstimmung, Gleiten, Vibrato-Tempo, Vibrato-Tiefe, Ein-/Ausblenden, Lautstärke-Effekt.
Links ziehen malt, rechts ziehen löscht. Pro Zeile ist ein Effekt möglich, belegte Zeilen sind mit einem kleinen Punkt markiert.

## Modus und Formate

Der Knopf `MODUS` wählt die Spurzahl:

| Modus | Speichern als |
|---|---|
| 4 Spuren | TFMX oder MOD (M.K.), Auswahl bei `SPEICHERN` |
| 7 Spuren | TFMX (7-Stimmen-Modus) |
| 8 Spuren | MOD (8CHN) |

Ab 7 Spuren werden Spur 4 und höher per Software auf einen Paula-Kanal gemischt (17,5 kHz ab 68020, 8 kHz auf dem 68000).
Beim Wechsel auf weniger Spuren werden die übrigen nur ausgeblendet.

MOD kennt keine Klang-Makros. Abklingen, Ausklingen und Lautstärken werden deshalb beim Speichern ausgerechnet und als
Lautstärke-Befehle geschrieben. Vibrato aus der Seite `KLANG` geht im MOD verloren, Vibrato im Pattern (`4xy`) bleibt.
MOD kann 31 Instrumente und die Noten C-1 bis B-3, andere Noten werden oktaviert.

`SONG LADEN` öffnet auch fremde MODs mit 4 oder 8 Spuren. Übernommen werden Noten, Samples, Grundtempo, Positionssprünge und die Effekte 3, 4, A und C.

## Makro-Editor

Seite `MAKRO`: Zeile anklicken und Befehl oder Parameter hexadezimal ändern. Return fügt eine Zeile ein,
Entf löscht sie, Tab spielt eine Probenote, Esc beendet. Ohne eigenes Makro erzeugt die Seite `KLANG` das Makro
automatisch. Ein Klick auf `EIGEN > AUTOMATIK` kehrt dahin zurück. Sample-Adressen zählen ab Anfang des Samples.

## Fremde TFMX-Songs

`SONG LADEN` setzt fremde Songs (`mdat.*` mit passender `smpl.*`) in Patterns um, immer den ersten Subsong.
Die Makros bleiben erhalten. Das Original wird nicht verändert, solange man nicht unter demselben Namen speichert.

## Grenzen

- 127 Instrumente, 400 Parts, 128 Positionen zu 64 Zeilen
- TFMX: höchstens 127 verschiedene Abschnitte (Spur × Position), MOD: höchstens 100 Patterns
- Zufalls- und SID-Makrobefehle werden gespeichert, aber nicht abgespielt
- Beim Import: ein Effekt pro Zeile, Songs mit BPM-Tempo werden auf 50 Hz gerundet, sehr lange Songs gekürzt
