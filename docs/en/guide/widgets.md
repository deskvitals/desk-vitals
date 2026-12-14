# Built-in Widgets

DeskVitals ships with six native built-in widgets, each supporting multi-instance creation so you can place multiple widgets simultaneously and bind them to your local machine or different remote servers. By default, the tray menu and widget title display the instance filename (such as `Status_1`, `Traffic_1`, `Disk_1`, `Table_1`), or your custom `"Name"` if set via right-click **Rename** or the config file.

---

## 1. Status Widget (`Status`)

Ideal as a compact status bar along the desktop edge or taskbar, bound to a **single dataset**.

### Three Visual Styles

Switch styles anytime via context menu **Style**:

- **Default (HUD Bar)**: Adaptive horizontal pill using `[Label] + [Value] + [Subscript Unit]` triplets. Displays `GPU / FPS / CPU / RAM / Disk I/O / Net` when discrete GPU hardware metrics are supported, or `Name | CPU % | RAM Used/Total | Disk Used/Total | Disk I/O | Net` on Linux SSH or GPU-less sources.
- **Tech**: Minimal single-line compact pill designed for screen edges or taskbar placement.
- **Card**: Multi-row panel with horizontal progress bars for keeping an eye on system load trends along the side of your desktop.

### On-Demand Metric & Sub-Dimension Filtering

In the **Display** submenu, hardware categories expand for independent configuration (**Default, Tech, and Card share the exact same configurable options and preserve your checked selections when switching styles**; hiding an entire group or unchecking all of its sub-dimensions automatically stops background collection for that category):

- **Title / Labels**: Independently toggle the widget title badge and metric prefix labels (`GPU`/`CPU`/`RAM`/`DISK`, bold by default). The title remains visible when unbound or reporting an error for easy identification.
- **FPS**: Supported across Default, Tech, and Card styles. Woken on demand only when a game is in the foreground and FPS is enabled; displays `-` when no real frame rate has been captured (never fakes 60 FPS).
- **GPU** (discrete / GPU-capable local sources): Independently toggle **Load (%)**, **Clock (MHz)**, **Temperature (°C)**, and **Power (W)**. On NVIDIA GPUs, **Power** is unchecked by default to stay on the ultra-lightweight `NvAPI` path; checking it explicitly triggers the mutually exclusive switch to `NVML`.
- **CPU**: Local hardware sources expand to **Load (%)**, **Clock (MHz)**, **Temperature (°C)**, and **Power (W)**; sensorless remote sources simplify to a single toggle.
  - **Auto-Disabled Unavailable Sensors with Reason Hints**: When local CPU temperature or power sensors cannot be read, the widget automatically hides the empty slot (avoiding an unsightly `-°C`), while the corresponding context menu item is greyed out with a clear reason (direct builds without PawnIO display `Temperature (°C) (PawnIO driver required)` accompanied by a one-click `Install PawnIO Driver...` link; installed without elevation displays `Admin privileges required`; Store builds or sensorless platforms display `No sensor available`). Once the sensor becomes available later, the option automatically restores its checked state.
- **RAM / Disk** (Single-format mutual exclusion): Toggle visibility and choose between **Percentage** or **Used / Total** formatting. The Disk submenu also combines independent **Capacity** and **Read / Write** toggles.
- **Network**: Independently toggle **Upload** / **Download** speeds. When only one direction is enabled, the Default style automatically switches to the standard triplet layout aligned with other metrics.

---

## 2. Traffic Widget (`Traffic`)

Focuses on session cumulative network traffic and live per-process speed distribution, bound to a **single dataset**. Session start timestamps and reset actions are completely isolated per instance even when bound to the same dataset.

### Section Filtering & Mode Switching

- **Display** submenu toggles two sections independently:
  - **Summary**: Shows session duration, total volume, cumulative upload/download, live speeds, and up/down ratio bar. Clicking the top-right refresh button resets only this instance's session baseline without affecting other instances on the same dataset.
  - **Processes**: Shows the Top 5 bandwidth-consuming processes. Unchecking **Processes** automatically stops background `ProcessNet` traffic/port tracking.
- Click the process table header to toggle between **Process (Live Speed)** and **Total (Session Volume)** views, and click **Down / Up** headers to sort.

---

## 3. Disk Widget (`Disk`)

Focuses on real-time physical disk read/write throughput, session cumulative I/O, and **Top 5 processes by disk read/write rate or session total**, bound to a **single dataset** and completely isolated from `Traffic` in samplers, session stats, and reset commands.

