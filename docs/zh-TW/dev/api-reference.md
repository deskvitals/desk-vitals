# WidgetSdk API 參考

本文件列出撰寫原生 C++ 外掛時最常用的 SDK 介面與約定（詳見 `include/` 對應標頭檔）。

---

## 1. `Monitor::BaseWidget`（`Widgets/BaseWidget.h`）

建議所有外掛直接繼承 `BaseWidget`。

### 常用生命週期與繪製掛鉤（覆寫）

| 方法 | 說明 |
| :--- | :--- |
| `void Redraw() override` | **必須實作**。首幀呼叫 `ShouldSkipRender()` 跳過隱藏狀態，再透過 `BeginLayeredFrame()` -> 繪製 -> `CommitLayeredFrame()` 提交透明分層幀或 DirectComposition 表面 |
| `void OnInitialized() override` | `Initialize` 完成設定讀取與視窗建立後觸發 |
| `void OnRefresh() override` | 使用者點擊選單「重新整理」且重新讀取 JSON 設定檔後觸發 |
| `void OnDatasetUpdated(const std::string& datasetId) override` | 任意資料來源更新後由宿主主執行緒觸發；元件應先比對是否為自己關注的 `datasetId` 再重繪 |
| `void OnHostStateChanged() override` | 語言、全域單位或資料來源增刪改後觸發 |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | 回傳無明確座標或無錨點設定時的預設視窗位置與大小 |

### 設定持久化與按需訂閱

| 方法 | 說明 |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | 於讀取預設 `config.json` 與使用者設定 JSON 後依序回呼，讀取自訂欄位 |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | 於 `SaveWidgetConfig()` 寫回檔案時回呼，儲存自訂欄位 |
| `std::string GetConfigSchemaName() const override` | 無外掛局部 `schemas/` 時回退的共用 Schema 檔名（預設 `"widget-base.schema.json"`） |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | 元件開啟/重新整理/修改設定時由 `SyncDatasetSubscriptions()` 呼叫，在此透過 `dm.UpdateSubscription(...)` 回報目前所需 `MetricField` 位元遮罩 |

### 選單擴充、圖示與多語言

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**：利用 `MenuBuilder` 向元件右鍵選單與系統匣子選單注入單選項目、核取方塊、子選單與回呼，無須手寫 Win32 命令 ID。
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**：回傳 `true` 並繪製 `sizePx × sizePx` 向量圖示後，系統匣一級選單將顯示元件專屬圖示。
- **`std::wstring Tr(const std::string& key) const`**：自動拼接 `<WidgetId>.<key>` 查詢外掛自身 `lang/<code>.json` 翻譯文字。

### 繪製輔助方法

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**：自動同步平滑尺寸過渡並開啟雙緩衝 GDI+ 繪圖環境（啟用 ClearType 文字反鋸齒）。
- **`DrawWidgetBackground(...)`**：統一處理背景漸層、圓角邊框、`OpacityMode` 透明度與 `BackgroundImage`。
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**：依目前 `WS_CHILD`（桌底 DComp）或 `WS_POPUP`（`UpdateLayeredWindow`）自動分流提交畫面。

---

## 2. `Monitor::IDatasetManager`（`Datasets/IDatasetManager.h`）

透過 `m_host->GetDatasetManager()` 取得宿主資料來源管理器：

- `std::vector<DatasetDescriptor> ListDatasets() const`：列舉本機與全部遠端資料來源摘要（`id`、`type`、`displayName`、`configured`、`connected`、`active`、`intervalMs` 等）。
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`：查詢指定資料來源中繼資料。
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`：讀取最新唯讀指標快照。
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`：宣告目前訂閱欄位聯集；`fieldsMask == 0` 等價解除該來源繫結。
- `void ClearSubscriber(const std::string& subscriberKey)`：一鍵清空該元件在所有來源上的訂閱。

---

## 3. `Monitor::DatasetSnapshot` 與 `MetricField`（`Datasets/DatasetSnapshot.h`）

### `MetricField` 按需位元遮罩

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
MetricField::GpuPower    // 1 << 9（獨立於 Gpu，用於按需切換 NVML 以防記憶體常駐）
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### `DatasetSnapshot` 常用欄位摘要

- **狀態與支援能力**：`datasetId`、`configured`、`connected`、`hasData`、`supportedFields`（可用 `snap.Supports(MetricField::Gpu)` 判斷）、`errorMessage`、`timestampTicks`。
- **CPU**：`cpuPercent`、`cpuTemperature`、`cpuTempUnavailableReason`（`CpuTempUnavailableReason`：`None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`）、`cpuClockMhz`、`cpuPowerWatts`、`cpuPowerUnavailable`。
- **RAM / 磁碟**：`ramPercent`、`ramUsedGb`、`ramTotalGb`、`diskPercent`、`diskUsedGb`、`diskTotalGb`、`diskReadBps`、`diskWriteBps`、`sessionDiskReadBytes`、`sessionDiskWriteBytes`、`procDiskRequiresRoot`、`diskVolumes`、`topDiskProcesses`（`std::vector<ProcessDiskItem>`）。
- **GPU / FPS**：`gpuUnavailable`、`gpuUtilization`、`gpuTemperature`、`gpuClockMhz`、`gpuPowerWatts`、`gpuVramUsedMb`、`gpuVramTotalMb`、`isFullScreenForeground`、`isFocusForeground`、`isGameForeground`、`gameProcessName`、`gameFps`、`frametimeMs`。
- **網路與處理程序流量**：`netDownBps`、`netUpBps`、`sessionTotalInBytes`、`sessionTotalOutBytes`、`topProcesses`（`std::vector<ProcessNetworkItem>`）。

---

## 4. 其他常用工具類別

- **`Monitor::IWidgetHost`**（`Widgets/IWidgetHost.h`）：支援 `ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`、`CreateWidgetInstance` / `RemoveWidgetInstance`、`GetWidgetMenuLabelOrdinal`（為同名元件提供穩定編號）、`NotifyWidgetStateChanged`、`RequestMemoryTrim`。
- **`Monitor::RenderHelper`**（`UI/RenderHelper.h`）：提供 `GetCachedFont`、`GetCachedImage`、`ClearImageCache`、`ResolveLoadColor`、`SplitCapacityPair`、`FormatCapacityPair`、`DrawCardBackground`、`CreateRoundedRectanglePath`。
- **`Monitor::StringUtil`**（`Common/StringUtil.h`）：提供 `Utf8ToWide` / `WideToUtf8`、`FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume`（自動回應全域精簡 / 標準 / 位元網速設定）、`FormatTimeSpan`。
