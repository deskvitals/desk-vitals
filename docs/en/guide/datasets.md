# Dataset Management

DeskVitals decouples **data collection** from **widget rendering**. Regardless of how many widgets observe your local machine or the same remote server, the host maintains a single shared collector channel and polls only the union of `MetricField` flags subscribed by visible widgets.

---

## 1. Local Dataset (`windows_local_1` / `macos_local_1`)

Automatically created on first launch (`datasets/windows_local_1.json` on Windows, `datasets/macos_local_1.json` on macOS):

- **Supported Metrics**: CPU (load/clock/temperature/power), RAM, disk capacity, disk read/write throughput (`DiskIo`), network speeds & cumulative traffic (`Net`), per-process network usage (`ProcessNet`), per-process disk I/O (`ProcessDisk`), GPU (load/temperature/clock/power/VRAM), and full-screen game FPS.
- **Polling Intervals**: `0.5s` (`500ms`), `1s` (`1000ms`), `2s` (`2000ms`).
- **Zero-Overhead Idle**: When all widgets bound to the local dataset are hidden or unbound, background collection threads automatically suspend and release heavy driver modules along with cold memory pages.

### Windows Local Hardware Telemetry Strategy

To balance **minimal resident memory, high accuracy, and app store compliance**, every Windows local collector uses a "strategy chain + strict on-demand loading" design, logging the active driver DLL and any fallback reason in the daily log:

| Sensor Category | Collection Strategy & Fallback Chain | Notes |
| :--- | :--- | :--- |
| **CPU Power** | Native Windows EMI (`GUID_DEVICE_ENERGY_METER` RAPL) | Zero `pdh.dll` / `wbemprox.dll` residency; reads hardware energy counters directly |
| **CPU Temperature** | **Direct Builds**: Optional [PawnIO](https://pawnio.eu/) driver (Intel MSR / AMD Zen SMN) → Native driverless ACPI thermal zone<br>**Store Builds (Microsoft Store / Steam)**: Native driverless ACPI thermal zone only | Bundles no `.sys` kernel drivers and never forces UAC prompts; Store builds strip all PawnIO code and bytecode at compile time. When no sensor is available on the motherboard, the menu item is automatically disabled with a clear reason — readings are never estimated or faked |
| **GPU Monitoring** | NVIDIA (lightweight `NvAPI` & `NVML` strictly mutually exclusive) → AMD (`ADL2`) → Intel / generic (`D3DKMT`) | On NVIDIA GPUs, only lightweight `nvapi64.dll` (~2.3 MB) is loaded by default. Only when the user explicitly enables GPU Power and NvAPI does not expose it is `nvapi64.dll` unloaded first before switching to `nvml.dll` — never dual-loaded |
| **Game FPS** | In-process lightweight ETW (DXGI / D3D / Vulkan) → NVIDIA FrameView SDK | Activated on demand only when a game is in the foreground and FPS is subscribed; displays `-` when no real frame rate is captured and never hardcodes 60 FPS |
| **Process Network** | ETW kernel network events → User-mode proportional attribution against physical NIC total speed | Zeroes out when physical NICs have no traffic to prevent ghost traffic; automatically excludes virtual tunnel adapters (`Wintun` / `WireGuard` / `Tailscale`) to prevent double counting |

> [!TIP]
> **How to unlock Intel / AMD CPU core temperatures on Windows Direct Builds?**
> Due to Windows kernel isolation restrictions, standard user-mode processes cannot directly read Intel MSR or AMD Ryzen SMN registers, and most desktop/laptop motherboards do not expose CPU core temperatures through driverless ACPI thermal zones.
> If you are using a **Direct Build (Installer / Portable)** and see `Temperature (°C) (PawnIO driver required)` in the Status widget menu:
> 1. Click **Install PawnIO Driver...** right below it or visit [pawnio.eu](https://pawnio.eu/) to install the open-source, Microsoft-signed restricted kernel driver.
> 2. Restart DeskVitals after installation (if `Admin privileges required` is shown, launch DeskVitals as Administrator). DeskVitals will automatically load its bundled, officially signed LGPL-2.1 bytecode modules (`pawnio/IntelMSR.bin` or `pawnio/AMDFamily17.bin`) and unlock accurate CPU core temperatures.

---

## 2. Remote SSH Datasets (`linux.ssh` / `macos.ssh`)

Create any number of remote host monitors via tray menu **Datasets -> New -> Linux (SSH) / macOS (SSH)**. The client establishes a single persistent encrypted streaming channel using **built-in in-process `libssh2`** with zero external `ssh.exe` child processes, dramatically reducing handshake overhead, memory usage, and remote CPU load.

### Configuration Fields

Open the dataset config (`datasets/linux_ssh_<id>.json` or `datasets/macos_ssh_<id>.json`) to edit:

```json
{
  "$schema": "file:///.../schemas/en-US/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000
}
```

- **`Host`**: Target IP address, domain name, or a `Host` alias defined in `~/.ssh/config` (when using an alias, `Username` and `KeyPath` may be left empty for automatic resolution).
- **`Port`**: SSH port, default `22`.
- **`Username`**: SSH login user, default `root`.
- **`KeyPath`**: Private key path; leave empty to automatically try default keys in `~/.ssh/` or local `ssh-agent`.
- **`IntervalMs`**: Remote sampling interval in milliseconds: `1000` (1s), `2000` (2s), `5000` (5s), or `10000` (10s).

> [!NOTE]
> To keep background connections silent without modal prompts, SSH transport only supports **passwordless SSH public-key authentication** or keys managed by local `ssh-agent`; interactive password prompts are not supported. Add your local public key to `~/.ssh/authorized_keys` on the target host beforehand.

### On-Demand Command Trimming & Reconnect Backoff

- If only a Status widget is bound to the SSH dataset and only displays CPU/RAM, the remote collector script skips process-traffic probes like `ss` and reads only essential files (`/proc/stat`, `/proc/meminfo`).
- When no visible widgets subscribe to an SSH dataset, the host automatically closes the persistent SSH session and displays "Idle · Unbound" in the tray menu.
- When a remote host goes offline, exponential backoff reconnection (up to 60-second intervals) prevents pointless connection storms.

---

## 3. Troubleshooting Status Labels

| Status Label | Meaning & Resolution |
| :--- | :--- |
| **Host Not Configured** | `Host` field is empty on a newly created source; click **Config**, fill in `Host`, save, and click **Refresh** |
| **Auth Failed** | Public key not authorized, passphrase-protected key not loaded into `ssh-agent`, or passwordless login not configured |
| **Host Key Error** | Target server was reinstalled or changed IP, causing a `known_hosts` fingerprint conflict; clear the old host entry |
| **Timeout / Refused** | Check server firewall rules, SSH port, and network reachability from your machine to the target |
| **Collection Error** | Missing standard `/proc` endpoints or stripped BusyBox tool output differences; inspect today's `app-YYYY-MM-DD.log` via **Settings -> Logs** |
