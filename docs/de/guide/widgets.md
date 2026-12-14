# Integrierte Widgets

DeskVitals wird mit sechs nativen integrierten Widgets ausgeliefert, die jeweils das Erstellen mehrerer Instanzen unterstützen (sie lassen sich gleichzeitig an verschiedenen Positionen platzieren und mit dem lokalen Rechner oder unterschiedlichen Remote-Servern verknüpfen). Im System Tray und im Widget-Titel wird standardmäßig der Dateiname der Instanz angezeigt (z. B. `Status_1`, `Traffic_1`, `Disk_1`, `Table_1`); wird über **Umbenennen** im Kontextmenü oder in der Konfigurationsdatei ein `"Name"` festgelegt, hat der benutzerdefinierte Name Vorrang.

---

## 1. Status-Widget (`Status`)

Ideal als dauerhafte Statusleiste auf dem Desktop oder am Rand der Taskleiste, verknüpft mit einer **einzelnen Datenquelle**.

### Drei visuelle Stile

Wechseln Sie jederzeit über das Kontextmenü **Stil** zwischen den Ansichten:

- **Standard (HUD-Leiste)**: Adaptive horizontale Kapselleiste mit einheitlicher `[Label] + [Hauptwert] + [Kleine Einheit unten rechts]`-Triplet-Typografie. Bei lokalen Quellen mit dedizierter GPU werden `GPU / FPS / CPU / RAM / Datenträger-I/O / Netzwerk` gruppiert angezeigt; bei Linux-SSH- oder GPU-losen Quellen erscheinen `Widget-Name | CPU % | RAM Belegt/Gesamt | Datenträger Belegt/Gesamt | Datenträger-I/O | Netzwerk`.
- **Tech**: Minimalistische, kompakte einzeilige Kapsel für Bildschirmränder oder die Taskleiste.
- **Karte (Card)**: Mehrzeiliges Panel mit horizontalen Fortschrittsbalken zur langfristigen Beobachtung von Lastverläufen am Desktop-Rand.

### Bedarfsgesteuerte Metrik- & Unterdimensionsfilterung

Im Kontextmenü **Anzeige** können Sie die Hardware-Kategorien der obersten Ebene unabhängig aufklappen und konfigurieren (**Standard, Tech und Karte teilen sich exakt denselben Konfigurationssatz; ausgewählte Optionen bleiben beim Stilwechsel automatisch erhalten**. Das Ausblenden einer ganzen Gruppe oder das Abwählen aller Unterdimensionen stoppt automatisch die zugehörige Hintergrund-Erfassung):

- **Titel / Labels**: Unabhängiges Ein-/Ausschalten des Widget-Namensabzeichens und der Metrik-Präfix-Labels (`GPU`/`CPU`/`RAM`/`DISK` usw., standardmäßig fett). Bei fehlender Verknüpfung oder im Fehlerzustand bleibt der Titel zur Identifikation sichtbar.
- **FPS**: Wird in allen Stilen (Standard, Tech und Karte) unterstützt; die Erfassung wird nur bei Bedarf geweckt, wenn ein Spiel im Vordergrund erkannt wird und FPS aktiviert ist. Liegt keine echte Bildrate vor, wird `-` angezeigt (es werden niemals 60 FPS vorgetäuscht).
- **GPU** (dedizierte GPU / lokale Quellen mit GPU-Unterstützung): Unabhängige Kontrollkästchen für **Auslastung (%)**, **Takt (MHz)**, **Temperatur (°C)** und **Leistung (W)**. Bei NVIDIA-GPUs ist die Leistung standardmäßig abgewählt, um die ultraleichte `NvAPI`-Strategie beizubehalten; erst beim expliziten Aktivieren der Leistung wird bedarfsgesteuert und gegenseitig ausschließend auf `NVML` umgeschaltet.
- **CPU**: Bei lokalen Hardwarequellen ausklappbar mit **Auslastung (%)**, **Takt (MHz)**, **Temperatur (°C)** und **Leistung (W)**; bei sensorlosen Remote-Quellen automatisch auf einen einzelnen Schalter vereinfacht.
  - **Automatisches Ausgrauen & Ursachenhinweis bei nicht verfügbaren Sensoren**: Wenn lokale CPU-Temperatur- oder Leistungssensoren nicht ausgelesen werden können, blendet die Oberfläche den leeren Platzhalter automatisch aus (kein störendes `-°C`), während der entsprechende Menüpunkt ausgegraut und deaktiviert wird und direkt die genaue Ursache nennt (bei der Direktdownload-Version ohne PawnIO-Treiber erscheint z. B. `Temperatur (°C) (PawnIO-Treiber erforderlich)` zusammen mit einem Ein-Klick-Eintrag `PawnIO-Treiber installieren...`; bei fehlender Erhöhung `Administratorrechte erforderlich`; in der Store-Version oder auf sensorlosen Plattformen `Kein Sensor verfügbar`). Sobald der Sensor später wieder verfügbar ist, wird die Option automatisch wieder aktiviert.
