# 設定與進階自訂

## 1. 設定檔存放路徑

預設情況下，使用者資料持久化儲存在系統使用者設定目錄（Windows 為 `%APPDATA%\DeskVitals\`，macOS 為 `~/Library/Application Support/DeskVitals/`）：

```text
%APPDATA%\DeskVitals\
├── app.json                    # 全域設定（ConfigVersion、開機自啟、語言、單位樣式等）
├── backups\                    # 設定版本自動升級前留存的快照備份目錄
├── datasets\                   # 資料來源設定檔目錄
│   ├── windows_local_1.json    # macOS 端為 macos_local_1.json
│   ├── linux_ssh_*.json
│   └── macos_ssh_*.json
├── widgets\                    # 各元件執行個體設定與自訂資源目錄
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   ├── Table_1.json
│   ├── Booster_1.json
│   └── Clock_1.json
└── log\                        # 按天切割的執行日誌（app-YYYY-MM-DD.log，自動保留 30 天）與當機紀錄（crash.log）
```

> [!TIP]
> 如需免安裝攜帶版或多環境隔離，可在啟動前設定環境變數 `DESKVITALS_CONFIG_DIR` 指向任意自訂目錄，程式將完全從該目錄讀寫 `app.json`、`datasets/`、`widgets/` 與 `log/`。

---

## 2. 全域單位規則（系統匣 -> 設定 -> 單位）

為了同時兼顧低干擾閱讀體驗與專業精度，全域單位提供兩個顯示層級外加一個獨立網速開關：

- **精簡（預設風格）**：簡潔低佔位格式（例如 `1.2M/s`、`850K`）。
- **標準**：完整標準位元組單位（例如 `1.2 MB/s`、`850 KB`）。
- **位元網速（獨立核取方塊）**：開啟後僅將 **網速** 切換為電信業者口徑的位元率（`Mbps` / `Kbps`），磁碟讀寫速度與流量累計容量仍維持位元組單位格式。

---

## 3. 多語言支援

目前內建 **9 種介面與 Schema 語言**，可在系統匣 **設定 -> 語言** 中即時切換：

- 简体中文（`zh-CN`）
- 繁體中文（`zh-TW`）
- English（`en-US`）
- 日本語（`ja-JP`）
- 한국어（`ko-KR`）
- Русский（`ru-RU`）
- Deutsch（`de-DE`）
- Español（`es-ES`）
- Português（`pt-BR`）

切換語言時，元件選單、繪製表頭以及儲存元件設定時自動寫入的 `$schema` 路徑皆會同步切換為對應語種。

---

## 4. JSON Schema 智慧提示與自訂外觀

透過元件右鍵選單開啟 **更多 -> 設定** 後，設定檔首行會自動關聯對應的本機 `$schema`（如 `schemas/zh-TW.schema.json` 或 `widget-base.schema.json`）。在 VS Code 等現代編輯器中開啟即可直接獲得列舉值提示、型別驗證與欄位中文說明。

常見擴充自訂能力包括：

- **螢幕邊緣錨定**：使用 `Left` / `Right` 與 `Top` / `Bottom`（以 96-DPI 邏輯像素計算）取代固定的 `PosX` / `PosY`。當元件內容動態變寬或變窄時，指定錨定邊會穩固貼邊不漂移。
- **自訂背景圖片**：設定 `BackgroundImage`（支援絕對路徑或相對於 `widgets/`、外掛目錄的路徑）、`BackgroundImageMode`（`cover` / `contain` / `stretch` / `center`）及 `BackgroundImageOpacity`。
- **自訂 `Layout` 圖元樹**：在設定檔中加入 `"Layout": { ... }` 即可用純 JSON 接管元件繪製配置，詳細寫法請參閱 [宣告式圖元 Layout 規範](../dev/declarative-layout.md)。
