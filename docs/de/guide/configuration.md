# Konfiguration & erweiterte Anpassung

## 1. Aufbau des Konfigurationsverzeichnisses

Standardmäßig werden Benutzerkonfigurationen im Windows Roaming-AppData-Verzeichnis gespeichert:

```text
%APPDATA%\DeskMonitor\
├── app.json                    # Globale Konfiguration (ConfigVersion, Autostart, Sprache, Einheiten usw.)
├── backups\                    # Automatische Schnappschüsse vor Konfigurationsschema-Migrationen
├── datasets\                   # Konfigurationsdateien der Datenquellen
│   ├── windows_local_1.json
│   └── linux_ssh_*.json
├── widgets\                    # Instanzspezifische Widget-Konfigurationen und eigene Assets
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   └── Table_1.json
└── log\                        # Laufzeitprotokolle (app.log) und Absturzberichte (crash.log)
```

> [!TIP]
> Für portable Setups oder die Trennung mehrerer Profile setzen Sie vor dem Start von DeskMonitor die Umgebungsvariable `MONITOR_CONFIG_DIR` auf ein beliebiges Verzeichnis. Alle Konfigurations-, Datenquellen-, Widget- und Protokolldateien werden dann aus diesem Pfad gelesen und dorthin geschrieben.

---

## 2. Globales Einheitensystem (Tray -> Settings -> Units)

DeskMonitor bietet zwei Formatierungsstile sowie einen unabhängigen Schalter für Bits pro Sekunde:

- **Compact (Standard)**: Ultrakurzes, platzsparendes Format (z. B. `1.2M/s`, `850K`).
- **Standard**: Vollständiges Byte-Einheitenformat (z. B. `1.2 MB/s`, `850 KB`).
- **Network Speed in Bits (Unabhängiges Kontrollkästchen)**: Schaltet **nur Netzwerkgeschwindigkeiten** auf ISP-übliche Bitraten (`Mbps` / `Kbps`) um, während Datenträgerdurchsatz und kumulierter Datenverkehr in Byte-Einheiten bleiben.

---

## 3. Mehrsprachige Unterstützung

Enthält **9 vollständige UI- und Schema-Gebietsschemata**, die live über Tray **Settings -> Language** umgeschaltet werden können:

- Vereinfachtes Chinesisch (`zh-CN`)
- Traditionelles Chinesisch (`zh-TW`)
- Englisch (`en-US`)
- Japanisch (`ja-JP`)
- Koreanisch (`ko-KR`)
- Russisch (`ru-RU`)
- Deutsch (`de-DE`)
- Spanisch (`es-ES`)
- Portugiesisch (`pt-BR`)

Beim Umschalten der Sprache werden sofort alle Menüs, gerenderten Kopfzeilen und die in JSON-Konfigurationsdateien gespeicherten `$schema`-URIs aktualisiert.

---

## 4. JSON Schema IntelliSense & benutzerdefiniertes Styling

Immer wenn Sie **Config** bei einem Widget oder einer Datenquelle öffnen, schreibt DeskMonitor die lokalisierte `$schema`-URI an den Anfang der JSON-Datei. Beim Öffnen in VS Code oder modernen Editoren stehen Autovervollständigung, Enum-Hinweise und Feldbeschreibungen zur Verfügung.

Wichtige erweiterte Anpassungsoptionen:

- **Verankerung an Bildschirmrändern**: Verwenden Sie `Left` / `Right` und `Top` / `Bottom` (in logischen 96-DPI-Pixeln) statt fester `PosX` / `PosY`, damit Widgets bei sich ändernder Textbreite sauber verankert bleiben.
- **Benutzerdefiniertes Hintergrundbild**: Konfigurieren Sie `BackgroundImage` (absoluter Pfad oder relativ zu `widgets/` bzw. dem Plugin-Verzeichnis), `BackgroundImageMode` (`cover` / `contain` / `stretch` / `center`) und `BackgroundImageOpacity`.
- **Benutzerdefinierter deklarativer `Layout`-Baum**: Fügen Sie `"Layout": { ... }` im JSON hinzu, um das Zeichenlayout ohne C++-Code zu überschreiben. Siehe [Spezifikation für deklarative Layouts](../dev/declarative-layout.md).
