# Configuration & Advanced Customization

## 1. Configuration Directory Layout

By default, user data is persisted in the system user configuration directory (`%APPDATA%\DeskVitals\` on Windows, `~/Library/Application Support/DeskVitals/` on macOS):

```text
%APPDATA%\DeskVitals\
├── app.json                    # Global config (ConfigVersion, auto-start, language, units, etc.)
├── backups\                    # Automatic snapshots saved before config schema migrations
├── datasets\                   # Dataset configuration files
│   ├── windows_local_1.json    # macos_local_1.json on macOS
│   ├── linux_ssh_*.json
│   └── macos_ssh_*.json
├── widgets\                    # Per-widget instance configs and custom assets
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   ├── Table_1.json
│   ├── Booster_1.json
│   └── Clock_1.json
└── log\                        # Daily rotating logs (app-YYYY-MM-DD.log, 30-day retention) & crash reports (crash.log)
```

> [!TIP]
> For portable setups or multi-environment isolation, set the environment variable `DESKVITALS_CONFIG_DIR` to any custom directory before launching DeskVitals. The app will read and write `app.json`, `datasets/`, `widgets/`, and `log/` entirely from that directory.

---

## 2. Global Unit System (Tray -> Settings -> Units)

To balance low-clutter readability with technical precision, global units offer two display tiers plus an independent network bitrate toggle:

- **Compact (Default)**: Concise, low-footprint format (e.g. `1.2M/s`, `850K`).
- **Standard**: Full standard byte-unit format (e.g. `1.2 MB/s`, `850 KB`).
- **Network Speed in Bits (Independent Checkbox)**: When enabled, switches **network speeds only** to ISP-style bitrates (`Mbps` / `Kbps`), while disk read/write speeds and cumulative traffic totals remain in byte units.

---

## 3. Multi-Language Support

Includes **9 built-in UI and Schema languages**, switchable live from tray **Settings -> Language**:

- Simplified Chinese (`zh-CN`)
- Traditional Chinese (`zh-TW`)
- English (`en-US`)
- Japanese (`ja-JP`)
- Korean (`ko-KR`)
- Russian (`ru-RU`)
- German (`de-DE`)
- Spanish (`es-ES`)
- Portuguese (`pt-BR`)

Switching languages immediately updates all widget menus, rendered headers, and the `$schema` path written when saving config files.

---

## 4. JSON Schema IntelliSense & Custom Styling

When you open **More -> Config** from a widget's context menu, the first line of the JSON file automatically links to the corresponding local `$schema` (such as `schemas/en-US.schema.json` or `widget-base.schema.json`). Opening it in VS Code or another modern editor immediately enables enum hints, type validation, and localized field descriptions.

Common advanced customization options include:

- **Screen Edge Anchoring**: Use `Left` / `Right` and `Top` / `Bottom` (in 96-DPI logical pixels) instead of fixed `PosX` / `PosY` so anchored edges stay firmly locked without drifting as widget width changes dynamically.
- **Custom Background Image**: Configure `BackgroundImage` (absolute path or relative to `widgets/` or the plugin directory), `BackgroundImageMode` (`cover` / `contain` / `stretch` / `center`), and `BackgroundImageOpacity`.
- **Custom Declarative `Layout` Tree**: Add `"Layout": { ... }` in JSON to take over widget rendering with pure declarative primitives. See [Declarative Layout Specification](../dev/declarative-layout.md) for details.
