# 資料來源管理

DeskMonitor 將 **資料擷取** 與 **元件繪製** 解耦。無論有多少個元件同時檢視本機或同一台遠端伺服器，宿主只會維護單一共享擷取通道，並僅輪詢可見元件所請求之 `MetricField` 旗標的聯集。

---

## 1. 本機資料來源（`windows_local_1`）

首次啟動時會自動建立（`datasets/windows_local_1.json`）：

- **支援指標**：CPU（負載/時脈/溫度/功耗）、RAM、磁碟容量、磁碟 I/O 吞吐量（`DiskIo`）、網路速率與總流量（`Net`）、處理程序級網路（`ProcessNet`）、處理程序級磁碟（`ProcessDisk`）、GPU（負載/溫度/時脈/功耗/VRAM）以及全螢幕遊戲 FPS。
- **取樣間隔**：`0.5s`（`500ms`）、`1s`（`1000ms`）、`2s`（`2000ms`）。
- **零開銷休眠**：當繫結至此來源的所有元件都隱藏或取消繫結時，背景擷取執行緒會自動暫停。

---

## 2. Linux SSH 資料來源（`linux.ssh`）

從系統匣選單 **資料來源 -> 新增 -> Linux (SSH)** 可建立多組遠端 Linux 監控來源。每個資料來源皆維持單一持久性 SSH 串流管線，將交握開銷與遠端 CPU 佔用率降至趨近於零。

### 設定欄位說明

開啟資料來源設定檔（`datasets/linux_ssh_<id>.json`）進行編輯：

```json
{
  "$schema": "file:///.../schemas/zh-TW/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000,
  "Enabled": true
}
```

- **`Host`**：IP 位址、主機名稱，或 `~/.ssh/config` 中定義的別名（使用別名時，`Username` 與 `KeyPath` 可留空）。
- **`Port`**：SSH 連接埠，預設為 `22`。
- **`Username`**：登入使用者名稱，預設為 `root`。
- **`KeyPath`**：私鑰路徑；留空則使用 `~/.ssh/` 預設金鑰或 `ssh-agent`。
- **`IntervalMs`**：取樣間隔（毫秒）：`1000`（1 秒）、`2000`（2 秒）、`5000`（5 秒）或 `10000`（10 秒）。
- **`Enabled`**：啟用/停用開關（也可直接在系統匣資料來源子選單切換）。

> [!NOTE]
> 為避免背景運作時出現互動式密碼提示，SSH 傳輸強制啟用 `BatchMode=yes`。請預先設定 **SSH 金鑰驗證** 或 `ssh-agent`，並接受主機金鑰指紋（`StrictHostKeyChecking=accept-new`）。

### 按需指令裁剪與休眠

- 若繫結至 SSH 資料來源的元件僅顯示 CPU/RAM，遠端指令碼會跳過 `ss` 或 `/proc/[pid]/io` 掃描等較重指令，僅讀取輕量 procfs 檔案（`/proc/stat`、`/proc/meminfo`）。
- 當沒有任何可見元件訂閱該 SSH 資料來源時，宿主會終止其 SSH 處理程序，並在系統匣選單標示為休眠。

---

## 3. 狀態標籤疑難排解

| 狀態標籤 | 含義與解決方式 |
| :--- | :--- |
| **已停用** | 資料來源的 `Enabled` 設為 `false`；請從系統匣子選單重新啟用 |
| **未設定主機** | 新增來源的 `Host` 欄位為空；點擊 **設定**，填入 `Host` 後存檔，再點擊 **重新整理** |
| **驗證失敗** | 金鑰被拒、檔案權限問題或僅支援密碼登入（`BatchMode` 會拒絕密碼提示） |
| **主機金鑰錯誤** | 伺服器重裝或 IP 變更導致 `known_hosts` 不符；請清除舊紀錄 |
| **連線逾時 / 遭拒** | 檢查防火牆規則、SSH 連接埠以及本機到遠端的網路連通性 |
| **擷取異常** | 缺少 `/proc` 端點或精簡版 BusyBox `awk`/`ss` 格式差異；請透過 **設定 -> 日誌** 檢視 `app.log` |
