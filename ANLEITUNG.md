# Simple Tracker: Anleitung

[Zurück zur Startseite](README.md) · [English manual](MANUAL.md)

## Tasten

| Taste | Funktion |
|---|---|
| Y–M / Q–P | Noten (untere / obere Oktave) |
| F1, F2 | Oktave tiefer, höher |
| F3, F4, F5 | Pattern, Spuren, Noten |
| F6–F10 | Zeile 0, 16, 32, 48, 63 im Pattern (F6–F8 auch im Noten-Editor) |
| F9 | Inspektor ein und aus (im Pattern Shift + F9) |
| F10 | Mischpult ein und aus (im Pattern Shift + F10) |
| Enter (Ziffernblock), rechte Amiga | Song abspielen |
| 0 (Ziffernblock) | Stopp |
| A | zwischen Stift und Maus umschalten, im Noten- und Drum-Editor |
| 1, 8, 4 | Maus (Pfeil), Stift und Kleber, wie in Cubase. 1 und 4 gehen auch in der Spuransicht |
| F | Lautstärke der ausgewählten Noten eingeben, ohne Auswahl die der neuen Noten |
| rechte Alt | Pattern abspielen |
| Leertaste | Start und Stopp, wie in Cubase |
| `*` | Aufnahme an und aus |
| `/` (Ziffernblock) | Loop an und aus |
| Shift + Leertaste | Noten im Stand eingeben |
| Shift + Mausrad | waagerecht zoomen |
| Strg + Mausrad | zoomen, im Noten-Editor waagerecht scrollen |
| Cursor, Tab | bewegen, nächste Spur oder nächster Part |
| Shift + Cursor links/rechts | Position wechseln |
| Strg + Cursor links/rechts | ausgewählte Parts oder Noten im Raster schieben |
| Cursor bei ausgewählten Noten | hoch/runter transponiert, mit Shift um eine Oktave, links/rechts springt zur nächsten Note |
| Alt + X | am Cursor teilen |
| Entf, Backspace | Auswahl löschen, im Pattern ohne Auswahl: Zelle leeren, Zeile zurück |
| Return | Zeile einfügen |
| Esc | Auswahl aufheben |
| Taste links neben Y (<) | Note loslassen (`===`) |

Mit Amiga oder Strg: **N** neu, **O** öffnen, **S** speichern, **Z** zurücknehmen, **Shift Z** oder **Y** wiederherstellen,
**X**, **C**, **V** ausschneiden, kopieren, einfügen, **D** duplizieren, **A** alles auswählen, **Shift A** nichts, **T** teilen, **L** Samples, **I** Instrumente, **E** Sample-Editor, **M** Makro, **K** SID-Synthesizer, **Q** beenden.

Die Pfeile an den Wertfeldern ändern mit der rechten Maustaste in größeren Schritten. Das Mausrad scrollt Listen und Ansichten
und ändert Wertfelder (Treiber nach dem NewMouse-Standard).

## Auswählen, schieben, kopieren

Das Bearbeiten folgt Cubase und geht bei Parts, Noten und Drum-Schlägen gleich, mit dem Pfeil als Werkzeug.

| Aktion | Wirkung |
|---|---|
| Klick | auswählen |
| Shift + Klick | dazunehmen oder herausnehmen |
| Rahmen auf leerer Fläche ziehen | mehrere auswählen, mit Shift zusätzlich zur Auswahl |
| Ziehen | die ganze Auswahl verschieben |
| Alt + Ziehen | kopieren |
| Alt + Shift + Ziehen | verknüpfte Kopie (nur Parts) |
| Strg + Ziehen | nur waagerecht oder nur senkrecht |
| Strg + C, dann Strg + V | an der Cursorstelle einfügen. Der Cursor springt dahinter, mehrmals Strg + V reiht die Kopien aneinander |
| Strg + D | direkt dahinter noch einmal einsetzen |
| `Bearbeiten > Wiederholen...` | mehrere Kopien hintereinander |

Den Cursor setzt ein Klick ins Lineal oder auf eine leere Stelle. Ein Klick auf einen Part oder eine Note verschiebt ihn nicht.

**Kopien sind eigenständig:** Änderst du eine, bleibt das Original, wie es ist. Nur mit Alt + Shift gezogene Kopien sind verknüpft, dann gilt jede
Änderung am Inhalt für alle. Sie tragen rechts oben ein `=`. `Part > In eigenständige Kopie umwandeln` löst die Verknüpfung.

