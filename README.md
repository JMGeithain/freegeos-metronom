# Metronom 1.1.5 für FreeGEOS

**Hilfe neu gesetzt (2. Januar 2027):** Inhaltsverzeichnis mit eingerückten blauen Pfeilen, Schrift und Abstände wie in den Originalhilfen. Die Taste F1 und das Fragezeichen öffnen sie wie bisher. Am Programm ändert sich nichts, es genügt, `fertig/METRONOM.000` nach `USERDATA\HELP` zu kopieren. Der Text steht in `hilfe/metronom.txt`, gebaut wird mit
`python3 tools/hilfe.py hilfe/metronom.txt "Metronom Hilfe" fertig/METRONOM.000`.

**Version 1.1.5 (2. Januar 2027):** F1 öffnet jetzt wirklich die Hilfeseite zur sichtbaren Ansicht (Analog oder Digital), nicht mehr nur das Inhaltsverzeichnis. Dafür trägt das Programm das Thema kurz vorher an der Ansicht ein (`ATTR_GEN_HELP_CONTEXT`) und benutzt denselben Weg wie das Fragezeichen, statt `HelpSendHelpNotification()` zu rufen.

**Version 1.1.4 (29. Dezember 2026):** Blauer Fortschrittsbalken der digitalen Ansicht flackerfrei auch bildschirmfüllend: Er wird nicht mehr bei jeder Breitenänderung erst dunkel gelöscht und dann blau übermalt, sondern wächst nur als neuer blauer Streifen; nur beim Taktwechsel wird der alte Füllstand einmal dunkel übermalt. Das ist zugleich weniger Zeichenarbeit je Tick, Takt und Glocke bleiben wie in 1.1.3.

**Version 1.1.3 (29. Dezember 2026):** Info-Logo mit `GSEndString()` (keine Schraffur mehr beim wiederholten Info-Öffnen unter ISUI) und Fenster frei skalierbar/maximierbar (bildschirmfüllend, Metronomfeld wächst stufenlos mit). **1.1.3:** Glocke auf der Eins wieder zuverlässig, gleichmäßiger Takt auch bildschirmfüllend (Timer wird vor dem Zeichnen neu bestellt, Pendel nur jeden zweiten Tick gemalt, fällige Schläge werden vollständig nachgeführt).

**Version 1.1.1 (28. Dezember 2026):** Im Info-Fenster steht jetzt zusätzlich „Programmiert mit Hilfe von KI (Muse, ChatGPT und Claude)“. Sonst unverändert gegenüber 1.1.

Metronom für FreeGEOS (PC/GEOS 2.x und neuer) mit echten Klack-Geräuschen
und einer Glocke auf der Eins – umschaltbar zwischen einem **analogen
Holz-Metronom** (Mälzel-Pyramide mit schwingendem Pendel) und einer
**digitalen Ansicht** nach dem Vorbild der Metronom-Apps fürs iPhone, aber
im PC/GEOS-Stil (graues Fenster, Bedienleiste mit GEOS-Knöpfen, LCD-Felder
statt komplett schwarzem Hintergrund).

![Analog](bilder/analog.png) ![Digital](bilder/digital.png)

*(Bildschirmfotos aus FreeGEOS, VGA 16 Farben)*

**Neu in 1.1:** Das Pendel der analogen Ansicht wird doppelt gepuffert
(HugeBitmap, siehe Technik). In 1.0 flackerte es dort, wo der Stab hin-
und hergeht; mit der Doppelpufferung ist das weg – auf dem Zielsystem
bestätigt.

## Installation

`fertig/metronom.geo` (oder die Fehlerprüf-Version `metronomec.geo`) in den
Ordner `WORLD` der FreeGEOS-Installation kopieren und im GeoManager
**Metronom** öffnen.

Dazu die echte Hilfe `fertig/METRONOM.000` (Langname „Metronom Hilfe“) in den Ordner `USERDATA\HELP` kopieren. Dann öffnen F1 und
das „?“ in der Titelleiste die Hilfe mit den Seiten TOC, Analog und
Digital; die Themennamen im TOC sind anklickbar.

