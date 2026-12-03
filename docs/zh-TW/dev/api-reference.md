# WidgetSdk API 參考

本文彙整原生外掛開發常用的核心 C++ 介面與輔助工具（完整定義請參閱 `include/` 目錄下的標頭檔）。

---

## 1. `Monitor::BaseWidget`（`Widgets/BaseWidget.h`）

建議所有原生外掛皆繼承此基底類別。

### 生命週期與繪製掛鉤

| 方法 | 說明 |
| :--- | :--- |
| `void Redraw() override` | **必填**。先呼叫 `ShouldSkipRender()` 防護，接著在 `BeginLayeredFrame()` 與 `CommitLayeredFrame()` 之間完成繪製 |
| `void OnInitialized() override` | 設定載入完畢且 Win32/DComp 視窗建立後觸發 |
| `void OnRefresh() override` | 使用者點擊 **重新整理** 且 JSON 設定重新載入後觸發 |
| `void OnDatasetUpdated(const std::string& datasetId) override` | 任一資料來源更新時於主 UI 執行緒呼叫；呼叫 `Redraw()` 前請先依目標 `datasetId` 篩選 |
| `void OnHostStateChanged() override` | 當全域語言、單位樣式或可用資料來源變更時觸發 |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | 當設定檔無座標資訊時提供預設視窗原點與尺寸 |

### 設定持久化與按需訂閱

| 方法 | 說明 |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | 載入預設 `config.json` 與使用者設定 JSON 後呼叫，用於讀取自訂欄位 |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | 於 `SaveWidgetConfig()` 內部呼叫，用於序列化自訂欄位 |
| `std::string GetConfigSchemaName() const override` | 當外掛本地 `schemas/` 不存在時的後備全域 Schema 檔名（預設 `"widget-base.schema.json"`） |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | 由 `SyncDatasetSubscriptions()` 呼叫；透過 `dm.UpdateSubscription(...)` 回報所需的 `MetricField` 位元遮罩 |

### 選單擴充、圖示與在地化

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**：向右鍵選單與系統匣選單注入單選項目、核取方塊、子選單與 Lambda 回呼，無須手動管理 Win32 命令 ID。
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**：回傳 `true` 並繪製 `sizePx × sizePx` 向量圖示，即可為您的外掛群組顯示專屬系統匣圖示。
- **`std::wstring Tr(const std::string& key) const`**：從外掛的 `lang/<code>.json` 解析 `<WidgetId>.<key>` 翻譯字串。

### 繪圖輔助方法

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**：處理平滑尺寸補間並開啟雙緩衝 GDI+ `Graphics*` 繪圖環境。
- **`DrawWidgetBackground(...)`**：繪製圓角卡片漸層、邊框、`OpacityMode` 與 `BackgroundImage`。
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**：自動提交至 DirectComposition（`WS_CHILD` 桌布圖層）或 `UpdateLayeredWindow`（`WS_POPUP`）。

---

## 2. `Monitor::IDatasetManager`（`Datasets/IDatasetManager.h`）

透過 `m_host->GetDatasetManager()` 取得：

- `std::vector<DatasetDescriptor> ListDatasets() const`：列舉本機與遠端資料來源（`id`、`type`、`displayName`、`builtIn`、`enabled`、`configured`、`connected`、`active`、`intervalMs` 等）。
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`：查詢單一資料來源的中繼資料。
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`：讀取最新的不可變指標快照。
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`：宣告所需的 `MetricField` 旗標（`fieldsMask == 0` 代表取消訂閱）。
- `void ClearSubscriber(const std::string& subscriberKey)`：清除此訂閱者擁有的所有訂閱。

---

## 3. `Monitor::DatasetSnapshot` 與 `MetricField`（`Datasets/DatasetSnapshot.h`）

### `MetricField` 位元遮罩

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

### 快照欄位摘要

- **狀態與能力**：`datasetId`、`enabled`、`configured`、`connected`、`hasData`、`supportedFields`（透過 `snap.Supports(MetricField::Gpu)` 檢查）、`errorMessage`、`timestampTicks`。
- **CPU**：`cpuPercent`、`cpuTemperature`、`cpuClockMhz`、`cpuPowerWatts`。
- **RAM / 磁碟**：`ramPercent`、`ramUsedGb`、`ramTotalGb`、`diskPercent`、`diskUsedGb`、`diskTotalGb`、`diskReadBps`、`diskWriteBps`、`sessionDiskReadBytes`、`sessionDiskWriteBytes`、`topDiskProcesses`（`std::vector<ProcessDiskItem>`）。
- **GPU / FPS**：`gpuUtilization`、`gpuTemperature`、`gpuClockMhz`、`gpuPowerWatts`、`gpuVramUsedMb`、`gpuVramTotalMb`、`isFullScreenForeground`、`isFocusForeground`、`isGameForeground`、`gameProcessName`、`gameFps`、`frametimeMs`。
- **網路與處理程序級流量**：`netDownBps`、`netUpBps`、`sessionTotalInBytes`、`sessionTotalOutBytes`、`topProcesses`（`std::vector<ProcessNetworkItem>`）。

---

## 4. 其他實用工具

- **`Monitor::IWidgetHost`**（`Widgets/IWidgetHost.h`）：提供 `ExecuteHostCommand("telemetry.reset_session")` / `"telemetry.reset_disk_session"`、`CreateWidgetInstance` / `RemoveWidgetInstance`、`GetWidgetMenuLabelOrdinal`、`NotifyWidgetStateChanged` 與 `RequestMemoryTrim`。
- **`Monitor::RenderHelper`**（`UI/RenderHelper.h`）：提供 `GetCachedFont`、`GetCachedImage`、`ClearImageCache`、`ResolveLoadColor`、`SplitCapacityPair`、`FormatCapacityPair`、`DrawCardBackground` 與 `CreateRoundedRectanglePath`。
- **`Monitor::StringUtil`**（`Common/StringUtil.h`）：提供 `Utf8ToWide` / `WideToUtf8`、`FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume`（遵循全域精簡 / 標準 / 位元設定）以及 `FormatTimeSpan`。