**Im Pattern** markiert Ziehen mit der Maus, Shift + Cursor hoch/runter oder Alt + Cursortasten einen Block über Zeilen und Spuren.
Für ihn gelten dieselben Tasten, Rechtsklick öffnet das Menü. Eingefügte Blöcke überschreiben, was dort steht.

Rückgängig reicht 12 Schritte weit zurück.

## Hinweise

Bleibt der Mauszeiger kurz auf einem Icon oder Spurknopf stehen, erscheinen Name und Taste.

## Sprache

Das Programm startet auf Englisch. `File > Settings` (Zahnrad) schaltet unter `Language` auf Deutsch um und merkt sich das.

## Effekte

`3xx` zur Note gleiten, `4xy` Vibrato, `Axy` lauter/leiser, `Cxx` Lautstärke, `Exx` Feinstimmung

## Spuren

- Parts auswählen, verschieben und kopieren: siehe [Auswählen, schieben, kopieren](#auswählen-schieben-kopieren). Sie gehen auf jede Spur,
  auch zwischen Drumspuren und normalen Spuren. Auf einer Spur mit festem Instrument klingen sie mit diesem.
  Am linken oder rechten Rand ziehen = kürzen oder verlängern (bis 256 Zeilen). Wo man anfassen kann, wird der Mauszeiger zum Doppelpfeil.
- Werkzeuge in der Iconleiste: **Pfeil** für alles Normale, **Schere** schneidet an der Klickstelle, **Kleber** verbindet einen Part
  mit dem nächsten auf derselben Spur. Schere und Kleber gehen auch bei Noten. Esc schaltet zurück auf den Pfeil.
- Die Infozeile oben zeigt Name, Start, Länge, Tonhöhe und Instrument des gewählten Parts, alles dort änderbar.
  `Raster` gilt für Parts, Noten und Drums gemeinsam und wird als Notenwert gewählt: 1/16, 1/8, 1/4, 1/2, 1/1, 2 oder 4 Takte.
  Eine Zeile ist ein Sechzehntel, wie in einem MOD mit Standardtempo.
- Parts dürfen sich überlappen. Der zuletzt bewegte liegt oben. Wo er leer ist, klingt der untere durch.
- Rechtsklick auf einen Part öffnet sein Menü, dort auch der Name (bis 11 Zeichen). Doppelklick = Noten-Editor, Return = Pattern. Doppelklick ins Leere = neuer Part.
- Art der Spur: links auf das Feld klicken. Ganz oben stehen `Sample`, `Synthesizer (SID)` und `Drumspur`.
  `Sample` öffnet das Sample-Fenster, `Synthesizer` legt gleich einen SID-Klang an und öffnet sein Fenster. Umschalten geht jederzeit.
- Der Knopf mit dem kleinen Bild daneben zeigt, was auf der Spur liegt: Welle = Sample, Tastatur = SID-Synthesizer, Trommel = Drumspur.
  Ein Klick öffnet den passenden Editor, noch ein Klick schließt ihn. Liegen mehrere Klänge auf der Spur, erscheint eine Liste.
- Neues Sample für eine Spur laden: Rechtsklick auf diesen Knopf oder `Sample: neues laden` im Menü der Spur.
  Andere Spuren, die dasselbe Sample benutzen, behalten es.
- Instrument der Spur: Dasselbe Feld listet die schon geladenen Instrumente. `je Note` nimmt die Instrumente aus dem Pattern, zum Beispiel für Schlagzeug.
  Das Instrument eines Parts geht vor. Solche Parts haben oben rechts einen dunklen Punkt.
- `Am Cursor teilen` schneidet die ausgewählten Parts an der gelben Cursorlinie.
- Breite der Spurspalte: am rechten Rand ziehen, oben im Lineal ist ein Anfasser. Höhe aller Spuren: die Unterkante einer Spur ziehen,
  am besten in der Nummernspalte. `Ansicht > Spurhöhe und -breite automatisch` stellt beides zurück.
- Zurücknehmen geht bis zu zwölf Schritte.

## Mischpult

F10 oder das Symbol mit den Balken blendet das Mischpult unten ein. Am oberen Rand ziehen ändert die Höhe, `Als Fenster` macht ein eigenes
Fenster daraus, `Unten einblenden` holt es zurück.

- **Regler:** Lautstärke der Spur von 0 bis 100 %. Rechtsklick setzt 100 %, das Mausrad geht auch. **Gesamt** regelt alle Spuren.
- **M** stumm, **S** solo, **D** Delay (Rechtsklick: Einstellungen).
- **F** Filter und Effekte für die ganze Spur, siehe [Akkorde und Effekte](#akkorde-und-effekte). Rechtsklick schaltet beides ab.
- **L / R** Seite der Spur. Der Amiga hat zwei Kanäle je Seite, deshalb wechselt dafür eine andere Spur hinüber. Das geht nur mit 4 Spuren,
  weil sich bei 7 und 8 Spuren alle ab Spur 4 einen Kanal teilen.
- **P** Pumpen: Die Spur wird bei jeder Bassdrum leiser und kommt wieder. Im Menü stehen Stärke, Zeit und der auslösende Klang.
- **LED** der eingebaute Filter des Amiga. Er macht alle Spuren weicher, wird mit dem Song gespeichert und im MOD als `E00` oder `E01`.

Regler und Pumpen stecken auch in gespeicherten MOD- und TFMX-Dateien. Im MOD belegen sie die Effektspalte, auf Zeilen mit einem anderen
Effekt kann eine Änderung deshalb fehlen. Den LED-Filter kennt TFMX nicht, andere TFMX-Player beachten ihn nicht.

## Inspektor

F9 oder das Symbol neben dem Zahnrad blendet links den Inspektor ein. Er gehört immer zur gewählten Spur. Es gibt ihn neben Spuren
und Noten, nicht im Pattern.

- **Kanal:** Lautstärke, stumm, solo und Seite wie im Mischpult.
- **Transponieren:** -24 bis +24 Halbtöne für die ganze Spur, Rechtsklick ändert um eine Oktave. Die Klaviatur klingt mit.
- **Versatz:** spielt die Spur etwas früher oder später, bei 125 BPM in Schritten von 20 ms.
- **Swing:** Jede zweite Sechzehntel oder Achtel kommt etwas später, für den ganzen Song.
- **Effekte:** Das Kästchen schaltet einen Effekt ein oder aus, ein Klick auf den Namen öffnet die Einstellung.

Transponierung, Versatz und Swing stecken auch in gespeicherten Dateien. Im MOD sind Versatz und Swing der Effekt `EDx`, eine Note mit einem
anderen Effekt auf derselben Zeile bleibt deshalb im Raster.

## Spur hinzufügen

Das `+` über den Spuren wählt die nächste freie Spur. Gibt es keine, sagt der Tracker warum, und was hilft, zum Beispiel zwei Spuren, deren
Parts nie gleichzeitig spielen.

## Noten

Es gibt zwei Arbeitsweisen. Der Mauszeiger zeigt, welche an ist, die Taste **A** oder die Iconleiste schaltet um.

**Stift:** Klicken setzt eine Note, die genau ein Rasterfeld füllt und an dessen Ende aufhört. `Raster` in der Infozeile stellt die Notenlänge ein
(voreingestellt 1/4). Am rechten Ende ziehen macht die Note länger oder kürzer. Länger als das Sample klingt sie nur, wenn es eine
Schleife hat. Auf einer Spur klingt immer nur eine Note, deshalb endet sie spätestens an der nächsten. Klänge mit Schleife enden außerdem
mit ihrem Part. Auf der Tastatur klingen sie, solange die Taste gedrückt ist. Beim Anklicken und Suchen
gibt es nur einen kurzen Ton von etwa einer Drittelsekunde, auch bei langen Samples. Länger hören geht auf der Tastatur.
Mehrere Tasten zusammen ergeben Akkorde: so viele Töne, wie der Song Spuren hat (4, 7 oder 8). Läuft der Song, werden dafür nur leere oder
stumme Spuren benutzt, damit im Song nichts fehlt. Bei der Live-Aufnahme klingt immer nur ein Ton, weil eine Spur nur einen Ton zugleich hat.
Anfassen und ziehen verschiebt in Rasterschritten, Rechtsklick löscht. Mit Shift ziehen wählt Noten mit einem Rahmen aus.

**Maus:** Doppelklick auf eine leere Stelle setzt eine Note. Auswählen, verschieben und kopieren geht wie oben beschrieben.
Beide Enden einer Note lassen sich ziehen, am rechten Ende ändert sich die Länge aller ausgewählten Noten. Reicht der Part beim Einfügen nicht,
wird er länger, solange dahinter Platz ist. Damit startet der Noten-Editor.
Rechtsklick auf die Auswahl öffnet ihr Menü:

- **Lautstärke:** 0 bis 127, als fester Wert, lauter oder leiser. Die Formate kennen 16 Stufen, der Wert wird deshalb auf Achterschritte gerundet.
- **Filter:** drei Tiefpass- und zwei Hochpassfilter. Der Amiga hat keinen Filter je Stimme, deshalb legt der Tracker für diese Noten
  eine gefilterte Kopie des Samples an. Sie braucht Chip-RAM und eines der 31 MOD-Instrumente und klingt in jedem Player gleich.
  Änderst du den ursprünglichen Klang, ziehen die Kopien nach. Gefilterte Noten haben einen kleinen Punkt.
- **Akkord...** und **Effekt...** siehe [Akkorde und Effekte](#akkorde-und-effekte).

`Laut` oben in der Infozeile ist die Lautstärke neuer Noten (voreingestellt 80), der Tracker merkt sie sich. Klick auf die Zahl = Wert eintippen.
In einem MOD belegt eine Lautstärke unter 127 die Effektspalte der Zeile. Steht dort schon ein Effekt, geht der Effekt vor.

Passt ein Part nicht ganz ins Bild, erscheint über der Werteleiste rechts ein Rollbalken, Strg + Mausrad scrollt ebenfalls.
Cursor hoch/runter scrollt, mit Shift um eine Oktave.

Die Werteleiste unten gibt es in beiden Ansichten. Das Auswahlfeld darüber bestimmt den Wert. Ziehen malt, Rechtsklick löscht.
Pro Zeile ist ein Effekt möglich, belegte Zeilen haben einen kleinen Punkt.

## Akkorde und Effekte

Ein Amiga-Kanal spielt immer nur ein Sample und hat kein Effektgerät. Der Tracker rechnet deshalb aus dem Original ein neues Sample.
Das läuft auf jedem A1200 und in jedem MOD- und TFMX-Player, ohne zusätzliche Arbeit für den Prozessor.

**Akkorde:** Noten auswählen, Rechtsklick, `Akkord...`: Dur, Moll, Septakkorde, Sus 4, vermindert, Quinte oder Oktave.
Der unterste Eintrag übernimmt einen eigenen Akkord von der Klaviatur: Tasten halten, beim Loslassen gilt er. Ein Song fasst 12 eigene Akkorde.
Dünne Linien über der Note zeigen die übrigen Töne. Für einen ganzen Akkord reicht eine Spur.

**Spuren zu Akkorden zusammenfassen:** Denselben Klang auf zwei oder mehr Spuren legen, den Part anklicken, der bleiben soll, und im Menü
`Part` den Befehl zum Zusammenfassen wählen. Noten auf derselben Zeile werden ein Akkord, die anderen Spuren werden frei.
Das lässt sich nicht zurücknehmen.

**Arpeggio:** Noten mit Akkord auswählen, Rechtsklick, `Arpeggio aus dem Akkord...`: aufwärts, abwärts, auf und ab oder über zwei Oktaven.
Aus jedem Akkord wird eine Folge einzelner Noten, eine je Rasterfeld. Also vorher `Raster` einstellen. Es sind normale Noten ohne zusätzliche Samples.

**Effekte:** Chorus, Verzerrung und Hall, jeweils in zwei Stärken, dazu eine leichte Verstimmung. Für einzelne Noten mit `Effekt...` im Rechtsklick-Menü, für eine ganze
Spur mit `F` im Mischpult oder `Klang` im Inspektor. Filter, Effekt und Akkord lassen sich kombinieren.

**Speicher:** Jede Kombination braucht ein eigenes Sample im Chip-RAM und eines der 31 Instrumente eines MOD. Nach jeder Änderung zeigt der
Tracker die Größe, das freie Chip-RAM und wie viele MOD-Samples noch frei sind. Passt etwas nicht, sagt er, was fehlt.

**In die Samples einrechnen...** im Menü der Spur macht aus dem Ergebnis normale Instrumente. Danach ist die Spur frei für einen weiteren
Effekt, und der Klang lässt sich im Sample-Editor weiter bearbeiten.

## Breites Stereo und Ping-Pong

Beides nutzt eine zweite Spur auf der anderen Seite. Es steht im Menü von `Klang` im Inspektor und von `F` im Mischpult, Ping-Pong auch im
Delay-Fenster.

- **Breites Stereo:** Die zweite Spur spielt dieselben Noten leicht verstimmt. Hat die Spur schon einen Effekt, spielt sie stattdessen etwas später.
- **Ping-Pong-Delay:** Die Echos wechseln zwischen links und rechts. Zeit und Lautstärke des Delays vorher einstellen.

Beide Spuren teilen sich die Noten, eine Änderung gilt also für beide. Mit 4 Spuren tauscht der Tracker die Seiten, wenn die freie Spur auf der
falschen liegt. Mit 7 und 8 Spuren spielen rechts nur Spur 2 und 3, eine davon muss frei sein. Zum Entfernen die Parts der zweiten Spur löschen
und das Delay ausschalten.

## Zwei Spuren in eine rechnen

`Part > Zwei Spuren in eine rechnen...` macht aus Noten auf derselben Zeile, etwa Bassdrum und HiHat, ein gemeinsames Sample.
Danach ist die zweite Spur frei. Eine Drumspur mit zwei Spuren kommt dann mit einer aus.

- Jede Kombination aus Klang, Tonhöhe und Lautstärke braucht ein eigenes Sample, höchstens 16. Der Tracker nennt die Zahl, bevor er anfängt.
- Klänge mit Schleife gehen nicht, weil sie nie von selbst aufhören.
- Klingt ein Ton noch, schneidet die nächste Note ihn ab. Zwei laute Klänge zusammen werden etwas leiser, weil ein Kanal nicht lauter kann.
- Das lässt sich nicht zurücknehmen, also vorher speichern.

## Drumspur

- Anlegen: links auf das Instrument der Spur klicken, dann `Drumspur` wählen. Der Tracker fragt einmal nach einer oder zwei Spuren.
  - **1 Spur:** Ein neuer Schlag löst den vorigen ab.
  - **2 Spuren:** Zwei Schläge können gleichzeitig klingen. Die zweite Spur kommt von selbst dazu, der Tracker verteilt die Schläge.
    Dafür muss eine Spur frei sein.
- Umstellen geht jederzeit an derselben Stelle. Beim Wechsel auf eine Spur geht nichts verloren: Schläge, die nicht mehr klingen, erscheinen als Rahmen.
- Doppelklick auf einen Part öffnet den Drum-Editor. Jede der 16 Zeilen ist ein Sample. Klick auf den Namen spielt es, der Pfeil daneben
  wählt ein anderes, lädt ein neues oder ändert die Tonhöhe.
- Mit dem Stift setzt oder löscht ein Klick ins Raster einen Schlag, Ziehen malt weiter. `Raster` bestimmt den Abstand beim Malen.
- Mit der Maus (Taste A) wählst du Schläge per Rahmen aus und verschiebst sie, auch in eine andere Zeile.
  Das Rechtsklick-Menü für Lautstärke und Filter ist dasselbe wie im Noten-Editor.
- Die Werteleiste unten zeigt die Schläge der gewählten Zeile, zum Beispiel ihre Lautstärke.
- Tasten ab Y spielen die 16 Samples. Bei eingeschalteter Eingabe setzen sie auch Schläge.

## Delay

Der Knopf **D** neben M und S schaltet das Delay der Spur an und aus. Rechtsklick öffnet die Einstellungen: Zeit als Notenwert,
Lautstärke je Echo und Wiederholungen. Im Noten-Editor bleiben nur die eigenen Noten stehen, die Pattern-Ansicht zeigt auch die Echos.
Beim Speichern werden sie als leisere Noten in die Spuren geschrieben und klingen deshalb in jedem Player. Eigene Noten haben Vorrang,
ein Echo klingt nur, wo die Spur frei ist.

## Samples

Cursor hoch/runter wählt und spielt ein Sample, links/rechts wechselt in den Nachbarordner (zum Beispiel die nächste ST-Disk),
Backspace geht eine Ebene höher, bis zur Liste der Laufwerke. Return übernimmt, Esc holt das alte Sample zurück.

### Samples suchen

Die rechte Hälfte des Sample-Fensters durchsucht alle Ordner auf einmal.

- Ins Suchfeld klicken oder **Tab** drücken und einen Teil des Namens tippen. Die Liste wird mit jedem Buchstaben kürzer.
  Mehrere Wörter grenzen weiter ein, ein Wort darf auch der Ordnername sein: `bass st-01`.
- Die Gruppen-Knöpfe zeigen alle Bassdrums, Streicher, Stimmen und so weiter und lassen sich mit dem Text kombinieren.
  Noch ein Klick schaltet die Gruppe wieder aus. Erkannt werden sie am Dateinamen, auch an Kürzeln wie `bd`, `hh` oder `str`.
  Nichtssagende Namen stehen unter `Sonstige`.
- Cursor hoch/runter spielt die Treffer, auch während des Tippens. Links/rechts wechselt die Gruppe, ohne Gruppe wird geblättert.
- **Tab** wechselt zwischen Tippen und Spielen. Ist das Feld aktiv, landen die Buchstaben in der Suche, sonst spielen sie Noten.
- Esc leert den Text und verlässt danach das Feld. `Alle` oder Backspace führt zurück zu den Ordnern.
- Die erste Suche liest einmal alle Ordner ein, das kann auf einem A1200 eine Minute oder länger dauern. Danach liegt die Liste
  als `Samples.idx` neben dem Programm. Nach neuen Samples auf `Ordner neu einlesen` klicken. Soll woanders gesucht werden,
  erst den Ordner dort öffnen, dann denselben Knopf drücken. 10.000 Samples brauchen etwa 200 KB Speicher.

### Sample-Editor

- Mit der Maus einen Bereich markieren. Ohne Markierung wirken die Befehle der zweiten Reihe auf das ganze Sample.
- `Ausschneiden`, `Kopieren`, `Einfügen`, `Zuschneiden` (nur die Auswahl behalten), `Stille`
- `Einblenden`, `Ausblenden`, `Voll aussteuern`, `Umkehren`, `Neues Instrument` (Auswahl in ein freies Instrument legen)
- `Auswahl als Schleife` setzt die Schleife. Ihre beiden Enden lassen sich oben an den Pfeilen ziehen.
- `Rückgängig` nimmt bis zu acht Schritte zurück. Mausrad oder `+` und `-` zoomen.
- `Automatisch stimmen` erkennt die Tonhöhe des Samples und stellt Tonhöhe und Feinstimmung so ein, dass es zu den anderen Klängen passt.
  Rechtsklick korrigiert nur die Feinstimmung und behält den Ton. Drums und Geräusche haben meist keine klare Tonhöhe, dann ändert sich nichts.
- `Auf Pads zerteilen...` schneidet einen Drum-Loop oder die Auswahl in Stücke und legt sie auf freie Zeilen des Drum-Editors: an den Anschlägen
  oder in 4, 8 oder 16 gleiche Teile. Das Original bleibt, wie es ist.
- ADSR: Punkte ziehen oder Werte einstellen. Die Zeiten laufen in Schritten von 20 ms bis 5 Sekunden.
  Die Anschlagstärke der Note bleibt in acht Stufen erhalten. Eine lange Note braucht eine Schleife im Sample.

Ein Sample kann höchstens 131070 Bytes lang sein.

## Aufnahme

`*` oder der rote Knopf startet Wiedergabe und Aufnahme. Gespielte Tasten landen auf der nächstgelegenen Zeile der gewählten Spur,
Loslassen beendet die Note. Im Noten- und Drum-Editor wird in den geöffneten Part aufgenommen. `*` beendet die Aufnahme, der Song läuft
weiter, die Leertaste stoppt beides.

## Loop

Die Leiste ganz oben über Spuren und Noten legt den Loop fest: ziehen setzt den Bereich, die Enden und die Mitte lassen sich verschieben,
ein Klick darauf schaltet ihn an und aus, Rechtsklick löscht ihn. Die Wiedergabe läuft dabei weiter und springt erst am Loop-Ende zurück.

## SID-Synthesizer

`Instrument > SID-Synthesizer` (Amiga K oder der Chip in der Iconleiste) erzeugt C64-Klänge als Samples.

- 256 Klänge in sechs Gruppen: Bass, Lead, Pad, Arp, Pluck, Drums. Cursor hoch/runter wechselt und spielt den Klang, links/rechts die Gruppe.
- Drehregler: mit der Maus nach oben oder unten ziehen oder Mausrad, Rechtsklick stellt den Wert des Presets wieder her.
- Wellenformen: Dreieck, Säge, Puls, Rauschen und zwei Mischformen. Dazu zweite Stimme, Ringmodulation, Sync, Arpeggios und drei Filter.
- `Zufall` würfelt einen Klang aus der gewählten Gruppe, `Als neues Instrument` legt eine Kopie an.
- Ein neuer Klang kommt in ein freies Instrument. Er ist ein normales Sample und läuft in jedem MOD-Player. Die Reglerstellungen stehen
  zusätzlich in der Datei, solange sie nicht mit einem anderen Programm gespeichert wird. Schneiden im Sample-Editor trennt sie vom Klang.
- Auf einem A1200 ohne Turbokarte dauert das Rechnen eines Klangs ein bis zweieinhalb Sekunden.

## Speicheranzeige

Ganz oben rechts steht, wie viel Prozent von Chip- und Fast-RAM belegt sind, ab 85 Prozent wird der Balken rot. Ein Klick zeigt die freien KB.
Samples liegen immer im Chip-RAM, weil Paula nur von dort abspielen kann. Auf schmalen Bildschirmen steht dort nur das Chip-RAM,
der Klick zeigt beides.

## Tempo

Unten steht das Tempo in BPM, von 32 bis 255, neue Songs beginnen mit 120. Die Pfeile ändern es um 1, mit der rechten Maustaste um 10.
Ein Klick auf die Zahl öffnet die Eingabe. Im MOD wird daraus der Befehl `Fxx`, im TFMX das Tempo im Kopf der Datei.
Hüllkurven und Vibrato laufen im selben Takt mit. TFMX mit 7 Spuren spielen andere Programme nur zwischen 55 und 183 BPM im richtigen Tempo.

## Modus und Formate

| Modus | Speichern als |
|---|---|
| 4 Spuren | TFMX oder MOD (M.K.) |
| 7 Spuren | TFMX (7-Stimmen-Modus) |
| 8 Spuren | MOD (8CHN) |

Ab 7 Spuren werden Spur 4 und höher per Software auf einen Paula-Kanal gemischt, einstellbar von 11 bis 28 kHz.
Beim Wechsel auf weniger Spuren werden die übrigen nur ausgeblendet.

MOD kennt keine Klang-Makros. Hüllkurven und Lautstärken werden deshalb beim Speichern ausgerechnet und als
Lautstärke-Befehle geschrieben, ein Wert pro Zeile. Vibrato aus dem Sample-Editor geht im MOD verloren, Vibrato im Pattern (`4xy`) bleibt.
MOD kann 31 Instrumente und die Noten C-1 bis B-3, andere Noten werden oktaviert.

`Datei > Öffnen` lädt auch fremde MODs mit 4 oder 8 Spuren. Übernommen werden Noten, Samples, Grundtempo, Positionssprünge und die Effekte 3, 4, A und C.

## Auflösung

Einstellungen (Zahnrad) oder `Ansicht > Auflösung`: Die Liste zeigt alle Auflösungen der Grafikkarte mit 256 Farben ab 640x480 und den
Amiga-Chipsatz. Das Bild wechselt sofort. `Speichern` merkt sich die Wahl, `Benutzen` gilt bis zum Beenden. Ohne Antwort geht es nach
10 Sekunden zurück.

## Makro-Editor

Zeile anklicken und Befehl oder Parameter hexadezimal ändern. Return fügt eine Zeile ein, Entf löscht sie, Tab spielt eine Probenote,
Esc schließt. Ohne eigenes Makro erzeugt der Sample-Editor das Makro automatisch. Ein Klick auf `Eigenes Makro` kehrt dahin zurück.
Sample-Adressen zählen ab Anfang des Samples.

## Fremde TFMX-Songs

`Datei > Öffnen` setzt fremde Songs (`mdat.*` mit passender `smpl.*`) in Patterns um, immer den ersten Subsong.
Die Makros bleiben erhalten. Das Original wird nicht verändert, solange man nicht unter demselben Namen speichert.

## Grenzen

- Drums und Delay stehen im MOD als normale Noten. Simple Tracker merkt sich die Einstellungen zusätzlich in der Datei,
  andere Programme lassen sie beim Speichern weg.
- Songs mit Parts über 64 Zeilen lassen sich erst ab v0.9 wieder bearbeiten, alle anderen auch mit v0.8
- 127 Instrumente, 400 Parts, 128 Positionen zu 64 Zeilen
- TFMX: höchstens 127 verschiedene Abschnitte (Spur × Position), MOD: höchstens 100 Patterns
- Zufalls- und SID-Makrobefehle werden gespeichert, aber nicht abgespielt
- Beim Import: ein Effekt pro Zeile, sehr lange Songs gekürzt