## Bedienung

**Bedienleiste** unter dem Bild: *Tempo* (30–250), *Takt* (1/4 … 7/4,
3/8 … 12/8), *Unterteilung* (Viertel, Achtel, Triolen, Sechzehntel),
*Tippen* (Tempo vorklopfen) und *Start/Stopp*.

**Analog:** Oben die Tempobezeichnung (Grave … Prestissimo), auf dem Schild
das Tempo. Das Laufgewicht steht wie beim echten Metronom auf der Skala
(oben langsam, unten schnell); ein Klick in die Skala verschiebt es. Im
Sockel: Taktart, aktueller Schlag und die Taktlampe (rot bei der Glocke) –
ein Klick auf die Lampe startet/stoppt.

**Digital:** LCD-Anzeige mit Tempo in Sieben-Segment-Ziffern, Taktart und
Unterteilung als Notenzeichen. Darunter das Schlagfeld: eine Spalte je
Schlag, drei Stufen (Glocke / betont / normal, leer = stumm) – ein Klick
stellt die Stufe ein. Fortschrittsbalken im Takt, Laufzeit und Taktzähler.

**Menü Klang:** *Mechanisch (Klack und Glocke)*, *Holzblock*,
*Elektronisch (Piep)*; *Glocke auf der Eins*; Ausgabe über die
*Soundkarte (echte Klänge)* oder *Synthesizer / PC-Lautsprecher*. Ohne
Soundkarte mit Sample-Wiedergabe ist der erste Punkt ausgegraut.

**Tastatur:** Leertaste/Enter Start/Stopp, `+` `-` und Pfeile ±1,
Bild auf/ab ±10, `T` Tippen, F1 Hilfe zur Ansicht.

Alle Einstellungen (auch die Betonungen) stehen beim nächsten Start wieder
da (GEOS.INI, Abschnitt `[Metronom]`).

## Technik

- **Genaues Tempo:** gezählt wird mit `TimerGetCount()` (60 Ticks/s) und
  einem Rest-Akkumulator (3600 Einheiten = eine Unterteilung). Bei 120 BPM
  kommen in 60 s genau 121 Klicks, bei 97 BPM mit Triolen 292 – ohne
  Weglaufen, auch wenn ein Bild einmal länger braucht.
- **Zwei Threads:** Das Metronomfeld (`Content`) läuft im UI-Thread und
  zeichnet das Pendel; die Klänge spielt der Prozess-Thread
  (`MSG_MP_PLAY`). Wenn die Soundkarte kurz blockiert, schwingt das Pendel
  trotzdem weiter.
- **Klänge:** 12 Klänge als 8-Bit-PCM (11025 Hz, zusammen 11 KB) in den
  Ressourcen `SoundMech`, `SoundHolz` und `SoundElek`, erzeugt von `tools/gen_data.py` (Klack = Rauschstoß
  mit zwei Resonanzen, Glocke = unharmonische Teiltöne). Zum Anhören liegen
  sie als WAV in `tools/klaenge`. Ein Klang wird auf 80 % des Abstands bis
  zum nächsten Klick gekürzt, weil die Soundkarte nacheinander spielt.
  Ohne Soundkarte: Synthesizer-Noten (`IP_WOODBLOCK`, `IP_TINKLE_BELL`,
  `IP_LEAD_SQUARE`), auf dem PC-Lautsprecher kurze Töne.
- **Pendel:** A · cos(π · Lage im Schlag), Ausschlag 16°, Sinustabelle in
  halben Grad (`mdata.goh`). Gezeichnet wird mit GEOS-Funktionen
  (`GrFillPolygon`, `GrDrawLine` mit Linienbreite, `GrFillEllipse`).
  Damit es nicht flackert, ist der Gehäuse-Körper doppelt gepuffert:
  Er wird erst in eine bleibende HugeBitmap (201 × 205 Punkte, in der
  Clipboard-VM-Datei) gezeichnet und dann mit einem einzigen
  `GrDrawHugeBitmap()` am Stück auf den Bildschirm gegeben. Die Bitmap
  folgt der Farbtiefe (`BMF_4BIT` bei 16 Farben, `BMF_24BIT` bei
  Echtfarben) und wird beim Schließen freigegeben; schlägt das Anlegen
  fehl, wird wie früher direkt gezeichnet.
