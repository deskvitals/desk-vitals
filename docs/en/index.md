# DeskMonitor Documentation

> Lightweight native Win32 / C++20 desktop hardware, network, and remote server monitor with dynamic plugin extensions and declarative JSON layouts.

**Language / 语言**：[简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · English · [日本語](../ja/index.md) · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## Key Highlights

- **Ultra-Light Native Footprint**: Built directly on Win32 API and GDI+ layered windows (with on-demand DirectComposition for the wallpaper layer), keeping idle physical memory usage around 1–2 MB.
- **On-Demand Telemetry**: Every widget reports only the fields it currently displays (`MetricField` bitmask). Collectors and SSH streams automatically suspend or disconnect when no active subscribers exist.
- **Multi-Source Hybrid Orchestration**: Ships with the built-in Windows local telemetry source and supports adding any number of remote Linux SSH streams (`linux.ssh`).
- **Modular Plugin Ecosystem**: Includes built-in `Status`, `Traffic`, `Disk`, `Table`, and `Booster` widgets, plus a standalone `WidgetSdk` C++20 developer kit.
- **9 Built-in Languages & JSON Schemas**: Ships with `zh-CN`, `zh-TW`, `en-US`, `ja-JP`, `ko-KR`, `ru-RU`, `de-DE`, `es-ES`, and `pt-BR` localization packs and editor `$schema` IntelliSense.

---

## Documentation Index

### User Guide

- [Quick Start](./guide/quick-start.md) — System requirements, tray menu layout, first launch, and everyday controls
- [Built-in Widgets](./guide/widgets.md) — Status, Traffic, Disk, Overview Table, Memory Booster, window layers, and appearance
- [Dataset Management](./guide/datasets.md) — Local Windows collector, remote Linux SSH setup, polling intervals, and troubleshooting
- [Configuration & Customization](./guide/configuration.md) — Config directory layout, global units, JSON Schema IntelliSense, and custom `Layout`

### Plugin Developer Guide

- [Architecture & SDK Overview](./dev/architecture.md) — Layered design, plugin discovery, lifecycle, and C-ABI contract
- [Plugin Quick Start](./dev/quick-start-plugin.md) — Create, build, and debug your first plugin DLL with `WidgetPlugin.cmake`
- [WidgetSdk API Reference](./dev/api-reference.md) — Reference for `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder`, and `I18n`
- [Declarative Layout Specification](./dev/declarative-layout.md) — Code-free JSON primitive layout syntax and `RenderContext` metric bindings
