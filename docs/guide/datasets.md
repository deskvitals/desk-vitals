# 数据源管理

DeskVitals 将「数据采集」与「组件渲染」解耦。无论有多少个组件同时查看本机状态或同一台远程服务器，宿主只会维护一份共享采集通道，并按所有可见组件的订阅字段并集进行采样。

---

## 1. 本机数据源（`windows_local_1` / `macos_local_1`）

程序首次启动时内置本机数据源（Windows 为 `datasets/windows_local_1.json`，macOS 为 `datasets/macos_local_1.json`）：

- **支持指标**：CPU（占用率/主频/温度/功耗）、RAM、磁盘容量、磁盘读写速率（DiskIo）、网卡上下行与累计流量（Net）、进程级网络占用（ProcessNet）、进程级磁盘 I/O（ProcessDisk）、GPU（占用/温度/主频/功耗/显存）与全屏游戏 FPS。
- **采样频率**：支持 `0.5 秒`（`500ms`）、`1 秒`（`1000ms`）、`2 秒`（`2000ms`）。
- **零开销休眠**：当所有组件都隐藏或取消绑定本机数据源时，后台采集线程自动进入挂起状态并释放重型驱动模块与冷内存页。

### Windows 本机硬件遥测策略

为兼顾**极低常驻内存、高准确性与商店合规性**，Windows 本机采集器全部采用「策略链 + 严格按需加载」机制，并在每日日志中明确记录实际激活的驱动 DLL 与降级原因：

| 传感器类别 | 采集策略与降级链 | 说明 |
| :--- | :--- | :--- |
| **CPU 功耗** | 原生 Windows EMI（`GUID_DEVICE_ENERGY_METER` RAPL） | 零 `pdh.dll` / `wbemprox.dll` 驻留，直接读取硬件能量计数器 |
| **CPU 温度** | **官网直发版**：可选 [PawnIO](https://pawnio.eu/) 驱动（Intel MSR / AMD Zen SMN）→ 原生免驱 ACPI 热区<br>**商店版（Microsoft Store / Steam）**：仅原生免驱 ACPI 热区 | 不捆绑任何 `.sys` 内核驱动、不强制弹窗 UAC；商店版编译期彻底剔除 PawnIO 代码与字节码。主板无可用传感器时菜单自动置灰并提示原因，绝不估算或伪造读数 |
| **GPU 监控** | NVIDIA（轻量 `NvAPI` 与 `NVML` 严格互斥）→ AMD（`ADL2`）→ Intel / 通用（`D3DKMT`） | NVIDIA 显卡默认仅加载轻量 `nvapi64.dll`（约 2.3 MB）；仅当用户显式勾选 GPU 功耗且 NvAPI 未提供功耗时，先卸载 `nvapi64.dll` 再互斥切入 `nvml.dll`，绝不双加载 |
| **游戏 FPS** | 进程内轻量 ETW（DXGI / D3D / Vulkan）→ NVIDIA FrameView SDK | 仅在检测到游戏前台且订阅 FPS 时按需启动；未采集到真实帧率时显示 `-`，绝不硬编码 60 FPS |
| **进程网络** | ETW 内核网络事件 → 用户态按物理网卡总速比例归因 | 物理网卡无流量时归零防幽灵流量；自动排除 `Wintun` / `WireGuard` / `Tailscale` 等虚拟隧道网卡防双重叠加 |

> [!TIP]
> **Windows 官网直发版如何解锁 Intel / AMD CPU 核心温度？**
> Windows 系统出于内核安全隔离限制，普通用户态进程无法直接读取 Intel MSR 或 AMD Ryzen SMN 寄存器，且绝大多数桌面/笔记本主板不会通过免驱 ACPI 热区暴露 CPU 核心温度。
> 如您使用 **官网直发版（安装版 / 绿色版）** 并看到状态组件菜单中显示 `温度 (°C) (需安装 PawnIO 驱动)`：
> 1. 直接点击菜单下方的 **「安装 PawnIO 驱动...」** 或访问 [pawnio.eu](https://pawnio.eu/) 安装开源且经过微软签名的官方受限内核驱动；
> 2. 安装完成后重启 DeskVitals（若提示 `需管理员权限`，请以管理员身份运行 DeskVitals），程序会自动加载内置的官方签名 LGPL-2.1 字节码模块（`pawnio/IntelMSR.bin` 或 `pawnio/AMDFamily17.bin`）并解锁真实 CPU 核心温度。

---

## 2. 远端 SSH 数据源（`linux.ssh` / `macos.ssh`）

在托盘菜单 **数据源 -> 新建 -> Linux (SSH) / macOS (SSH)** 中可创建任意多个远端主机监控源。客户端通过**内置进程内 `libssh2`** 建立单一持久化加密流管道进行采集，零外部 `ssh.exe` 子进程，大幅降低握手开销、内存占用与远程 CPU 负担。

### 配置字段说明

打开数据源的配置文件（`datasets/linux_ssh_<id>.json` 或 `datasets/macos_ssh_<id>.json`）后可编辑如下字段：

```json
{
  "$schema": "file:///.../schemas/zh-CN/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000
}
```

- **`Host`**：目标 IP、域名，或本机 `~/.ssh/config` 中定义好的 Host 别名（使用别名时 `Username` 与 `KeyPath` 可留空，由客户端自动解析）。
- **`Port`**：SSH 端口，默认 `22`。
- **`Username`**：SSH 登录用户名，默认 `root`。
- **`KeyPath`**：私钥路径，留空时自动尝试 `~/.ssh/` 默认私钥或本机 `ssh-agent`。
- **`IntervalMs`**：远端采样周期，支持 `1000`（1 秒）、`2000`（2 秒）、`5000`（5 秒）、`10000`（10 秒）。

> [!NOTE]
> 为保证后台无弹窗静默连接，SSH 传输仅支持 **SSH 公钥免密登录** 或通过本机 `ssh-agent` 托管密钥，不支持交互式密码输入。请提前将本机公钥写入目标主机的 `~/.ssh/authorized_keys`。

### 按需指令裁剪与断线退避

- 若当前仅有「状态组件」绑定该 SSH 数据源且仅开启 CPU/RAM，则远端采集脚本当次不会执行 `ss` 等进程流量探测，仅采集必要文件（如 `/proc/stat`、`/proc/meminfo`）。
- 若没有任何可见组件订阅该 SSH 数据源，宿主会自动断开持久 SSH 会话并在托盘菜单显示「休眠 · 未绑定」。
- 远端主机离线时自动采用指数退避重连（最长 60 秒间隔），避免无意义连接风暴。

---

## 3. 常见状态提示排查

| 状态文本 | 含义与处理方式 |
| :--- | :--- |
| **未配置主机** | 新建源尚未填写 `Host` 字段；点击「配置」填写后保存并「刷新」 |
| **认证失败** | 公钥未授权、私钥带密码未加载到 `ssh-agent` 或未配置免密登录 |
| **密钥校验失败** | 目标服务器重装或 IP 变动导致 `known_hosts` 指纹冲突，需清理对应主机记录 |
| **连接超时 / 拒绝连接** | 检查服务器防火墙、SSH 端口及本机到目标的网络连通性 |
| **采集异常** | 远端缺少标准 `/proc` 或精简 BusyBox 工具输出格式差异，可在 **设置 -> 日志** 查看当日 `app-YYYY-MM-DD.log` 详情 |
