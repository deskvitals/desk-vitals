# WidgetSdk API リファレンス

ネイティブプラグイン開発で使用する主要な C++ インターフェースとヘルパーの概要です（完全な定義は `include/` 内の各ヘッダーを参照してください）。

---

## 1. `Monitor::BaseWidget`（`Widgets/BaseWidget.h`）

すべてのネイティブプラグインで推奨される基底クラスです。

### ライフサイクルと描画フック

| メソッド | 説明 |
| :--- | :--- |
| `void Redraw() override` | **必須**。`ShouldSkipRender()` でガードした上で、`BeginLayeredFrame()` と `CommitLayeredFrame()` の間で描画を行います |
| `void OnInitialized() override` | 設定が読み込まれ、Win32/DComp ウィンドウが作成された直後に呼び出されます |
| `void OnRefresh() override` | ユーザーが **更新** をクリックし、JSON 設定が再読み込みされた後に呼び出されます |
| `void OnDatasetUpdated(const std::string& datasetId) override` | いずれかのデータセットが更新された際にメイン UI スレッドで呼び出されます。`Redraw()` を呼ぶ前に対象 `datasetId` でフィルタリングしてください |
| `void OnHostStateChanged() override` | グローバル言語、単位スタイル、または利用可能なデータセットが変更されたときに発火します |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | 設定に座標情報が存在しない場合のフォールバックウィンドウ原点とサイズを返します |

### 設定の永続化とオンデマンドサブスクリプション

| メソッド | 説明 |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | デフォルト `config.json` とユーザー設定 JSON を読み込んだ後に呼び出され、カスタムキーを読み取ります |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | `SaveWidgetConfig()` 内で呼び出され、カスタムキーをシリアライズします |
| `std::string GetConfigSchemaName() const override` | プラグインローカルの `schemas/` が存在しない場合のフォールバック用グローバル Schema ファイル名（デフォルト `"widget-base.schema.json"`） |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | `SyncDatasetSubscriptions()` から呼び出されます。`dm.UpdateSubscription(...)` 経由で必要な `MetricField` ビットマスクを申告します |

### メニュー拡張、アイコン、ローカライズ

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**：Win32 コマンド ID を手動管理することなく、コンテキストメニューおよびトレイメニューにラジオ選択肢、チェックボックス、サブメニュー、ラムダ式を注入します。
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**：`true` を返して `sizePx × sizePx` のベクターアイコンを描画すると、プラグイングループ専用のトレイアイコンが表示されます。
- **`std::wstring Tr(const std::string& key) const`**：プラグインの `lang/<code>.json` から `<WidgetId>.<key>` を解決します。

### 描画ヘルパー

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**：滑らかなサイズ補間を処理し、ダブルバッファリングされた GDI+ `Graphics*` コンテキストを開始します。
- **`DrawWidgetBackground(...)`**：角丸カードのグラデーション、枠線、`OpacityMode`、`BackgroundImage` を描画します。
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**：DirectComposition（`WS_CHILD` 壁紙レイヤー）または `UpdateLayeredWindow`（`WS_POPUP`）へ自動的にコミットします。

---

## 2. `Monitor::IDatasetManager`（`Datasets/IDatasetManager.h`）

`m_host->GetDatasetManager()` から取得します：

- `std::vector<DatasetDescriptor> ListDatasets() const`：ローカルおよびリモートデータセットを列挙します（`id`、`type`、`displayName`、`builtIn`、`enabled`、`configured`、`connected`、`active`、`intervalMs` など）。
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`：単一データセットのメタデータを取得します。
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`：最新のイミュータブルなメトリクススナップショットを読み取ります。
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`：必要な `MetricField` フラグを宣言します（`fieldsMask == 0` でサブスクライブ解除）。
- `void ClearSubscriber(const std::string& subscriberKey)`：このサブスクライバーが保持するすべてのサブスクリプションを解除します。

---

## 3. `Monitor::DatasetSnapshot` と `MetricField`（`Datasets/DatasetSnapshot.h`）

### `MetricField` ビットマスク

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

### スナップショットフィールド概要

- **状態と機能**：`datasetId`、`enabled`、`configured`、`connected`、`hasData`、`supportedFields`（`snap.Supports(MetricField::Gpu)` で確認）、`errorMessage`、`timestampTicks`。
- **CPU**：`cpuPercent`、`cpuTemperature`、`cpuClockMhz`、`cpuPowerWatts`。
- **RAM / ディスク**：`ramPercent`、`ramUsedGb`、`ramTotalGb`、`diskPercent`、`diskUsedGb`、`diskTotalGb`、`diskReadBps`、`diskWriteBps`、`sessionDiskReadBytes`、`sessionDiskWriteBytes`、`topDiskProcesses`（`std::vector<ProcessDiskItem>`）。
- **GPU / FPS**：`gpuUtilization`、`gpuTemperature`、`gpuClockMhz`、`gpuPowerWatts`、`gpuVramUsedMb`、`gpuVramTotalMb`、`isFullScreenForeground`、`isFocusForeground`、`isGameForeground`、`gameProcessName`、`gameFps`、`frametimeMs`。
- **ネットワークとプロセス別通信量**：`netDownBps`、`netUpBps`、`sessionTotalInBytes`、`sessionTotalOutBytes`、`topProcesses`（`std::vector<ProcessNetworkItem>`）。

---

## 4. その他の便利なユーティリティ

- **`Monitor::IWidgetHost`**（`Widgets/IWidgetHost.h`）：`ExecuteHostCommand("telemetry.reset_session")` / `"telemetry.reset_disk_session"`、`CreateWidgetInstance` / `RemoveWidgetInstance`、`GetWidgetMenuLabelOrdinal`、`NotifyWidgetStateChanged`、および `RequestMemoryTrim` を提供します。
- **`Monitor::RenderHelper`**（`UI/RenderHelper.h`）：`GetCachedFont`、`GetCachedImage`、`ClearImageCache`、`ResolveLoadColor`、`SplitCapacityPair`、`FormatCapacityPair`、`DrawCardBackground`、`CreateRoundedRectanglePath` を提供します。
- **`Monitor::StringUtil`**（`Common/StringUtil.h`）：`Utf8ToWide` / `WideToUtf8`、`FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume`（グローバルのコンパクト / 標準 / ビット設定を反映）、`FormatTimeSpan` を提供します。
