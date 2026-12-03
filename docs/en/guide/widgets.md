# Built-in Widgets

DeskMonitor ships with six built-in widgets, each supporting multi-instance creation so you can place multiple cards simultaneously and bind them to local or different remote servers. By default, widgets show their instance name (such as `Status_1`, `Traffic_1`, `Disk_1`, `Table_1`), or your custom `"Name"` if renamed.

---

## 1. Status Widget (`Status`)

Ideal as a compact status bar along the desktop edge or taskbar, bound to a **single dataset**.

### Three Visual Styles

Switch styles anytime via context menu **Style**:

- **Default (HUD Bar)**: Adaptive horizontal pill using `[Label] + [Value] + [Subscript Unit]` triplets. Displays `GPU / FPS / CPU / RAM / Disk I/O / Net` when discrete GPU hardware metrics are supported, or `Name | CPU % | RAM Used/Total | Disk Used/Total | Disk I/O | Net` on Linux SSH or GPU-less sources.
- **Tech**: Minimal single-line compact HUD designed for screen corners or taskbar placement.
- **Card**: Multi-row panel with horizontal progress bars for keeping an eye on system load trends.

### On-Demand Metric & Sub-Dimension Filtering

In the **Display** submenu, you can toggle categories independently (disabling a whole group or all sub-dimensions automatically stops its background collection):

- **Title / Labels**: Independently toggle the widget title badge and bold metric labels (`GPU`/`CPU`/`RAM`/`DISK`). Title remains visible when unbound or reporting an error.
- **GPU** (Default HUD + discrete GPU sources): Independently toggle **Load (%)**, **Clock (MHz)**, **Temperature (°C)**, and **Power (W)**.
- **FPS**: Collected on demand only when a full-screen/desktop game is in the foreground and FPS is enabled.
- **CPU**: Default HUD supports **Load (%)**, **Clock (MHz)**, **Temperature (°C)**, and **Power (W)**; Tech/Card and sensorless remote sources expose a single toggle.
- **RAM / Disk** (Mutual-exclusion format): Toggle visibility and choose between **Percentage** or **Used / Total** formatting.
- **Disk I/O** (Card style) & **Network** (independent **Upload** / **Download** checkboxes).

---

## 2. Traffic Widget (`Traffic`)

Focuses on session cumulative network traffic and live per-process bandwidth, bound to a **single dataset**. Multi-instance counters and session resets are completely isolated per instance.

### Section Filtering & View Switching

- **Display** submenu toggles two sections independently:
  - **Summary**: Shows session duration, total volume, cumulative upload/download, live speeds, and up/down ratio bar. Clicking the top-right refresh button resets only this instance's session baseline.
  - **Processes**: Shows Top 5 bandwidth-consuming processes. Disabling **Processes** automatically stops background `ProcessNet` tracking.
- Click the table header to toggle between **Process (Live Speed)** and **Total (Session Volume)** views, and click **Down / Up** headers to sort.

---

## 3. Disk Widget (`Disk`)

Focuses on physical disk read/write throughput, session cumulative I/O, and **Top 5 processes by disk read/write rate or session total**, bound to a **single dataset** and completely isolated from `Traffic`.

### Section Filtering & Interactive Modes

- **Display** submenu toggles two sections independently:
  - **Summary**: Shows session duration, live read/write throughput, cumulative read/write totals, dual ratio bar, and total bytes. Clicking top-right refresh resets only this disk card's session baseline.
  - **Processes**: Lists Top 5 disk-active processes (uses `GetProcessIoCounters` aligned with physical disk throughput on Windows; reads `/proc/[pid]/io` over SSH on Linux / NAS — non-root NAS accounts may need passwordless `sudo` or root key auth to inspect system daemon I/O). Disabling **Processes** automatically stops `ProcessDisk` polling.
- Click the left header to toggle **Process / Total** views, and click **Read / Write** headers to sort ascending or descending.

---

## 4. Overview Table (`Table`)

Side-by-side multi-host dashboard that can bind **any number of local and Linux SSH datasets** simultaneously.

- Multi-select datasets to monitor inside context menu **Datasets**.
- Show/hide columns in **Display**: `CPU`, `RAM`, `Down`, `Up`, `Disk`, `Read`, `Write` (host name column always stays visible).
- Click any metric column header to sort ascending or descending.

---

## 5. Memory Booster (`Booster`)

Interactive floating memory orb built with `BaseWidget` click/drag differentiation (`SupportsInteractiveClick`) and a 60fps animation hook (`OnAnimationFrame`).

- Subscribes solely to local `MetricField::Ram`, updating its outer progress arc color dynamically with memory pressure.
- Drag anywhere on the orb to move it; single-click or choose **Boost Now** to launch the rocket animation and trim idle working sets across accessible user-session processes.

- **Auto-Dock Edge Pill & Long-Press Charge**: Drag near the left, right, or top screen edge to snap automatically; when idle, it collapses into a compact edge pill showing live RAM `%` and a load-colored bar, slides out on hover, and supports long-press charging for a dual-ring shockwave launch.

---

## 6. Clock Widget (`Clock`)

Lightweight desktop clock and world-time widget with multi-instance support for comparing multiple cities side-by-side.

- **Style Switch**: Toggle between **Digital** display and **Analog Dial** styles.
- **Curated World Time Zones**: The **Time Zone** submenu offers **Follow System** plus 15 popular global cities with automatic Windows DST handling, or custom `"UTC±H(:MM)"` offsets in JSON config.
- **Display Controls**: Independently toggle **Seconds**, **Weekday** (centered in the lower half of the analog dial or appended in digital mode), **Title**, **24-Hour Format**, and **Date**.

---

## 7. Common Appearance & Window Layers

All widgets share a consistent set of appearance controls:

| Menu Item | Description |
| :--- | :--- |
| **Enable** | Shows or hides this widget instance (hiding releases render buffers and clears exclusive subscriptions) |
| **Rename** | Opens an inline rename popup (`Enter` confirms, `Esc` cancels, empty restores default instance name like `Disk_1`) |
| **Click-Through** | Passes mouse clicks straight through the widget to windows beneath; toggle off from the system tray menu |
| **Position (Layer)** | **Topmost (`0`)**: Above regular windows and taskbar (auto-hides on full-screen)<br>**Desktop (`1`)**: Attached to desktop layer (above icons, below regular windows)<br>**Wallpaper (`2`)**: Embedded below desktop icons via DirectComposition |
| **Opacity** | `0% ~ 100%` background opacity presets |
| **Scale** | `100%`, `125%`, `150%` UI scaling synchronized with monitor DPI |
| **Config / Refresh** | Opens this instance's JSON config file; click **Refresh** to reload changes immediately |