- Bei 16 Farben (z. B. VGA) wird gleich „16 Farben“ gewählt.
- „Info über Metronom“ im Menü Datei mit Möllerjaner-Logo, wie beim
  Rechner. Die Hilfe ist eine echte, compilierte FreeGEOS-Hilfe
  „Metronom Hilfe“ (`fertig/METRONOM.000` nach `USERDATA\HELP`),
  erzeugt aus `hilfe/metronom.txt` (Quelle, bleibt im Repo).
- Quelltext nur einmal, im GEOS-Zeichensatz in ASCII-Schreibweise
  (`\x8a` in C-Strings, ae/oe/ue in Kommentaren). Alle sichtbaren Texte
  liegen in `StringsUI` und lassen sich im ResEdit übersetzen.
- Programmsymbol (Holz-Metronom auf durchsichtigem Grund) von
  `tools/make_icon.py`; das große Symbol liegt als
  `icon/metronom-64x40.pcx` für den Icon-Editor bereit.

## Getestet

Im echten FreeGEOS (CI-latest, Dez. 2026) in DOSBox mit Sound Blaster 16
und VGA 640 × 480: beide Ansichten, Klicks im Abstand von 0,6 s und
Glocke alle 2,4 s bei 100 BPM im 4/4-Takt (Tonaufnahme ausgewertet).

Die echte Hilfe `METRONOM.000` wurde am 25. Dezember 2026 in FreeGEOS
unter Basebox (800 × 600) geprüft: Programm nach `WORLD`, Hilfe nach
`USERDATA\HELP`, F1 öffnet den TOC mit korrekten Umlauten, der Link
„Analog“ öffnet die Themenseite (`bilder/hilfe-toc.png`,
`bilder/hilfe-analog.png`, farbkorrigiert). Die Digital-Seite ist in
der Datei enthalten, wurde aber nicht eigens angeklickt. Programmdatei
und Version (1.1) sind unverändert; nur die Hilfe kam dazu.

Die Doppelpufferung des Pendels (HugeBitmap, siehe Technik) wurde am
15.12.2026 in FreeGEOS unter Basebox geprüft, mit beiden Versionen
(`metronom.geo` und `metronomec.geo`): Pendel in mehreren Stellungen
sauber gezeichnet, Farbwechsel 16 Farben ↔ Echtfarben während des Laufs,
Tempoänderung, Digital-Ansicht, Start/Stopp, Schließen und Wiederöffnen
ohne Absturz oder Bildartefakte. Der Retest auf dem Zielsystem am
15.12.2026 hat bestätigt: Da flackert nichts mehr.

## Bauen

GitHub baut bei jedem Hochladen automatisch (Actions → *Bauen*, die
`.geo`-Dateien liegen dort als Download). Von Hand mit dem FreeGEOS-SDK aus
[bluewaysw/pcgeos](https://github.com/bluewaysw/pcgeos):

```
copy Metronom %LOCAL_ROOT%\Appl\Metronom
cd %LOCAL_ROOT%\Appl\Metronom
mkmf
pmake depend
pmake                (metronomec.geo)
pmake metronom.geo   (normale Version)
```

## Prüfstand

`test/` übersetzt den C-Teil mit gcc gegen nachgebildete GEOS-Funktionen,
prüft Tempo, Unterteilungen, Betonungen, Tippen, Tasten und Mausklicks und
malt beide Ansichten als PNG (`test/out`):

```
cd test
python3 mkharness.py && gcc -o harness main.c && ./harness && python3 render.py
```

2026 © Johannes Möller, Syhra – Apache-Lizenz 2.0
