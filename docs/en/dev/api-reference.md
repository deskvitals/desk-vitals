# WidgetSdk API Reference

Summary of key C++ interfaces and helpers for native plugin development (see headers in `sdk/include/` for full definitions).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Recommended base class for all native plugins.

### Lifecycle & Rendering Hooks

| Method | Description |
| :--- | :--- |
| `void Redraw() override` | **Required**. Guard with `ShouldSkipRender()`, then draw between `BeginLayeredFrame()` and `CommitLayeredFrame()` |
| `void OnInitialized() override` | Invoked once config is loaded and the Win32/DComp window is created |
| `void OnRefresh() override` | Invoked when the user clicks **Refresh** and JSON config is reloaded |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Called on the main UI thread when any dataset refreshes; filter by target `datasetId` before calling `Redraw()` |
| `void OnHostStateChanged() override` | Triggered when global language, unit style, or available datasets change |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Provides fallback window origin and size when no config coordinates exist |

### Config Persistence & On-Demand Subscriptions

| Method | Description |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Called after loading default `config.json` and user config JSON to read custom keys |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Called inside `SaveWidgetConfig()` to serialize custom keys |
| `std::string GetConfigSchemaName() const override` | Fallback global schema filename when plugin-local `schemas/` is absent (default `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Called by `SyncDatasetSubscriptions()`; report required `MetricField` bitmasks via `dm.UpdateSubscription(...)` |

### Menu Extensions, Icons & Localization

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Inject radio options, checkboxes, submenus, and lambdas into context and tray menus without managing Win32 command IDs.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: Return `true` and draw a `sizePx × sizePx` vector icon to display a custom tray icon for your plugin group.
- **`std::wstring Tr(const std::string& key) const`**: Resolves `<WidgetId>.<key>` from the plugin's `lang/<code>.json`.

### Drawing Helpers

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: Handles smooth size interpolation and opens a double-buffered GDI+ `Graphics*` context.
- **`DrawWidgetBackground(...)`**: Renders rounded card gradients, borders, `OpacityMode`, and `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: Automatically commits either to DirectComposition (`WS_CHILD` wallpaper layer) or `UpdateLayeredWindow` (`WS_POPUP`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Obtained via `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: Enumerates local and remote datasets (`id`, `type`, `displayName`, `builtIn`, `enabled`, `configured`, `connected`, `active`, `intervalMs`, etc.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: Queries metadata for a single dataset.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: Reads the latest immutable metric snapshot.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: Declares required `MetricField` flags (`fieldsMask == 0` unsubscribes).
- `void ClearSubscriber(const std::string& subscriberKey)`: Clears all subscriptions owned by this subscriber.

---

## 3. `Monitor::DatasetSnapshot` & `MetricField` (`Datasets/DatasetSnapshot.h`)

### `MetricField` Bitmask

```cpp
MetricField::None        // 0
MetricField::Cpu         // 1 << 0
MetricField::Ram         // 1 << 1
MetricField::Disk        // 1 << 2
MetricField::Net         // 1 << 3
MetricField::Gpu         // 1 << 4
MetricField::Fps         // 1 << 5
MetricField::ProcessNet  // 1 << 6
MetricField::DiskIo      // 1 << 7
MetricField::ProcessDisk // 1 << 8
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### Snapshot Fields Summary

- **State & Capabilities**: `datasetId`, `enabled`, `configured`, `connected`, `hasData`, `supportedFields` (check via `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuClockMhz`, `cpuPowerWatts`.
- **RAM / Disk**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Network & Per-Process Traffic**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Other Useful Utilities

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): Exposes `ExecuteHostCommand("telemetry.reset_session")` / `"telemetry.reset_disk_session"`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal`, `NotifyWidgetStateChanged`, and `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): Provides `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground`, and `CreateRoundedRectanglePath`.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): Provides `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (respecting global Compact / Standard / Bits settings), and `FormatTimeSpan`.
