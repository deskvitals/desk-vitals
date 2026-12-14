# 資料來源管理

DeskVitals 將「資料擷取」與「元件繪製」解耦。無論有多少個元件同時檢視本機狀態或同一台遠端伺服器，宿主只會維護一份共享擷取通道，並依所有可見元件的訂閱欄位聯集進行取樣。

---

## 1. 本機資料來源（`windows_local_1` / `macos_local_1`）

程式首次啟動時內建本機資料來源（Windows 為 `datasets/windows_local_1.json`，macOS 為 `datasets/macos_local_1.json`）：

- **支援指標**：CPU（佔用率/時脈/溫度/功耗）、RAM、磁碟容量、磁碟讀寫速率（DiskIo）、網卡上下行與累計流量（Net）、處理程序級網路佔用（ProcessNet）、處理程序級磁碟 I/O（ProcessDisk）、GPU（佔用/溫度/時脈/功耗/視訊記憶體）與全螢幕遊戲 FPS。
- **取樣頻率**：支援 `0.5 秒`（`500ms`）、`1 秒`（`1000ms`）、`2 秒`（`2000ms`）。
- **零開銷休眠**：當所有元件皆隱藏或取消繫結本機資料來源時，背景擷取執行緒自動進入休眠狀態，並釋放重型驅動模組與冷記憶體分頁。

### Windows 本機硬體遙測策略

為兼顧**極低常駐記憶體、高準確性與商店合規性**，Windows 本機擷取器全面採用「策略鏈 + 嚴格按需載入」機制，並在每日日誌中明確記錄實際啟用的驅動 DLL 與降級原因：

