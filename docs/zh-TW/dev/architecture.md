# 架構與 SDK 概觀

DeskMonitor 採用解耦的 **「微宿主（Micro-Host） + 共用開發套件（Shared WidgetSdk） + 動態外掛（Dynamic Plugin DLL）」** 三層架構，使第三方桌面元件無需重新編譯宿主應用程式即可獨立建置、發佈與更新。

---

## 1. 模組分層

| 模組 | 產物 | 職責 |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + 公開 `include/` 與 `lib/` | 匯出元件基底類別（`BaseWidget`）、視窗宿主（`FloatingWindowHost`）、GDI+/DComp 繪圖器（`LayeredCanvas`/`RenderHelper`）、宣告式 JSON 圖元（`Primitives`）、選單樹（`MenuTree`/`MenuBuilder`）、國際化（`I18n`）與資料來源契約（`IDatasetManager`/`DatasetSnapshot`） |
| **DeskMonitor Host** | `DeskMonitor.exe` | 單執行個體管理、系統匣控制器、外掛探索與載入（`WidgetLoader`）、遙測排程調度（`TelemetryEngine`/`DatasetManager`）以及全螢幕偵測（`ScreenDetector`） |
| **Widget Plugin** | `widgets/<Id>/<Entry>.dll` | 獨立的 C++20 DLL 外掛，實作自訂繪製、子選單與按需資料來源訂閱邏輯 |

---

## 2. 外掛目錄規範

啟動時，`WidgetLoader` 會掃描 `DeskMonitor.exe` 同層的 `widgets/<WidgetId>/` 目錄。每個外掛資料夾至少須包含 `widget.json` 與入口 DLL：

```text
widgets/
└── MyWidget/
    ├── widget.json              # 必需：外掛資訊清單（id / entry / multiple 等）
    ├── MyWidget.dll             # 必需：編譯後的外掛 DLL
    ├── config.json              # 選用：出廠預設設定
    ├── lang/                    # 選用：元件專屬語系包（<code>.json）
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # 選用：元件設定檔 JSON Schema
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### `widget.json` 資訊清單欄位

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

- `id`：唯一外掛識別碼，同時作為翻譯命名空間（`I18n::T("<WidgetId>", key)`）與使用者設定檔名稱前綴。
- `entry`：外掛 DLL 檔案名稱。
- `enabled`：控制宿主是否載入此外掛。
- `multiple`：
  - `false`（單執行個體）：設定檔儲存於 `%APPDATA%\DeskMonitor\widgets\<WidgetId>.json`；透過 `DECLARE_WIDGET_PLUGIN` 匯出。
  - `true`（多執行個體）：支援從系統匣選單建立/刪除執行個體；設定檔儲存於 `widgets\<WidgetId>_<InstanceId>.json`；透過 `DECLARE_MULTI_WIDGET_PLUGIN` 匯出。

---

## 3. C-ABI 介面契約（`WIDGET_API_VERSION = 105`）

外掛透過 `IWidgetHost.h` 提供的巨集匯出 C-ABI 進入點，以確保二進位相容性檢查與安全銷毀：

- `uint32_t GetWidgetApiVersion()`：目前版本為 `105`。`WidgetLoader` 會在具現化前核對版本號。
- `IWidget* CreateWidget(IWidgetHost* host)`：建立單執行個體元件。
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`：使用宿主指派的 `instanceId`（例如 `"1"`、`"2"`）建立多執行個體元件。
- `void DestroyWidget(IWidget* widget)`：銷毀元件，同時藉由模組參考計數釘選（`GetModuleHandleExW`）防止提前卸載造成當機。

---

## 4. 元件生命週期

1. **建構期**：僅儲存 `host` 與 `instanceId`；切勿在建構函式內建立 Win32 視窗或呼叫虛擬函式。
2. **兩階段 `Initialize(const WidgetMetadata& meta)`**：
   - `BaseWidget` 載入預設 `config.json`、覆蓋使用者設定、計算安全的初始座標、建立分層/DComp 視窗、呼叫 `OnInitialized()`、呼叫 `SyncDatasetSubscriptions()`，並繪製首幀 `Redraw()`。
3. **執行期**：
   - 當訂閱的資料來源更新時，宿主會在 UI 執行緒分派 `OnDatasetUpdated(const std::string& datasetId)`。
   - 當語言、全域單位或資料來源變更時，觸發 `OnHostStateChanged()`。
   - 選擇 **重新整理** 會重新載入 JSON 設定檔並呼叫 `OnRefresh()`。
4. **銷毀期**：取消訂閱所有資料來源欄位、銷毀視窗，並乾淨釋放 GDI+/DComp 表面資源。
