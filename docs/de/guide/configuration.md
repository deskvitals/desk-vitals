# Konfiguration & erweiterte Anpassung

## 1. Speicherort der Konfigurationsdateien

Standardmäßig werden Benutzerdaten dauerhaft im systemeigenen Konfigurationsverzeichnis gespeichert (unter Windows `%APPDATA%\DeskVitals\`, unter macOS `~/Library/Application Support/DeskVitals/`):

```text
%APPDATA%\DeskVitals\
├── app.json                    # Globale Konfiguration (ConfigVersion, Autostart, Sprache, Einheitenstil usw.)
├── backups\                    # Automatische Schnappschüsse vor Konfigurationsversions-Upgrades
├── datasets\                   # Verzeichnis der Datenquellen-Konfigurationen
│   ├── windows_local_1.json    # Unter macOS: macos_local_1.json
│   ├── linux_ssh_*.json
│   └── macos_ssh_*.json
├── widgets\                    # Instanzspezifische Widget-Konfigurationen und eigene Ressourcen
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   ├── Table_1.json
│   ├── Booster_1.json
│   └── Clock_1.json
└── log\                        # Täglich rotierte Laufzeitprotokolle (app-YYYY-MM-DD.log, 30 Tage Aufbewahrung) & Absturzberichte (crash.log)
```

> [!TIP]
> Für portable Installationen oder die Trennung mehrerer Umgebungen können Sie vor dem Start die Umgebungsvariable `DESKVITALS_CONFIG_DIR` auf ein beliebiges Verzeichnis setzen. Das Programm liest und schreibt dann `app.json`, `datasets/`, `widgets/` und `log/` vollständig über dieses Verzeichnis.

---

## 2. Globales Einheitensystem (Tray -> Einstellungen -> Einheiten)

Um sowohl ruhige Lesbarkeit als auch professionelle Genauigkeit zu bieten, stehen zwei Darstellungsstufen sowie ein unabhängiger Schalter für Netzwerkgeschwindigkeiten zur Verfügung:

- **Kompakt (Standardstil)**: Kurzes, platzsparendes Format (z. B. `1.2M/s`, `850K`).
- **Standard**: Vollständige Standard-Byte-Einheiten (z. B. `1.2 MB/s`, `850 KB`).
- **Bit-Netzwerkgeschwindigkeit (unabhängiges Kontrollkästchen)**: Schaltet bei Aktivierung **nur die Netzwerkgeschwindigkeit** auf die bei Internetanbietern übliche Bitrate (`Mbps` / `Kbps`) um, während Datenträger-Lese-/Schreibraten und kumulierte Datenvolumen weiterhin im Byte-Format bleiben.

---

## 3. Mehrsprachige Unterstützung

Aktuell sind **9 UI- und Schema-Sprachen** integriert und lassen sich über Tray **Einstellungen -> Sprache** sofort umschalten:

- 简体中文 (`zh-CN`)
- 繁體中文 (`zh-TW`)
- English (`en-US`)
- 日本語 (`ja-JP`)
- 한국어 (`ko-KR`)
- Русский (`ru-RU`)
- Deutsch (`de-DE`)
- Español (`es-ES`)
- Português (`pt-BR`)

Beim Sprachwechsel werden Widget-Menüs, gerenderte Tabellenköpfe sowie der beim Speichern automatisch geschriebene `$schema`-Pfad synchron auf die gewählte Sprache umgestellt.

---

## 4. JSON Schema IntelliSense & benutzerdefiniertes Styling

Beim Öffnen von **Mehr -> Konfiguration** im Widget-Kontextmenü wird in der ersten Zeile der Datei automatisch das passende lokale `$schema` verknüpft (z. B. `schemas/de-DE.schema.json` oder `widget-base.schema.json`). In modernen Editoren wie VS Code stehen damit sofort Enum-Vorschläge, Typvalidierung und lokalisierte Feldbeschreibungen zur Verfügung.

Zu den gängigen erweiterten Anpassungsmöglichkeiten gehören:

- **Verankerung an Bildschirmrändern**: Verwenden Sie `Left` / `Right` sowie `Top` / `Bottom` (in logischen 96-DPI-Pixeln) anstelle fester `PosX` / `PosY`-Werte. Ändert sich die Widget-Breite dynamisch, bleibt die gewählte Ankerkante stabil am Rand ohne zu wandern.
- **Benutzerdefiniertes Hintergrundbild**: Konfigurieren Sie `BackgroundImage` (absoluter Pfad oder relativ zu `widgets/` bzw. dem Plugin-Verzeichnis), `BackgroundImageMode` (`cover` / `contain` / `stretch` / `center`) und `BackgroundImageOpacity`.
- **Benutzerdefinierter deklarativer `Layout`-Primitivbaum**: Fügen Sie `"Layout": { ... }` zur Konfiguration hinzu, um das Zeichenlayout vollständig per JSON zu übernehmen; Einzelheiten finden Sie in der [Spezifikation für deklarative Layouts](../dev/declarative-layout.md).
