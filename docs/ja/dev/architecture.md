# アーキテクチャと SDK 概要

DeskMonitor は分離された **「マイクロホスト（Micro-Host） + 共有 WidgetSdk（Shared WidgetSdk） + 動的プラグイン DLL（Dynamic Plugin DLL）」** アーキテクチャを採用しており、ホストアプリケーションを再ビルドすることなくサードパーティ製デスクトップウィジェットを個別にビルド・配布・更新できます。

---

## 1. モジュール階層

| モジュール | 成果物 | 責務 |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + 公開 `include/` & `lib/` | ウィジェット基底クラス（`BaseWidget`）、ウィンドウホスト（`FloatingWindowHost`）、GDI+/DComp レンダラー（`LayeredCanvas`/`RenderHelper`）、宣言的 JSON プリミティブ（`Primitives`）、メニューツリー（`MenuTree`/`MenuBuilder`）、国際化（`I18n`）、およびデータセット契約（`IDatasetManager`/`DatasetSnapshot`）をエクスポート |
| **DeskMonitor Host** | `DeskMonitor.exe` | 単一インスタンス管理、トレイコントローラー、プラグイン検出（`WidgetLoader`）、テレメトリオーケストレーション（`TelemetryEngine`/`DatasetManager`）、およびフルスクリーン検出（`ScreenDetector`） |
| **Widget Plugin** | `widgets/<Id>/<Entry>.dll` | カスタム描画、サブメニュー、オンデマンドデータセットサブスクリプションを実装する独立した C++20 DLL |

---

## 2. プラグインディレクトリの規約

起動時、`WidgetLoader` は `DeskMonitor.exe` と同じ階層の `widgets/<WidgetId>/` をスキャンします。各プラグインフォルダには最低限 `widget.json` とエントリ DLL が必要です：

```text
widgets/
└── MyWidget/
    ├── widget.json              # 必須：プラグインマニフェスト（id / entry / multiple など）
    ├── MyWidget.dll             # 必須：コンパイル済みプラグイン DLL
    ├── config.json              # 任意：初期デフォルト設定
    ├── lang/                    # 任意：ウィジェット固有の翻訳ファイル（<code>.json）
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # 任意：ウィジェット設定用 JSON Schema
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### `widget.json` マニフェストフィールド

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

- `id`：一意のプラグイン ID。翻訳名前空間（`I18n::T("<WidgetId>", key)`）およびユーザー設定ファイル名のプレフィックスとしても使用されます。
- `entry`：プラグイン DLL のファイル名。
- `enabled`：ホストがこのプラグインを読み込むかどうかを制御します。
- `multiple`：
  - `false`（シングルインスタンス）：設定は `%APPDATA%\DeskMonitor\widgets\<WidgetId>.json` に保存され、`DECLARE_WIDGET_PLUGIN` でエクスポートします。
  - `true`（マルチインスタンス）：トレイメニューからインスタンスの作成/削除が可能になり、設定は `widgets\<WidgetId>_<InstanceId>.json` に保存され、`DECLARE_MULTI_WIDGET_PLUGIN` でエクスポートします。

---

## 3. C-ABI 契約（`WIDGET_API_VERSION = 105`）

プラグインは `IWidgetHost.h` のマクロを介して C-ABI エントリポイントをエクスポートし、バイナリ互換性チェックと安全な破棄を保証します：

- `uint32_t GetWidgetApiVersion()`：現在は `105`。インスタンス化前に `WidgetLoader` が検証します。
- `IWidget* CreateWidget(IWidgetHost* host)`：シングルインスタンスウィジェットを作成します。
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`：ホストから割り当てられた `instanceId`（例：`"1"`、`"2"`）を用いてマルチインスタンスウィジェットを作成します。
- `void DestroyWidget(IWidget* widget)`：モジュール参照ピン留め（`GetModuleHandleExW`）で早期アンロードを防ぎながらウィジェットを破棄します。

---

## 4. ウィジェットのライフサイクル

1. **コンストラクション**：`host` と `instanceId` のみを保持し、コンストラクタ内では Win32 ウィンドウの作成や仮想メソッドの呼び出しを行わないでください。
2. **2 フェーズ初期化 `Initialize(const WidgetMetadata& meta)`**：
   - `BaseWidget` がデフォルト `config.json` の読み込み、ユーザー設定の上書き、安全な初期座標の解決、レイヤード/DComp ウィンドウの作成、`OnInitialized()` の呼び出し、`SyncDatasetSubscriptions()` の呼び出し、および初回の `Redraw()` 描画を行います。
3. **ランタイム**：
   - サブスクライブ中のデータセットが更新されると、ホストは UI スレッド上で `OnDatasetUpdated(const std::string& datasetId)` をディスパッチします。
   - 言語、グローバル単位、またはデータセットが変更されると `OnHostStateChanged()` が発火します。
   - **更新** を選択すると JSON 設定が再読み込みされ、`OnRefresh()` が呼ばれます。
4. **終了処理**：すべてのデータセットフィールドのサブスクライブを解除し、ウィンドウを破棄して GDI+/DComp サーフェスをクリーンに解放します。