### Section Filtering & Interactive Modes

- **Display** submenu toggles two sections independently:
  - **Summary**: Shows session duration, live read/write throughput, session cumulative read/write totals, dual-color ratio bar, and total bytes. Clicking the top-right refresh button resets only this disk session's totals and process baseline without affecting network traffic stats.
  - **Processes**: Lists the Top 5 most disk-active processes (locally uses non-intrusive `GetProcessIoCounters` kernel I/O counters aligned with physical disk throughput; on Linux / NAS performs a single SSH scan of `/proc/[pid]/io` — non-root NAS accounts need passwordless `sudo` or `root` key login to inspect system service I/O). Unchecking **Processes** automatically stops `ProcessDisk` polling.
- Click the left header ("Process / Total") to switch between **Live Read/Write Speed** and **Session Cumulative I/O** views, and click **Read / Write** headers to sort ascending or descending.

---

## 4. Overview Table (`Table`)

Side-by-side multi-host dashboard that can simultaneously bind **any number of local and Linux SSH datasets**.

- Multi-select datasets to compare inside context menu **Datasets**.
- Show/hide metric columns in **Display**: `CPU`, `RAM`, `Down`, `Up`, `Disk`, `Read`, `Write` (the host name column is always kept).
- Click any metric column header to sort ascending or descending. When only a single instance exists, the default title is the localized "Overview"; when multiple instances share the same name, they are automatically disambiguated with instance tags or dataset hints.

---

## 5. Memory Booster (`Booster`)

Lightweight interactive orb built on `BaseWidget` tap/drag differentiation (`SupportsInteractiveClick`) and a 60fps animation hook (`OnAnimationFrame`).

- Subscribes solely to local `MetricField::Ram`, updating its outer progress arc color dynamically with memory pressure.
- Hold anywhere on the orb to drag it freely; tap in place or click **Boost Now** in the context menu to launch the rocket animation and trim idle working sets across accessible user-session processes, displaying the freed memory upon completion.
- **Auto-Dock Edge Pill & Long-Press Charge**: Drag near the left, right, or top screen edge and release to snap automatically; when idle, it collapses into a compact mini pill showing live RAM `%` and a load-colored bar. Hover to slide out the full orb, or long-press to charge up and trigger a dual-ring shockwave effect.

---

## 6. Clock Widget (`Clock`)

Lightweight desktop clock and multi-timezone dashboard widget supporting multiple independent instances (ideal for comparing multiple countries/cities side by side).

- **Style Switch**: Toggle between **Digital** display and **Analog Dial** styles.
- **Global Time Zones**: The **Time Zone** submenu provides **Follow System** plus 15 popular global cities/regions (using Windows dynamic time zone APIs for automatic DST handling), and also supports custom `"UTC±H(:MM)"` fixed offsets in JSON config.
- **Display Controls**: The **Display** submenu independently toggles **Seconds**, **Weekday** (centered in the lower half of the analog dial, or appended to the secondary line in digital mode), **Title**, **24-Hour Format**, and **Date**.

---

## 7. Common Appearance & Window Layers

All widgets inherit a unified set of appearance and window-layer controls:

| Menu Item | Description |
| :--- | :--- |
| **Enable** | Toggles visibility of this widget instance (hiding releases render buffers and unsubscribes fields exclusive to this instance) |
| **Rename** | Opens a lightweight inline input popup to set a custom display name (`Enter` confirms, `Esc` cancels, leaving empty restores the config filename such as `Disk_1`) |
| **Click-Through** | Passes mouse clicks straight through the widget to windows beneath; disable via the system tray menu when you need to interact with it again |
| **Position (Layer)** | **Topmost (`0`)**: Stays above normal windows and the taskbar (auto-hides on non-game full-screen apps, stays visible over full-screen games for FPS overlays)<br>**Desktop (`1`)**: Attached to the desktop layer (above desktop icons, below normal app windows)<br>**Wallpaper (`2`)**: Embedded into the wallpaper layer (below desktop icons; composited via DirectComposition on Windows and `kCGDesktopWindowLevel` on macOS) |
| **Opacity** | `0% ~ 100%` ten-level background opacity adjustment |
| **More -> Config** | Opens this instance's JSON config file directly; click **Refresh** after editing and saving to hot-reload immediately |
| **More -> Export** | Supports **Export as PNG** (high-DPI transparent rounded card) and **Copy to Clipboard** (WYSIWYG compositing over desktop background — pastes cleanly into chats or documents without greying or black edges) |
