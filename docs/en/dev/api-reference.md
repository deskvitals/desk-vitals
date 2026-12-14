# WidgetSdk API Reference

This document summarizes the most commonly used SDK interfaces and conventions for writing native C++ plugins (see the corresponding headers under `include/` for full details).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Recommended base class for all native plugins.

### Lifecycle & Rendering Hooks (Override)

| Method | Description |
| :--- | :--- |
| `void Redraw() override` | **Required**. Call `ShouldSkipRender()` first to skip hidden states, then render between `BeginLayeredFrame()` and `CommitLayeredFrame()` to commit a transparent layered frame or DirectComposition surface |
| `void OnInitialized() override` | Triggered after `Initialize` finishes loading config and creating the window |
| `void OnRefresh() override` | Triggered after the user clicks **Refresh** and JSON config is reloaded |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Called on the host main thread whenever any dataset updates; check whether `datasetId` matches your target before redrawing |
| `void OnHostStateChanged() override` | Triggered when language, global units, or dataset list changes |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Returns the fallback window position and size when no explicit coordinates or anchors are configured |

### Config Persistence & On-Demand Subscriptions

| Method | Description |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Invoked sequentially after loading default `config.json` and user config JSON to read custom fields |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Invoked during `SaveWidgetConfig()` to serialize custom fields |
| `std::string GetConfigSchemaName() const override` | Fallback shared Schema filename when plugin-local `schemas/` is absent (default `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Called by `SyncDatasetSubscriptions()` on enable/refresh/config changes; report required `MetricField` bitmasks via `dm.UpdateSubscription(...)` |

### Menu Extensions, Icons & Localization

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Use `MenuBuilder` to inject radio items, checkboxes, submenus, and callbacks into widget context menus and tray submenus without manually managing Win32 command IDs.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: Return `true` and draw a `sizePx × sizePx` vector icon to display a custom plugin icon in the top-level tray menu.
- **`std::wstring Tr(const std::string& key) const`**: Automatically joins `<WidgetId>.<key>` to look up translated strings from the plugin's `lang/<code>.json`.

### Drawing Helpers

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: Synchronizes smooth size transitions and opens a double-buffered GDI+ drawing context (with ClearType text antialiasing enabled).
- **`DrawWidgetBackground(...)`**: Uniformly handles background gradients, rounded borders, `OpacityMode`, and `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: Automatically dispatches frame submission to `WS_CHILD` (wallpaper-layer DComp) or `WS_POPUP` (`UpdateLayeredWindow`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Obtained via `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: Enumerates summaries of local and all remote datasets (`id`, `type`, `displayName`, `configured`, `connected`, `active`, `intervalMs`, etc.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: Queries metadata for a specific dataset.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: Reads the latest read-only metric snapshot.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: Declares the union of subscribed fields; `fieldsMask == 0` unsubscribes from that dataset.
- `void ClearSubscriber(const std::string& subscriberKey)`: Clears all subscriptions owned by this widget across all datasets.

---

## 3. `Monitor::DatasetSnapshot` & `MetricField` (`Datasets/DatasetSnapshot.h`)

### `MetricField` On-Demand Bitmask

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
MetricField::GpuPower    // 1 << 9 (separate from Gpu for on-demand NVML switching to avoid idle memory residency)
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### `DatasetSnapshot` Common Fields Summary

- **State & Capabilities**: `datasetId`, `configured`, `connected`, `hasData`, `supportedFields` (check with `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuTempUnavailableReason` (`CpuTempUnavailableReason`: `None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`), `cpuClockMhz`, `cpuPowerWatts`, `cpuPowerUnavailable`.
- **RAM / Disk**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `procDiskRequiresRoot`, `diskVolumes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUnavailable`, `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Network & Per-Process Traffic**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Other Useful Utilities

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): Supports `ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal` (provides stable ordinals for same-named widgets), `NotifyWidgetStateChanged`, and `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): Provides `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground`, and `CreateRoundedRectanglePath`.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): Provides `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (automatically respecting global Compact / Standard / Bits speed settings), and `FormatTimeSpan`.
