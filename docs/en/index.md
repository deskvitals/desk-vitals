# DeskVitals Documentation

> Lightweight native C++20 cross-platform (Windows 10/11 & macOS 13+) desktop hardware, network, disk, and remote server monitor with dynamic plugin extensions and declarative JSON layouts.

**Language / 语言**：[简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · English · [日本語](../ja/index.md) · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## Key Highlights

- **Ultra-Light Native Footprint**: Built on Win32 API + GDI+ layered windows (with on-demand DirectComposition) on Windows, and native AppKit + CoreGraphics on macOS; uses native Windows EMI for CPU power (zero `pdh.dll` residency) and strict NVIDIA `NvAPI`/`NVML` mutual exclusion to keep default resident physical memory extremely low.
- **On-Demand Telemetry & Multi-Vendor Hardware Support**: Every widget reports only the fields it currently displays (`MetricField` bitmask), automatically suspending or disconnecting collectors with no active subscribers. Supports NVIDIA / AMD / Intel GPUs, in-process lightweight ETW game FPS, and dual-mode Windows CPU temperature (driverless ACPI + optional PawnIO in direct-channel builds).
- **Multi-Source Hybrid Orchestration (Built-in `libssh2`)**: Ships with built-in Windows / macOS local telemetry sources and supports adding any number of remote Linux / macOS SSH streaming datasets via in-process `libssh2` (zero external `ssh.exe` child processes).
- **Six Built-in Widgets & Standalone Plugin Ecosystem**: Includes `Status`, `Traffic`, `Disk`, `Table`, `Booster`, and `Clock` widgets (all supporting one-click PNG / clipboard export), plus a standalone cross-platform `WidgetSdk` C++20 developer kit.
- **Out-of-the-Box 9 Languages & JSON Schemas**: Ships with 9 built-in locales (Simplified Chinese, Traditional Chinese, English, Japanese, Korean, Russian, German, Spanish, and Portuguese) and local JSON Schema validation hints.

---

## Documentation Index

### User Guide

- [Quick Start](./guide/quick-start.md) — System requirements, tray menu layout, first launch, screenshot export, and everyday controls
- [Built-in Widgets](./guide/widgets.md) — Status, Traffic, Disk, Overview Table, Memory Booster, Clock, disabled sensor hints, and window layer behavior
- [Dataset Management](./guide/datasets.md) — Local hardware telemetry strategies (including CPU temperature & optional PawnIO), remote Linux / macOS SSH setup, and troubleshooting
- [Configuration & Customization](./guide/configuration.md) — Cross-platform config directories, 30-day daily rotating logs, global units, JSON Schema IntelliSense, and custom `Layout`

### Plugin Developer Guide

- [Architecture & SDK Overview](./dev/architecture.md) — Layered design, plugin discovery, lifecycle, and C-ABI contract
- [Plugin Quick Start](./dev/quick-start-plugin.md) — Create, build, and debug your first plugin DLL with `WidgetPlugin.cmake`
- [WidgetSdk API Reference](./dev/api-reference.md) — Reference for `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder`, and `I18n`
- [Declarative Layout Specification](./dev/declarative-layout.md) — Code-free JSON primitive layout syntax and `RenderContext` metric bindings
