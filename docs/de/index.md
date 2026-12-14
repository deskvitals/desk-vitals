# DeskVitals-Dokumentation

> Leichtgewichtiges, natives C++20-Desktop-Monitoring-Dashboard (Windows 10/11 & macOS 13+) für Hardware, Netzwerk, Datenträger und Remote-Server mit dynamischen Plugin-Erweiterungen und deklarativen Primitiv-Layouts.

**Sprache / Language**: [简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · [日本語](../ja/index.md) · [한국어](../ko/index.md) · Deutsch · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## Wichtigste Highlights

- **Ultraleichter nativer Ressourcenbedarf**: Unter Windows auf der Win32-API und geschichteten GDI+-Fenstern (mit bedarfsgesteuertem DirectComposition) aufgebaut, unter macOS auf nativem AppKit + CoreGraphics; nutzt natives EMI für die CPU-Leistungsaufnahme (ohne `pdh.dll`-Residenz) sowie eine strikte gegenseitige Ausschlussstrategie für NVIDIA `NvAPI`/`NVML` für einen extrem niedrigen physischen Speicherbedarf im Dauerbetrieb.
- **Bedarfsgesteuerte Telemetrie & Multi-Vendor-Hardwareunterstützung**: Alle Widgets melden der Datenquelle nur die aktuell angezeigten Felder (`MetricField`-Bitmaske); Kollektoren ohne aktive Abonnenten pausieren oder trennen sich automatisch. Unterstützt NVIDIA-/AMD-/Intel-GPUs, leichtgewichtiges In-Process-ETW für Spiel-FPS und eine Dual-Strategie für Windows-CPU-Temperaturen (treiberloses ACPI + optionales PawnIO für die Direktdownload-Version).
- **Hybride Multi-Quellen-Orchestrierung (integriertes `libssh2`)**: Integrierte lokale Windows-/macOS-Datenquellen sowie Unterstützung für beliebig viele Remote-Linux-/macOS-SSH-Streaming-Datenquellen über In-Process-`libssh2` (ohne externe `ssh.exe`-Unterprozesse).
- **Sechs integrierte Widgets & eigenständiges Plugin-Ökosystem**: Enthält die sechs integrierten Widgets `Status`, `Traffic`, `Disk`, `Table`, `Booster` und `Clock` (alle mit Ein-Klick-Export als PNG oder in die Zwischenablage) sowie das plattformübergreifende C++20-Entwicklerkit `WidgetSdk`.
- **Sofort einsatzbereite Mehrsprachigkeit & JSON-Schemas**: Enthält 9 integrierte Sprachen (简体中文, 繁體中文, English, 日本語, 한국어, Русский, Deutsch, Español, Português) sowie lokale JSON-Schema-Validierungshinweise.

---

## Dokumentationsübersicht

### Benutzerhandbuch

- [Schnellstart](./guide/quick-start.md) — Systemanforderungen, Aufbau des Tray-Menüs, erster Start, Screenshot-Export und tägliche Bedienung
- [Integrierte Widgets](./guide/widgets.md) — Status, Traffic, Disk, Übersichtstabelle, Memory Booster, Uhr, Hinweise bei nicht verfügbaren Sensoren und Fensterebenen
- [Datenquellen-Verwaltung](./guide/datasets.md) — Lokale Hardware-Telemetriestrategie (inkl. CPU-Temperatur & optionalem PawnIO), Remote-Linux-/macOS-SSH-Anbindung und Fehlerbehebung
- [Konfiguration & Anpassung](./guide/configuration.md) — Plattformübergreifendes Konfigurationsverzeichnis, tägliche Protokolle mit 30-Tage-Aufbewahrung, globales Einheitensystem, JSON Schema IntelliSense und benutzerdefiniertes `Layout`

### Entwicklerhandbuch für Plugins

- [Architektur & SDK-Übersicht](./dev/architecture.md) — Schichtdesign, Plugin-Erkennung, Lebenszyklus und C-ABI-Vertrag
- [Plugin-Schnellstart](./dev/quick-start-plugin.md) — Erste Plugin-DLL mit `WidgetPlugin.cmake` erstellen, kompilieren und debuggen
- [WidgetSdk API-Referenz](./dev/api-reference.md) — Referenz für `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder` und `I18n`
- [Spezifikation für deklarative Layouts](./dev/declarative-layout.md) — Codefreie JSON-Primitiv-Layout-Syntax und `RenderContext`-Metrikbindungen