- **RAM / Datenträger** (eindeutiges Kapazitätsformat ohne Dopplung): Sichtbarkeit umschaltbar sowie Einfachauswahl zwischen **Prozent** und **Belegt / Gesamt**; das Datenträger-Untermenü vereint zudem unabhängige Schalter für **Kapazität** und **Lesen/Schreiben**.
- **Netzwerk**: Unabhängige Kontrollkästchen für **Upload** / **Download**; ist nur eine Richtung aktiviert, wechselt der Standard-Stil automatisch in das reguläre Triplet-Format zur sauberen Ausrichtung an den übrigen Metriken.

---

## 2. Traffic-Widget (`Traffic`)

Konzentriert sich auf das kumulierte Sitzungs-Datenvolumen und die Echtzeit-Bandbreitenverteilung, verknüpft mit einer **einzelnen Datenquelle**. Startzeitpunkte und Zurücksetzen mehrerer Instanzen auf derselben Datenquelle sind vollständig voneinander isoliert.

### Abschnittfilterung & Ansichtswechsel

- Im Untermenü **Anzeige** lassen sich zwei Bereiche unabhängig steuern:
  - **Zusammenfassung**: Zeigt Sitzungsdauer, Gesamtvolumen, kumulierten Upload/Download, Echtzeit-Geschwindigkeiten sowie einen Up/Down-Verhältnisbalken. Ein Klick auf die Aktualisieren-Schaltfläche oben rechts setzt nur die Sitzungsbasis dieser Instanz zurück, ohne andere Instanzen derselben Quelle zu beeinflussen.
  - **Prozesse**: Zeigt die Top 5 Prozesse mit dem höchsten Bandbreitenverbrauch. Das Abwählen von **Prozesse** stoppt automatisch die Hintergrundverfolgung von `ProcessNet`.
- Ein Klick auf die Tabellenüberschrift wechselt zwischen den Ansichten **Prozesse (Echtzeit-Rate)** und **Gesamt (Sitzungsvolumen)**; ein Klick auf Download/Upload sortiert die Liste.

---

## 3. Disk-Widget (`Disk`)

Konzentriert sich auf den physischen Lese-/Schreibdurchsatz des Datenträgers, die kumulierte Sitzungs-I/O und die **Top 5 Prozesse nach Lese-/Schreibrate oder Sitzungssumme**, verknüpft mit einer **einzelnen Datenquelle** und hinsichtlich Samplern, Sitzungsstatistiken und Reset-Befehlen vollständig vom `Traffic`-Widget isoliert.

### Abschnittfilterung & interaktive Modi

- Im Untermenü **Anzeige** lassen sich zwei Bereiche unabhängig steuern:
  - **Zusammenfassung**: Zeigt Sitzungsdauer, Echtzeit-Lese-/Schreibdurchsatz, kumulierte Lese-/Schreibsummen, einen zweifarbigen Verhältnisbalken und Gesamtbytes. Ein Klick auf Aktualisieren oben rechts setzt nur die Sitzungsbasis und Prozess-Ausgangswerte dieser Datenträgerkarte zurück, ohne den Netzwerkverkehr zu beeinflussen.
  - **Prozesse**: Zeigt die 5 aktivsten Prozesse beim Datenträgerzugriff (lokal über nicht-invasive `GetProcessIoCounters`-Kernel-I/O-Zähler abgestimmt auf den physischen Datenträgerdurchsatz; unter Linux / NAS per einmaligem SSH-Scan von `/proc/[pid]/io` — bei Nicht-`root`-NAS-Konten ist passwortloses `sudo` oder ein `root`-Schlüssel-Login erforderlich, um die I/O von Systemdiensten auszulesen). Das Abwählen von **Prozesse** stoppt automatisch die `ProcessDisk`-Abfrage.
- Ein Klick auf die Überschrift „Prozesse / Gesamt“ schaltet zwischen **Echtzeit-Lese-/Schreibrate** und **kumulierter Sitzungs-I/O** um; ein Klick auf **Lesen / Schreiben** sortiert auf- oder absteigend.

---

## 4. Übersichtstabelle (`Table`)

Multi-Host-Vergleichspanel, das **beliebig viele lokale und Linux-SSH-Datenquellen** gleichzeitig verknüpfen kann.

- Wählen Sie im Kontextmenü **Datenquellen** mehrere Rechner aus, die verglichen werden sollen.
- Blenden Sie im Untermenü **Anzeige** Metrikspalten ein oder aus: `CPU`, `RAM`, `Download`, `Upload`, `Datenträger`, `Lesen`, `Schreiben` (die Hostnamen-Spalte bleibt stets sichtbar).
- Ein Klick auf eine Spaltenüberschrift sortiert auf- oder absteigend nach dieser Metrik; existiert nur eine einzige Instanz, lautet der Standardtitel lokalisiert „Übersicht“, während gleichnamige Instanzen automatisch durch eine Instanzkennung oder einen Quellenhinweis unterschieden werden.

