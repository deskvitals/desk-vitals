# Architecture & SDK Overview

DeskVitals uses a decoupled **"Micro-Host + Shared WidgetSdk + Dynamic Plugin DLL"** architecture so third-party desktop widgets can be built, shipped, and updated independently without rebuilding the host application.

---

## 1. Module Layers

| Module | Artifact | Responsibilities |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + public `include/` & `lib/` | Exports widget base classes (`BaseWidget`), window host (`FloatingWindowHost`), GDI+/DComp renderers (`LayeredCanvas`/`RenderHelper`), declarative JSON primitives (`Primitives`), menu tree (`MenuTree`/`MenuBuilder`), localization (`I18n`), and dataset contracts (`IDatasetManager`/`DatasetSnapshot`) |
| **DeskVitals Host** | `DeskVitals.exe` | Single-instance management, tray controller, plugin discovery (`WidgetLoader`), telemetry orchestration (`TelemetryEngine`/`DatasetManager`), and full-screen detection (`ScreenDetector`) |
| **Widget Plugin** | `widgets/<Id>/<Entry>.dll` | Standalone C++20 DLL implementing custom rendering, submenus, and on-demand dataset subscriptions |

---

## 2. Plugin Directory Convention

At startup, `WidgetLoader` scans `widgets/<WidgetId>/` next to `DeskVitals.exe`. Each plugin folder requires at least `widget.json` and the entry DLL:

```text
widgets/
└── MyWidget/
    ├── widget.json              # Required: plugin manifest (id / entry / multiple, etc.)
    ├── MyWidget.dll             # Required: compiled plugin DLL
    ├── config.json              # Optional: factory default configuration
    ├── new.json                 # Optional: default fields for newly created instances (applied by host CreateInstance)
    ├── lang/                    # Optional: per-widget translations (<code>.json)
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # Optional: widget config JSON Schemas
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### `widget.json` Manifest Fields

```json
{
  "id": "MyWidget",
  "name": "My Custom Widget",
  "version": "1.0.0",
  "author": "Your Name",
  "entry": "MyWidget.dll",
  "enabled": true,
  "multiple": false,
  "description": "Short plugin description"
}
```

- `id`: Unique plugin ID, also used as the translation namespace (`I18n::T("<WidgetId>", key)`) and user config filename prefix.
- `entry`: Plugin DLL filename.
- `enabled`: Controls whether the host loads this plugin.
- `multiple`:
  - `false` (single-instance): Config stored at `%APPDATA%\DeskVitals\widgets\<WidgetId>.json`; export via `DECLARE_WIDGET_PLUGIN`.
  - `true` (multi-instance): Supports creating/deleting instances from the tray menu; config stored at `widgets\<WidgetId>_<InstanceId>.json`; export via `DECLARE_MULTI_WIDGET_PLUGIN`.

---

## 3. C-ABI Contract (`WIDGET_API_VERSION = 105`)

Plugins export C-ABI entrypoints via `IWidgetHost.h` macros to guarantee binary compatibility checks and safe teardown:

- `uint32_t GetWidgetApiVersion()`: Currently `105`. Checked by `WidgetLoader` before instantiation.
- `IWidget* CreateWidget(IWidgetHost* host)`: Creates a single-instance widget.
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`: Creates a multi-instance widget with host-assigned `instanceId` (e.g. `"1"`, `"2"`).
- `void DestroyWidget(IWidget* widget)`: Destroys the widget while module reference pinning (`GetModuleHandleExW`) prevents premature unloading.

---

## 4. Widget Lifecycle

1. **Construction**: Store `host` and `instanceId` only; do not create Win32 windows or invoke virtual methods in the constructor.
2. **Two-Phase `Initialize(const WidgetMetadata& meta)`**:
   - `BaseWidget` loads default `config.json`, overlays user config, resolves safe initial coordinates, creates the layered/DComp window, invokes `OnInitialized()`, calls `SyncDatasetSubscriptions()`, and paints the first `Redraw()`.
3. **Runtime**:
   - Host dispatches `OnDatasetUpdated(const std::string& datasetId)` on the UI thread when subscribed datasets update.
   - `OnHostStateChanged()` fires when language, global units, or datasets change.
   - Selecting **Refresh** reloads JSON config and calls `OnRefresh()`.
4. **Teardown**: Unsubscribes all dataset fields, destroys the window, and releases GDI+/DComp surfaces cleanly.
