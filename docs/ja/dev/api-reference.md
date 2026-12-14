# WidgetSdk API リファレンス

このドキュメントでは、ネイティブ C++ プラグイン開発時によく使用する SDK インターフェースと制約をまとめています（完全な定義は `include/` 配下の各ヘッダーファイルを参照してください）。

---

## 1. `Monitor::BaseWidget`（`Widgets/BaseWidget.h`）

すべてのプラグインで直接継承することを推奨する基底クラスです。

### 主なライフサイクルと描画フック（オーバーライド）

| メソッド | 説明 |
| :--- | :--- |
| `void Redraw() override` | **必須実装**。冒頭で `ShouldSkipRender()` を呼び出して非表示状態をスキップした上で、`BeginLayeredFrame()` -> 描画 -> `CommitLayeredFrame()` の流れで透過レイヤードフレームまたは DirectComposition サーフェスをコミットします |
| `void OnInitialized() override` | `Initialize` で設定読み込みとウィンドウ作成が完了した直後に呼ばれます |
| `void OnRefresh() override` | ユーザーがメニューの「更新」をクリックし、JSON 設定が再読み込みされた後に呼ばれます |
| `void OnDatasetUpdated(const std::string& datasetId) override` | いずれかのデータセットが更新された際にホストのメインスレッドから呼ばれます。ウィジェット側で自身が監視する `datasetId` と一致するか確認してから再描画してください |
| `void OnHostStateChanged() override` | 言語、グローバル単位、またはデータセットの追加・削除・変更が行われた際に発火します |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | 明示的な座標やアンカー設定が存在しない場合のデフォルトウィンドウ位置とサイズを返します |

### 設定の永続化とオンデマンド購読

| メソッド | 説明 |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | デフォルトの `config.json` とユーザー設定 JSON を読み込んだ後に順次呼ばれ、カスタムフィールドを読み取ります |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | `SaveWidgetConfig()` でファイルへ書き戻す際に呼ばれ、カスタムフィールドを保存します |
| `std::string GetConfigSchemaName() const override` | プラグインローカルの `schemas/` が存在しない場合にフォールバックする共通 Schema ファイル名（デフォルト `"widget-base.schema.json"`） |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | ウィジェットの有効化・更新・設定変更時に `SyncDatasetSubscriptions()` から呼ばれます。ここで `dm.UpdateSubscription(...)` を呼び出して現在必要な `MetricField` ビットマスクを申告します |

### メニュー拡張、アイコン、多言語

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**：`MenuBuilder` を用いてウィジェットの右クリックメニューやトレイサブメニューへラジオ項目、チェックボックス、サブメニュー、コールバックを注入できます。Win32 コマンド ID を手書きする必要はありません。
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**：`true` を返して `sizePx × sizePx` のベクターアイコンを描画すると、トレイのトップレベルメニューにウィジェット専用アイコンが表示されます。
- **`std::wstring Tr(const std::string& key) const`**：`<WidgetId>.<key>` を自動連結し、プラグイン自身の `lang/<code>.json` から翻訳テキストを検索します。

### 描画ヘルパーメソッド

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**：滑らかなサイズ補間を自動同期し、ダブルバッファリングされた GDI+ 描画コンテキスト（ClearType 文字アンチエイリアス有効）を開始します。
- **`DrawWidgetBackground(...)`**：背景グラデーション、角丸枠線、`OpacityMode` 透明度、および `BackgroundImage` を一括処理します。
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**：現在の `WS_CHILD`（壁紙層 DComp）または `WS_POPUP`（`UpdateLayeredWindow`）に応じてフレーム出力先を自動振り分けしてコミットします。

---

## 2. `Monitor::IDatasetManager`（`Datasets/IDatasetManager.h`）

`m_host->GetDatasetManager()` からホストのデータセットマネージャーを取得します：

- `std::vector<DatasetDescriptor> ListDatasets() const`：ローカルおよびすべてのリモートデータセットの概要（`id`、`type`、`displayName`、`configured`、`connected`、`active`、`intervalMs` など）を列挙します。
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`：指定したデータセットのメタ情報を検索します。
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`：最新の読み取り専用メトリクススナップショットを取得します。
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`：現在購読するフィールドの和集合を宣言します。`fieldsMask == 0` はそのソースへのバインド解除と同等です。
- `void ClearSubscriber(const std::string& subscriberKey)`：このウィジェットがすべてのソース上に持つ購読を一括解除します。

---

## 3. `Monitor::DatasetSnapshot` と `MetricField`（`Datasets/DatasetSnapshot.h`）

### `MetricField` オンデマンドビットマスク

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
MetricField::GpuPower    // 1 << 9（Gpu とは独立。メモリ常駐を防ぐためオンデマンドで NVML へ切り替える用途）
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### `DatasetSnapshot` 主なフィールド概要

- **状態とサポート機能**：`datasetId`、`configured`、`connected`、`hasData`、`supportedFields`（`snap.Supports(MetricField::Gpu)` で判定可能）、`errorMessage`、`timestampTicks`。
- **CPU**：`cpuPercent`、`cpuTemperature`、`cpuTempUnavailableReason`（`CpuTempUnavailableReason`：`None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`）、`cpuClockMhz`、`cpuPowerWatts`、`cpuPowerUnavailable`。
- **RAM / ディスク**：`ramPercent`、`ramUsedGb`、`ramTotalGb`、`diskPercent`、`diskUsedGb`、`diskTotalGb`、`diskReadBps`、`diskWriteBps`、`sessionDiskReadBytes`、`sessionDiskWriteBytes`、`procDiskRequiresRoot`、`diskVolumes`、`topDiskProcesses`（`std::vector<ProcessDiskItem>`）。
- **GPU / FPS**：`gpuUnavailable`、`gpuUtilization`、`gpuTemperature`、`gpuClockMhz`、`gpuPowerWatts`、`gpuVramUsedMb`、`gpuVramTotalMb`、`isFullScreenForeground`、`isFocusForeground`、`isGameForeground`、`gameProcessName`、`gameFps`、`frametimeMs`。
- **ネットワークとプロセス別通信量**：`netDownBps`、`netUpBps`、`sessionTotalInBytes`、`sessionTotalOutBytes`、`topProcesses`（`std::vector<ProcessNetworkItem>`）。

---

## 4. その他の主なユーティリティクラス

- **`Monitor::IWidgetHost`**（`Widgets/IWidgetHost.h`）：`ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`、`CreateWidgetInstance` / `RemoveWidgetInstance`、`GetWidgetMenuLabelOrdinal`（同名ウィジェットへ安定した連番を付与）、`NotifyWidgetStateChanged`、`RequestMemoryTrim` をサポートします。
- **`Monitor::RenderHelper`**（`UI/RenderHelper.h`）：`GetCachedFont`、`GetCachedImage`、`ClearImageCache`、`ResolveLoadColor`、`SplitCapacityPair`、`FormatCapacityPair`、`DrawCardBackground`、`CreateRoundedRectanglePath` を提供します。
- **`Monitor::StringUtil`**（`Common/StringUtil.h`）：`Utf8ToWide` / `WideToUtf8`、`FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume`（グローバルのコンパクト / 標準 / ビット単位速度設定に自動追従）、`FormatTimeSpan` を提供します。
