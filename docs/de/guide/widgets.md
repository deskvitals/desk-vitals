# Integrierte Widgets

DeskMonitor wird mit sechs integrierten Widgets ausgeliefert, die jeweils das Erstellen mehrerer Instanzen unterstützen. So können Sie mehrere Karten gleichzeitig platzieren und sie mit dem lokalen Rechner oder verschiedenen Remote-Servern verknüpfen. Standardmäßig zeigen Widgets ihren Instanznamen an (z. B. `Status_1`, `Traffic_1`, `Disk_1`, `Table_1`) oder Ihren benutzerdefinierten `"Name"`, falls Sie ihn umbenannt haben.

---

## 1. Status-Widget (`Status`)

Ideal als kompakte Statusleiste am Desktop-Rand oder auf der Taskleiste, verknüpft mit einer **einzelnen Datenquelle**.

### Drei visuelle Stile

Wechseln Sie jederzeit über das Kontextmenü **Style** zwischen den Stilen:

- **Default (HUD Bar)**: Adaptive horizontale Pillenleiste mit `[Label] + [Wert] + [Tiefgestellte Einheit]`-Triplets. Zeigt `GPU / FPS / CPU / RAM / Disk I/O / Net`, wenn dedizierte GPU-Hardwaremetriken unterstützt werden, oder `Name | CPU % | RAM Used/Total | Disk Used/Total | Disk I/O | Net` bei Linux-SSH- oder GPU-losen Quellen.
- **Tech**: Minimalistisches einzeiliges Kompakt-HUD, konzipiert für Bildschirmecken oder die Platzierung auf der Taskleiste.
- **Card**: Mehrzeiliges Panel mit horizontalen Fortschrittsbalken zur Beobachtung von Systemlast-Trends.

### Bedarfsgesteuerte Metrik- & Unterdimensionsfilterung

Im Untermenü **Display** können Sie Kategorien unabhängig ein- und ausschalten (das Deaktivieren einer ganzen Gruppe oder aller Unterdimensionen stoppt automatisch deren Hintergrund-Erfassung):

- **Title / Labels**: Unabhängiges Ein-/Ausschalten des Widget-Titelabzeichens und der fetten Metrik-Labels (`GPU`/`CPU`/`RAM`/`DISK`). Der Titel bleibt sichtbar, wenn keine Quelle verknüpft ist oder ein Fehler gemeldet wird.
- **GPU** (Default HUD + dedizierte GPU-Quellen): Unabhängiges Umschalten von **Load (%)**, **Clock (MHz)**, **Temperature (°C)** und **Power (W)**.
- **FPS**: Wird nur bei Bedarf erfasst, wenn sich ein Vollbild-/Desktop-Spiel im Vordergrund befindet und FPS aktiviert ist.
- **CPU**: Default HUD unterstützt **Load (%)**, **Clock (MHz)**, **Temperature (°C)** und **Power (W)**; Tech/Card sowie sensorlose Remote-Quellen bieten einen einzelnen Schalter.
- **RAM / Disk** (sich gegenseitig ausschließendes Format): Sichtbarkeit umschalten und zwischen **Percentage** oder **Used / Total** wählen.
- **Disk I/O** (Card-Stil) & **Network** (unabhängige Kontrollkästchen für **Upload** / **Download**).

---

## 2. Traffic-Widget (`Traffic`)

Konzentriert sich auf den kumulierten Sitzungs-Netzwerkverkehr und die Live-Bandbreite pro Prozess, verknüpft mit einer **einzelnen Datenquelle**. Zähler mehrerer Instanzen und Sitzungs-Resets sind pro Instanz vollständig isoliert.

### Abschnittfilterung & Ansichtswechsel

- Im Untermenü **Display** lassen sich zwei Bereiche unabhängig umschalten:
  - **Summary**: Zeigt Sitzungsdauer, Gesamtvolumen, kumulierten Upload/Download, Live-Geschwindigkeiten und einen Up/Down-Verhältnisbalken. Ein Klick auf die Aktualisieren-Schaltfläche oben rechts setzt nur die Sitzungsbasis dieser Instanz zurück.
  - **Processes**: Zeigt die Top 5 Prozesse nach Bandbreitenverbrauch. Das Deaktivieren von **Processes** stoppt automatisch die Hintergrundverfolgung von `ProcessNet`.
- Klicken Sie auf die Tabellenüberschrift, um zwischen **Process (Live-Geschwindigkeit)** und **Total (Sitzungsvolumen)** zu wechseln, und klicken Sie auf die Überschriften **Down / Up**, um zu sortieren.

---

## 3. Disk-Widget (`Disk`)

Konzentriert sich auf den physischen Lese-/Schreibdurchsatz des Datenträgers, kumulierte Sitzungs-I/O und die **Top 5 Prozesse nach Lese-/Schreibrate oder Sitzungssumme**, verknüpft mit einer **einzelnen Datenquelle** und vollständig isoliert von `Traffic`.

### Abschnittfilterung & interaktive Modi

