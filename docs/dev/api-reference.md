# WidgetSdk 接口参考

本文档列出编写原生 C++ 插件时最常用的 SDK 接口与约束（详见 `include/` 对应头文件）。

---

## 1. `Monitor::BaseWidget`（`Widgets/BaseWidget.h`）

推荐所有插件直接继承 `BaseWidget`。

### 常用生命周期与渲染挂钩（重写）

| 方法 | 说明 |
| :--- | :--- |
| `void Redraw() override` | **必须实现**。首帧调用 `ShouldSkipRender()` 跳过隐藏态，再通过 `BeginLayeredFrame()` -> 绘制 -> `CommitLayeredFrame()` 提交透明分层帧或 DirectComposition 表面 |
| `void OnInitialized() override` | `Initialize` 完成配置读取与窗口创建后触发 |
| `void OnRefresh() override` | 用户点击菜单「刷新」且重新读取 JSON 配置后触发 |
| `void OnDatasetUpdated(const std::string& datasetId) override` | 任意数据源更新后由宿主主线程触发；组件应先比对是否为自己关注的 `datasetId` 再重绘 |
| `void OnHostStateChanged() override` | 语言、全局单位或数据源增删改后触发 |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | 返回无显式坐标或无锚点配置时的默认窗口位置与大小 |

### 配置持久化与按需订阅

| 方法 | 说明 |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | 在读取默认 `config.json` 与用户配置 JSON 后依次回调，读取自定义字段 |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | 在 `SaveWidgetConfig()` 写回文件时回调，保存自定义字段 |
| `std::string GetConfigSchemaName() const override` | 无插件局部 `schemas/` 时回退的公共 Schema 文件名（默认 `"widget-base.schema.json"`） |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | 组件开启/刷新/改配置时由 `SyncDatasetSubscriptions()` 调用，在此通过 `dm.UpdateSubscription(...)` 上报当前所需 `MetricField` 位掩码 |

### 菜单扩展、图标与多语言

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**：利用 `MenuBuilder` 向组件右键菜单与托盘子菜单注入单选项、复选框、子菜单和回调，无需手写 Win32 命令 ID。
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**：返回 `true` 并绘制 `sizePx × sizePx` 矢量图标后，托盘一级菜单将展示组件专属图标。
- **`std::wstring Tr(const std::string& key) const`**：自动拼接 `<WidgetId>.<key>` 查询插件自身 `lang/<code >.json` 翻译文本。

### 绘制辅助方法

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**：自动同步平滑尺寸过渡并开启双缓冲 GDI+ 绘图上下文（开启 ClearType 文字抗锯齿）。
- **`DrawWidgetBackground(...)`**：统一处理背景渐变、圆角边框、`OpacityMode` 透明度与 `BackgroundImage`。
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**：按当前 `WS_CHILD`（桌底 DComp）或 `WS_POPUP`（`UpdateLayeredWindow`）自动分流提交帧画面。

---

## 2. `Monitor::IDatasetManager`（`Datasets/IDatasetManager.h`）

通过 `m_host->GetDatasetManager()` 获取宿主数据源管理器：

- `std::vector<DatasetDescriptor> ListDatasets() const`：枚举本机与全部远端数据源摘要（`id`、`type`、`displayName`、`configured`、`connected`、`active`、`intervalMs` 等）。
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`：查询指定数据源元信息。
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`：读取最新只读指标快照。
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`：声明当前订阅字段并集；`fieldsMask == 0` 等价解除该源绑定。
- `void ClearSubscriber(const std::string& subscriberKey)`：一键清空该组件在所有源上的订阅。

---

## 3. `Monitor::DatasetSnapshot` 与 `MetricField`（`Datasets/DatasetSnapshot.h`）

### `MetricField` 按需位掩码

```cpp
MetricField::None       // 0
MetricField::Cpu        // 1 << 0
MetricField::Ram        // 1 << 1
MetricField::Disk       // 1 << 2
MetricField::Net        // 1 << 3
MetricField::Gpu        // 1 << 4
MetricField::Fps        // 1 << 5
MetricField::ProcessNet  // 1 << 6
MetricField::DiskIo      // 1 << 7
MetricField::ProcessDisk // 1 << 8
MetricField::GpuPower    // 1 << 9（独立于 Gpu，用于按需切换 NVML 防内存常驻）
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### `DatasetSnapshot` 常用字段摘要

- **状态与支持能力**：`datasetId`、`configured`、`connected`、`hasData`、`supportedFields`（可用 `snap.Supports(MetricField::Gpu)` 判断）、`errorMessage`、`timestampTicks`。
- **CPU**：`cpuPercent`、`cpuTemperature`、`cpuTempUnavailableReason`（`CpuTempUnavailableReason`：`None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`）、`cpuClockMhz`、`cpuPowerWatts`、`cpuPowerUnavailable`。
- **RAM / 磁盘**：`ramPercent`、`ramUsedGb`、`ramTotalGb`、`diskPercent`、`diskUsedGb`、`diskTotalGb`、`diskReadBps`、`diskWriteBps`、`sessionDiskReadBytes`、`sessionDiskWriteBytes`、`procDiskRequiresRoot`、`diskVolumes`、`topDiskProcesses`（`std::vector<ProcessDiskItem>`）。
- **GPU / FPS**：`gpuUnavailable`、`gpuUtilization`、`gpuTemperature`、`gpuClockMhz`、`gpuPowerWatts`、`gpuVramUsedMb`、`gpuVramTotalMb`、`isFullScreenForeground`、`isFocusForeground`、`isGameForeground`、`gameProcessName`、`gameFps`、`frametimeMs`。
- **网络与进程流量**：`netDownBps`、`netUpBps`、`sessionTotalInBytes`、`sessionTotalOutBytes`、`topProcesses`（`std::vector<ProcessNetworkItem>`）。

---

## 4. 其它常用工具类

- **`Monitor::IWidgetHost`**（`Widgets/IWidgetHost.h`）：支持 `ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`、`CreateWidgetInstance` / `RemoveWidgetInstance`、`GetWidgetMenuLabelOrdinal`（为同名组件提供稳定编号）、`NotifyWidgetStateChanged`、`RequestMemoryTrim`。
- **`Monitor::RenderHelper`**（`UI/RenderHelper.h`）：提供 `GetCachedFont`、`GetCachedImage`、`ClearImageCache`、`ResolveLoadColor`、`SplitCapacityPair`、`FormatCapacityPair`、`DrawCardBackground`、`CreateRoundedRectanglePath`。
- **`Monitor::StringUtil`**（`Common/StringUtil.h`）：提供 `Utf8ToWide` / `WideToUtf8`、`FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume`（自动响应全局紧凑 / 标准 / 比特网速设置）、`FormatTimeSpan`。