| 感測器類別 | 擷取策略與降級鏈 | 說明 |
| :--- | :--- | :--- |
| **CPU 功耗** | 原生 Windows EMI（`GUID_DEVICE_ENERGY_METER` RAPL） | 零 `pdh.dll` / `wbemprox.dll` 駐留，直接讀取硬體能量計數器 |
| **CPU 溫度** | **官網直發版**：可選 [PawnIO](https://pawnio.eu/) 驅動程式（Intel MSR / AMD Zen SMN）→ 原生免驅動 ACPI 熱區<br>**商店版（Microsoft Store / Steam）**：僅原生免驅動 ACPI 熱區 | 不捆綁任何 `.sys` 核心驅動程式、不強制彈出 UAC；商店版於編譯期徹底移除 PawnIO 程式碼與位元組碼。主機板無可用感測器時選單自動反灰並提示原因，絕不估算或偽造讀數 |
| **GPU 監控** | NVIDIA（輕量 `NvAPI` 與 `NVML` 嚴格互斥）→ AMD（`ADL2`）→ Intel / 通用（`D3DKMT`） | NVIDIA 顯示卡預設僅載入輕量 `nvapi64.dll`（約 2.3 MB）；僅當使用者明確勾選 GPU 功耗且 NvAPI 未提供功耗資料時，先卸載 `nvapi64.dll` 再互斥切換至 `nvml.dll`，絕不雙重載入 |
| **遊戲 FPS** | 處理程序內輕量 ETW（DXGI / D3D / Vulkan）→ NVIDIA FrameView SDK | 僅在偵測到遊戲處於前景且訂閱 FPS 時按需啟動；未擷取到真實幀率時顯示 `-`，絕不寫死 60 FPS |
| **處理程序網路** | ETW 核心網路事件 → 使用者模式依實體網卡總速比例歸因 | 實體網卡無流量時歸零以防幽靈流量；自動排除 `Wintun` / `WireGuard` / `Tailscale` 等虛擬通道網卡以防雙重疊加 |

> [!TIP]
> **Windows 官網直發版如何解鎖 Intel / AMD CPU 核心溫度？**
> Windows 系統出於核心安全隔離限制，一般使用者模式處理程序無法直接讀取 Intel MSR 或 AMD Ryzen SMN 暫存器，且絕大多數桌上型/筆電主機板不會透過免驅動 ACPI 熱區暴露 CPU 核心溫度。
> 若您使用 **官網直發版（安裝版 / 免安裝版）** 並在狀態元件選單中看到 `溫度 (°C) (需安裝 PawnIO 驅動)`：
> 1. 直接點擊選單下方的 **「安裝 PawnIO 驅動...」** 或造訪 [pawnio.eu](https://pawnio.eu/) 安裝開源且經微軟簽章的官方受限核心驅動程式；
> 2. 安裝完成後重新啟動 DeskVitals（若提示 `需管理員權限`，請以系統管理員身分執行 DeskVitals），程式將自動載入內建的官方簽章 LGPL-2.1 位元組碼模組（`pawnio/IntelMSR.bin` 或 `pawnio/AMDFamily17.bin`）並解鎖真實 CPU 核心溫度。

---

## 2. 遠端 SSH 資料來源（`linux.ssh` / `macos.ssh`）

在系統匣選單 **資料來源 -> 新增 -> Linux (SSH) / macOS (SSH)** 中可建立任意多個遠端主機監控來源。用戶端透過**內建處理程序內 `libssh2`** 建立單一持久化加密串流管線進行擷取，零外部 `ssh.exe` 子處理程序，大幅降低交握開銷、記憶體佔用與遠端 CPU 負擔。

### 設定欄位說明

開啟資料來源的設定檔（`datasets/linux_ssh_<id>.json` 或 `datasets/macos_ssh_<id>.json`）後可編輯如下欄位：

```json
{
  "$schema": "file:///.../schemas/zh-TW/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000
}
```

- **`Host`**：目標 IP、網域名稱，或本機 `~/.ssh/config` 中定義好的 Host 別名（使用別名時 `Username` 與 `KeyPath` 可留空，由用戶端自動解析）。
- **`Port`**：SSH 連接埠，預設 `22`。
- **`Username`**：SSH 登入使用者名稱，預設 `root`。
- **`KeyPath`**：私鑰路徑，留空時自動嘗試 `~/.ssh/` 預設私鑰或本機 `ssh-agent`。
- **`IntervalMs`**：遠端取樣週期，支援 `1000`（1 秒）、`2000`（2 秒）、`5000`（5 秒）、`10000`（10 秒）。

> [!NOTE]
> 為確保背景無彈窗靜默連線，SSH 傳輸僅支援 **SSH 公鑰免密碼登入** 或透過本機 `ssh-agent` 託管金鑰，不支援互動式密碼輸入。請事先將本機公鑰寫入目標主機的 `~/.ssh/authorized_keys`。

### 按需指令裁剪與斷線退避

- 若目前僅有「狀態元件」繫結該 SSH 資料來源且僅開啟 CPU/RAM，則遠端擷取指令碼本次不會執行 `ss` 等處理程序流量探測，僅讀取必要檔案（如 `/proc/stat`、`/proc/meminfo`）。
- 若沒有任何可見元件訂閱該 SSH 資料來源，宿主會自動中斷持久 SSH 工作階段並在系統匣選單顯示「休眠 · 未繫結」。
- 遠端主機離線時自動採用指數退避重連（最長 60 秒間隔），避免無意義連線風暴。

---

## 3. 常見狀態提示排查

| 狀態文字 | 含義與處理方式 |
| :--- | :--- |
| **未設定主機** | 新增來源尚未填寫 `Host` 欄位；點擊「設定」填寫後存檔並「重新整理」 |
| **驗證失敗** | 公鑰未授權、私鑰設有密碼未載入至 `ssh-agent` 或未設定免密碼登入 |
| **金鑰驗證失敗** | 目標伺服器重裝或 IP 變動導致 `known_hosts` 指紋衝突，需清除對應主機紀錄 |
| **連線逾時 / 拒絕連線** | 檢查伺服器防火牆、SSH 連接埠及本機到目標的網路連通性 |
| **擷取異常** | 遠端缺少標準 `/proc` 或精簡 BusyBox 工具輸出格式差異，可在 **設定 -> 日誌** 檢視當日 `app-YYYY-MM-DD.log` 詳情 |
