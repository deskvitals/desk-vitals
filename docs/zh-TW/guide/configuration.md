# 設定與進階自訂

## 1. 設定目錄結構

預設情況下，使用者設定儲存於 Windows 漫遊 AppData 目錄：

```text
%APPDATA%\DeskMonitor\
├── app.json                    # 全域設定（ConfigVersion、開機自啟、語言、單位等）
├── backups\                    # 設定檔 Schema 遷移前自動儲存的快照備份
├── datasets\                   # 資料來源設定檔
│   ├── windows_local_1.json
│   └── linux_ssh_*.json
├── widgets\                    # 各元件執行個體設定與自訂資源
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   └── Table_1.json
└── log\                        # 執行日誌（app.log）與當機報告（crash.log）
```

> [!TIP]
> 若要攜帶式部署或多設定檔隔離，請在啟動 DeskMonitor 前將環境變數 `MONITOR_CONFIG_DIR` 設為任意目錄。所有設定、資料來源、元件與日誌檔案都會從該路徑讀寫。

---

## 2. 全域單位系統（系統匣 -> 設定 -> 單位）

DeskMonitor 提供兩種顯示格式與一個獨立的位元速率切換選項：

- **精簡（預設）**：極簡低佔位格式（例如 `1.2M/s`、`850K`）。
- **標準**：完整位元組單位格式（例如 `1.2 MB/s`、`850 KB`）。
- **網路速度使用位元（獨立核取方塊）**：僅將 **網路速度** 切換為 ISP 常見的位元率（`Mbps` / `Kbps`），磁碟吞吐量與累計流量則維持位元組單位。

---

## 3. 多語言支援

內建 **9 套完整的介面與 Schema 語系**，可從系統匣 **設定 -> 語言** 即時切換：

- 簡體中文（`zh-CN`）
- 繁體中文（`zh-TW`）
- English（`en-US`）
- 日本語（`ja-JP`）
- 한국어（`ko-KR`）
- Русский（`ru-RU`）
- Deutsch（`de-DE`）
- Español（`es-ES`）
- Português（`pt-BR`）

切換語言會立即更新所有選單、繪製標頭以及儲存於 JSON 設定檔中的 `$schema` URI。

---

## 4. JSON Schema 智慧提示與自訂外觀

每當您在元件或資料來源上開啟 **設定** 時，DeskMonitor 會在 JSON 檔案頂端寫入對應語系的 `$schema` URI。使用 VS Code 或現代編輯器開啟即可獲得自動補全、列舉提示與欄位說明。

主要進階自訂選項包含：

- **螢幕邊緣錨定**：使用 `Left` / `Right` 與 `Top` / `Bottom`（以 96-DPI 邏輯像素計算）取代固定的 `PosX` / `PosY`，讓元件在文字寬度動態變化時仍能穩固貼邊不漂移。
- **自訂背景圖片**：設定 `BackgroundImage`（絕對路徑，或相對於 `widgets/` 或外掛目錄的路徑）、`BackgroundImageMode`（`cover` / `contain` / `stretch` / `center`）與 `BackgroundImageOpacity`。
- **自訂宣告式 `Layout` 樹**：在 JSON 中加入 `"Layout": { ... }` 即可無須撰寫 C++ 程式碼直接覆寫繪製配置。詳見 [宣告式圖元 Layout 規範](../dev/declarative-layout.md)。
