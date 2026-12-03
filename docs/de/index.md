# DeskMonitor-Dokumentation

> Ultraleichter nativer Win32-/C++20-Desktop-Monitor für Hardware, Netzwerk und Remote-Server mit dynamischen Plugin-Erweiterungen und deklarativen JSON-Layouts.

**Sprache / Language**: [简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · [日本語](../ja/index.md) · [한국어](../ko/index.md) · Deutsch · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## Wichtigste Highlights

- **Ultraleichter nativer Ressourcenbedarf**: Direkt auf der Win32-API und geschichteten GDI+-Fenstern (mit bedarfsgesteuertem DirectComposition für die Hintergrundbild-Ebene) aufgebaut, sodass der physische Speicherbedarf im Leerlauf bei etwa 1–2 MB liegt.
- **Bedarfsgesteuerte Telemetrie**: Jedes Widget meldet nur die Felder, die es aktuell anzeigt (`MetricField`-Bitmaske). Kollektoren und SSH-Streams pausieren oder trennen sich automatisch, sobald keine aktiven Abonnenten mehr vorhanden sind.
- **Hybride Multi-Quellen-Orchestrierung**: Wird mit der integrierten lokalen Windows-Telemetriequelle ausgeliefert und unterstützt das Hinzufügen beliebig vieler Remote-Linux-SSH-Streams (`linux.ssh`).
- **Modulares Plugin-Ökosystem**: Enthält die integrierten Widgets `Status`, `Traffic`, `Disk`, `Table` und `Booster` sowie ein eigenständiges `WidgetSdk`-Entwicklerkit für C++20.
- **9 integrierte Sprachen & JSON-Schemas**: Enthält Lokalisierungspakete für `zh-CN`, `zh-TW`, `en-US`, `ja-JP`, `ko-KR`, `ru-RU`, `de-DE`, `es-ES` und `pt-BR` sowie `$schema`-IntelliSense für Editoren.

---

## Dokumentationsübersicht

### Benutzerhandbuch

- [Schnellstart](./guide/quick-start.md) — Systemanforderungen, Aufbau des Tray-Menüs, erster Start und tägliche Bedienung
- [Integrierte Widgets](./guide/widgets.md) — Status, Traffic, Disk, Übersichtstabelle, Memory Booster, Fensterebenen und Erscheinungsbild
- [Datenquellen-Verwaltung](./guide/datasets.md) — Lokaler Windows-Kollektor, Remote-Linux-SSH-Einrichtung, Abfrageintervalle und Fehlerbehebung
- [Konfiguration & Anpassung](./guide/configuration.md) — Aufbau des Konfigurationsverzeichnisses, globale Einheiten, JSON Schema IntelliSense und benutzerdefiniertes `Layout`

### Entwicklerhandbuch für Plugins

- [Architektur & SDK-Übersicht](./dev/architecture.md) — Schichtdesign, Plugin-Erkennung, Lebenszyklus und C-ABI-Vertrag
- [Plugin-Schnellstart](./dev/quick-start-plugin.md) — Erste Plugin-DLL mit `WidgetPlugin.cmake` erstellen, kompilieren und debuggen
- [WidgetSdk API-Referenz](./dev/api-reference.md) — Referenz für `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder` und `I18n`
- [Spezifikation für deklarative Layouts](./dev/declarative-layout.md) — Codefreie JSON-Primitiv-Layout-Syntax und `RenderContext`-Metrikbindungen