- Im Untermenü **Display** lassen sich zwei Bereiche unabhängig umschalten:
  - **Summary**: Zeigt Sitzungsdauer, Live-Lese-/Schreibdurchsatz, kumulierte Lese-/Schreibsummen, einen doppelten Verhältnisbalken und die Gesamtbytes. Ein Klick auf Aktualisieren oben rechts setzt nur die Sitzungsbasis dieser Datenträgerkarte zurück.
  - **Processes**: Listet die Top 5 datenträgeraktiven Prozesse auf (verwendet unter Windows `GetProcessIoCounters` abgestimmt auf den physischen Datenträgerdurchsatz; liest unter Linux / NAS `/proc/[pid]/io` über SSH — Nicht-Root-NAS-Konten benötigen möglicherweise passwortloses `sudo` oder Root-Schlüsselauthentifizierung, um System-Daemon-I/O auszulesen). Das Deaktivieren von **Processes** stoppt automatisch die `ProcessDisk`-Abfrage.
- Klicken Sie auf die linke Überschrift, um zwischen **Process / Total** zu wechseln, und klicken Sie auf die Überschriften **Read / Write**, um auf- oder absteigend zu sortieren.

---

## 4. Übersichtstabelle (`Table`)

Multi-Host-Dashboard im Direktvergleich, das **beliebig viele lokale und Linux-SSH-Datenquellen** gleichzeitig verknüpfen kann.

- Wählen Sie im Kontextmenü **Datasets** mehrere zu überwachende Datenquellen aus.
- Blenden Sie unter **Display** Spalten ein oder aus: `CPU`, `RAM`, `Down`, `Up`, `Disk`, `Read`, `Write` (die Spalte für den Hostnamen bleibt immer sichtbar).
- Klicken Sie auf eine beliebige Metrik-Spaltenüberschrift, um auf- oder absteigend zu sortieren.

---

## 5. Memory Booster (`Booster`)

Interaktive schwebende Speicherkugel auf Basis der Klick-/Zieh-Unterscheidung von `BaseWidget` (`SupportsInteractiveClick`) und eines 60fps-Animations-Hooks (`OnAnimationFrame`).

- Abonniert ausschließlich lokales `MetricField::Ram` und passt die Farbe des äußeren Fortschrittsbogens dynamisch an die Speicherauslastung an.
- Ziehen Sie die Kugel an einer beliebigen Stelle zum Verschieben; ein einzelner Klick oder die Auswahl von **Boost Now** startet die Raketenanimation und reduziert ruhende Working Sets zugänglicher Benutzersitzungs-Prozesse.

- **Rand-Andocken & Gedrückthalten-Aufladung**: Ziehen Sie die Kugel an den linken, rechten oder oberen Bildschirmrand, um sie automatisch anzudocken; im Leerlauf klappt sie zu einer kompakten Kapsel mit RAM-`%` und Auslastungsbalken ein. Beim Überfahren fährt sie aus; Gedrückthalten lädt einen Doppelschockwellen-Start auf.

---

## 6. Uhr-Widget (`Clock`)

Leichtgewichtige Desktop- und Weltuhr mit Multi-Instanz-Unterstützung für parallele Zeitzonenvergleiche.

- **Stilwechsel**: Umschalten zwischen **Digital** und **Analog-Zifferblatt**.
- **Weltzeitzonen**: Das Untermenü **Zeitzone** bietet **Systemzeit folgen** sowie 15 gängige Weltstädte mit automatischer Sommerzeit (DST) sowie optionale feste `"UTC±H(:MM)"`-Offsets per JSON.
- **Anzeigeoptionen**: **Sekunden**, **Wochentag**, **Titel**, **24-Stunden-Format** und **Datum** lassen sich einzeln ein- oder ausblenden.

---

## 7. Gemeinsames Erscheinungsbild & Fensterebenen

Alle Widgets teilen sich einen einheitlichen Satz von Darstellungssteuerelementen:

| Menüpunkt | Beschreibung |
| :--- | :--- |
| **Enable** | Blendet diese Widget-Instanz ein oder aus (das Ausblenden gibt Renderpuffer frei und löscht exklusive Abonnements) |
| **Rename** | Öffnet ein Inline-Umbenennungs-Popup (`Enter` bestätigt, `Esc` bricht ab, leer stellt den Standard-Instanznamen wie `Disk_1` wieder her) |
| **Click-Through** | Leitet Mausklicks direkt durch das Widget an darunterliegende Fenster weiter; lässt sich über das System-Tray-Menü wieder ausschalten |
| **Position (Layer)** | **Topmost (`0`)**: Über normalen Fenstern und der Taskleiste (blendet bei Vollbild automatisch aus)<br>**Desktop (`1`)**: An die Desktop-Ebene angeheftet (über Symbolen, unter normalen Fenstern)<br>**Wallpaper (`2`)**: Über DirectComposition unter den Desktop-Symbolen eingebettet |
| **Opacity** | Voreinstellungen für Hintergrunddeckkraft von `0% ~ 100%` |
| **Scale** | UI-Skalierung `100%`, `125%`, `150%`, synchronisiert mit der Monitor-DPI |
| **Config / Refresh** | Öffnet die JSON-Konfigurationsdatei dieser Instanz; klicken Sie auf **Refresh**, um Änderungen sofort neu zu laden |
