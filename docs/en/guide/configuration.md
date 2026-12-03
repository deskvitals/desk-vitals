# Configuration & Advanced Customization

## 1. Configuration Directory Layout

By default, user configurations are stored in Windows roaming AppData:

```text
%APPDATA%\DeskMonitor\
├── app.json                    # Global config (ConfigVersion, auto-start, language, units, etc.)
├── backups\                    # Automatic snapshots saved before config schema migrations
├── datasets\                   # Dataset configuration files
│   ├── windows_local_1.json
│   └── linux_ssh_*.json
├── widgets\                    # Per-widget instance configs and custom assets
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   └── Table_1.json
└── log\                        # Runtime logs (app.log) and crash reports (crash.log)
```

> [!TIP]
> For portable setups or multi-profile isolation, set environment variable `MONITOR_CONFIG_DIR` to any directory before launching DeskMonitor. All config, dataset, widget, and log files will be read from and written to that path.

---

## 2. Global Unit System (Tray -> Settings -> Units)

DeskMonitor offers two formatting styles plus an independent bits-per-second toggle:

- **Compact (Default)**: Ultra-short, low-footprint format (e.g. `1.2M/s`, `850K`).
- **Standard**: Full byte-unit format (e.g. `1.2 MB/s`, `850 KB`).
- **Network Speed in Bits (Independent Checkbox)**: Switches **network speeds only** to ISP-style bitrates (`Mbps` / `Kbps`), while disk throughput and cumulative traffic remain in byte units.

---

## 3. Multi-Language Support

Includes **9 complete UI and Schema locales**, switchable live from tray **Settings -> Language**:

- Simplified Chinese (`zh-CN`)
- Traditional Chinese (`zh-TW`)
- English (`en-US`)
- Japanese (`ja-JP`)
- Korean (`ko-KR`)
- Russian (`ru-RU`)
- German (`de-DE`)
- Spanish (`es-ES`)
- Portuguese (`pt-BR`)

Switching language immediately updates all menus, rendered headers, and `$schema` URIs saved in JSON config files.

---

## 4. JSON Schema IntelliSense & Custom Styling

Whenever you open **Config** on a widget or dataset, DeskMonitor writes the localized `$schema` URI at the top of the JSON file. Opening it in VS Code or modern editors provides autocomplete, enum hints, and field descriptions.

Key advanced customization options:

- **Screen Edge Anchoring**: Use `Left` / `Right` and `Top` / `Bottom` (in 96-DPI logical pixels) instead of fixed `PosX` / `PosY` so widgets remain anchored cleanly as text width changes.
- **Custom Background Image**: Configure `BackgroundImage` (absolute path or relative to `widgets/` or plugin directory), `BackgroundImageMode` (`cover` / `contain` / `stretch` / `center`), and `BackgroundImageOpacity`.
- **Custom Declarative `Layout` Tree**: Add `"Layout": { ... }` in JSON to override drawing layout without writing C++. See [Declarative Layout Specification](../dev/declarative-layout.md).
