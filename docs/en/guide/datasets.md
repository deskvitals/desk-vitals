# Dataset Management

DeskMonitor decouples **data collection** from **widget rendering**. Regardless of how many widgets observe your local machine or a remote server, the host maintains a single shared collector channel and polls only the union of `MetricField` flags requested by visible widgets.

---

## 1. Local Dataset (`windows_local_1`)

Created automatically on first launch (`datasets/windows_local_1.json`):

- **Supported Metrics**: CPU (load/clock/temp/power), RAM, disk usage, disk I/O throughput (`DiskIo`), network speeds & totals (`Net`), per-process network (`ProcessNet`), per-process disk (`ProcessDisk`), GPU (load/temp/clock/power/VRAM), and full-screen game FPS.
- **Polling Intervals**: `0.5s` (`500ms`), `1s` (`1000ms`), `2s` (`2000ms`).
- **Zero-Overhead Idle**: When all widgets bound to it are hidden or unbound, background collection threads suspend automatically.

---

## 2. Linux SSH Datasets (`linux.ssh`)

Create multiple remote Linux monitors from tray menu **Datasets -> New -> Linux (SSH)**. Each dataset maintains a single persistent SSH streaming pipeline to keep handshake overhead and remote CPU usage near zero.

### Configuration Fields

Open a dataset config (`datasets/linux_ssh_<id>.json`) to edit:

```json
{
  "$schema": "file:///.../schemas/en-US/linux-ssh.schema.json",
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

- **`Host`**: IP address, hostname, or an alias from `~/.ssh/config` (when using an alias, `Username` and `KeyPath` may be left empty).
- **`Port`**: SSH port, default `22`.
- **`Username`**: Login user, default `root`.
- **`KeyPath`**: Private key path; leave empty to use `~/.ssh/` defaults or `ssh-agent`.
- **`IntervalMs`**: Sampling interval in milliseconds: `1000` (1s), `2000` (2s), `5000` (5s), or `10000` (10s).
- **`Enabled`**: Enable/disable toggle (can also be switched directly in the tray dataset submenu).

> [!NOTE]
> To avoid interactive password prompts in background operation, SSH transport enforces `BatchMode=yes`. Configure **SSH key-based authentication** or `ssh-agent` beforehand and accept the host key (`StrictHostKeyChecking=accept-new`).

### On-Demand Command Trimming & Sleep

- If widgets bound to an SSH dataset only display CPU/RAM, the remote script skips heavier commands such as `ss` or `/proc/[pid]/io` scanning and reads only lightweight procfs files (`/proc/stat`, `/proc/meminfo`).
- When zero visible widgets subscribe to an SSH dataset, the host terminates its SSH process and marks it idle in the tray menu.

---

## 3. Troubleshooting Status Labels

| Status Label | Meaning & Resolution |
| :--- | :--- |
| **Disabled** | Dataset `Enabled` is set to `false`; re-enable it from its tray submenu |
| **Host Not Configured** | `Host` field is empty on a newly added source; click **Config**, fill in `Host`, save, and click **Refresh** |
| **Auth Failed** | Key rejected, file permissions issue, or password-only login (`BatchMode` rejects password prompts) |
| **Host Key Error** | Server reinstalled or IP changed, causing a `known_hosts` mismatch; clear the old entry |
| **Timeout / Refused** | Check firewall rules, SSH port, and local-to-remote network reachability |
| **Collection Error** | Missing `/proc` endpoints or stripped BusyBox `awk`/`ss` differences; inspect `app.log` via **Settings -> Logs** |