---

## 5. Memory Booster (`Booster`)

Leichtgewichtige, interaktive Speicherkugel auf Basis der Klick-/Zieh-Unterscheidung von `BaseWidget` (`SupportsInteractiveClick`) und des 60fps-Frame-Animations-Hooks (`OnAnimationFrame`).

- Abonniert bedarfsgesteuert ausschließlich lokales `MetricField::Ram` (physische Speicherauslastung); der äußere Fortschrittsbogen passt seine Farbe in Echtzeit an die Auslastung an.
- Halten Sie einen beliebigen Bereich der Kugel gedrückt, um sie frei zu verschieben; ein einzelner Klick auf der Stelle oder **Jetzt beschleunigen** im Kontextmenü startet die Raketenanimation und bereinigt im Hintergrund ruhende Working Sets zugänglicher Prozesse der aktuellen Benutzersitzung, gefolgt von der Anzeige des freigegebenen Speichers.
- **Rand-Andocken & Gedrückthalten-Aufladung**: Beim Ziehen an den linken, rechten oder oberen Bildschirmrand dockt die Kugel nach dem Loslassen automatisch an und klappt im Leerlauf zu einer kompakten Kapsel mit Echtzeit-RAM-`%` und Füllstandsstreifen ein. Beim Überfahren mit der Maus fährt die vollständige Kugel aus; Gedrückthalten löst eine Druckaufladung mit Doppelschockwellen-Effekt aus.

---

## 6. Uhr-Widget (`Clock`)

Leichtgewichtige Desktop-Uhr und Weltzeitzonen-Anzeige mit Multi-Instanz-Unterstützung (ermöglicht den parallelen Vergleich mehrerer Länder/Städte).

- **Stilwechsel**: Umschalten zwischen **Digitaluhr** und **Analog-Zifferblatt**.
- **Gängige Weltzeitzonen**: Das Kontextmenü **Zeitzone** bietet „Systemzeit folgen“ sowie 15 gängige Weltstädte/Regionen (nutzt dynamische Windows-Zeitzonen-APIs für automatische Sommerzeitumstellung); per Konfiguration sind außerdem feste `"UTC±H(:MM)"`-Offsets möglich.
- **Anzeigeoptionen**: Im Untermenü **Anzeige** lassen sich **Sekunden**, **Wochentag** (im Analogmodus zentriert in der unteren Zifferblatthälfte, im Digitalmodus in der Nebenreihe), **Titel**, **24-Stunden-Format** und **Datum** unabhängig schalten.

---

## 7. Gemeinsames Erscheinungsbild & Fensterebenen

Alle Widgets erben denselben Satz einheitlicher Darstellungsoptionen:

| Menüpunkt | Beschreibung |
| :--- | :--- |
| **Aktivieren** | Schaltet die Sichtbarkeit der aktuellen Widget-Instanz um; beim Ausblenden werden Renderpuffer freigegeben und exklusive Feldabonnements aufgehoben |
| **Umbenennen** | Öffnet ein kompaktes einzeiliges Eingabefenster für den Anzeigenamen (`Enter` bestätigt, `Esc` bricht ab; ein leeres Feld stellt den Dateinamen wie `Disk_1` wieder her) |
| **Klick-Durchlässigkeit** | Leitet Mausklicks direkt durch das Widget an darunterliegende Fenster weiter; lässt sich bei Bedarf über das System-Tray-Menü wieder ausschalten |
| **Position (Ebene)** | **Immer im Vordergrund (`0`)**: Über normalen Fenstern und der Taskleiste (blendet bei Nicht-Spiel-Vollbild automatisch aus, bleibt bei Vollbildspielen im Vordergrund für das FPS-Overlay sichtbar)<br>**Desktop (`1`)**: An die Desktop-Ebene angeheftet (über Desktop-Symbolen, unter normalen Fenstern)<br>**Hintergrundbild (`2`)**: In die Desktop-Hintergrundebene eingebettet (unter Desktop-Symbolen; unter Windows via DirectComposition, unter macOS über `kCGDesktopWindowLevel`) |
| **Transparenz** | Zehnstufige Anpassung der Hintergrundtransparenz von `0% ~ 100%` |
| **Mehr -> Konfiguration** | Öffnet direkt die JSON-Konfigurationsdatei der Instanz; nach manueller Bearbeitung und Speichern über **Aktualisieren** sofort neu laden |
| **Mehr -> Exportieren** | Unterstützt **Als PNG exportieren** (hochauflösende transparente abgerundete Karte) und **In Zwischenablage kopieren** (WYSIWYG-Komposition mit dem Desktop-Hintergrund — direktes Einfügen in Chats oder Dokumente ohne Grauschleier oder schwarze Ränder) |
