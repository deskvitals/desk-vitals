# Quick Start

## System Requirements

- **Windows**: Windows 10 (version 1703 or later, x64) or Windows 11 (x64). Compiled with an SSE2 baseline so it also runs on older CPUs without AVX instructions as well as NAS / Docker virtualized environments.
- **macOS**: macOS 13 Ventura or later (native Apple Silicon + Intel Universal binary).
- **Remote SSH Monitoring**: Uses a built-in in-process **`libssh2`** encrypted transport — **no system `ssh.exe` or external child processes required**. Automatically reads `~/.ssh/config` (in non-sandboxed environments) or the configured private key file and `ssh-agent`.
- **Game FPS Monitoring (Windows, Optional)**: Prioritizes in-process lightweight **ETW (DXGI / D3D / Vulkan)** capture and automatically falls back to NVIDIA FrameView SDK if installed. Activated on demand only when a game is in the foreground and `FPS` subscription is enabled, adding zero process or memory overhead during everyday work.
- **Windows CPU Core Temperature (Optional)**: Uses driverless native Windows ACPI thermal zones by default across all distribution channels. If your motherboard does not expose ACPI thermal zones, direct-channel users can install the Microsoft-signed [PawnIO](https://pawnio.eu/) driver to unlock accurate Intel / AMD CPU core temperatures (see [Dataset Management](./datasets.md)).

## First Launch & Tray Menu

After launching `DeskVitals.exe` (`DeskVitals.app` on macOS), no cluttered main window pops up. The app lives quietly in the system tray / menu bar and loads enabled desktop widgets.

Right-click the tray icon to access three menu sections from top to bottom:

1. **Widget Groups (By Plugin Type)**
   - Lists available widget types directly at the top level (such as **Status**, **Traffic**, **Disk**, **Table**, **Booster**, and **Clock**).
   - Inside each multi-instance submenu you can manage existing instances, toggle visibility, bind datasets, or click **New** to create another instance.
   - **Double-clicking the tray icon** (Windows) restores visibility for all loaded widgets at once.
2. **Dataset Management (Datasets)**
   - Shows live status indicators for local and remote Linux / macOS SSH datasets (green dot = connected and actively collecting for subscribers, grey dot = idle/offline, no dot = `Host` not configured yet).
   - Allows opening JSON configs, switching polling intervals, manually refreshing, or adding **New -> Linux (SSH) / macOS (SSH)** datasets.
3. **Global Settings (Settings / Exit)**
   - **Auto-start**: Launches automatically at user sign-in (writes to Registry / LaunchAgent on direct builds; uses native MSIX `StartupTask` on Microsoft Store builds).
   - **Restart**: Smoothly restarts the host and all loaded plugins.
   - **Language**: Switches UI language across the host and all plugins, as well as the JSON Schema language, in real time.
   - **Units**: Switches global speed/traffic formatting (Compact / Standard / Bits speed).
   - **Logs**: Opens the log directory to inspect daily rotating logs (`app-YYYY-MM-DD.log`, automatically retaining the last 30 days).

## Common Interactions

- **Drag to Move**: When **Click-Through** is off, hold the left mouse button on any blank area or body of a widget to drag it anywhere on your desktop (including screen edges or above the taskbar).
- **Full-Screen Avoidance & Game FPS Overlay**: When a widget is in the **Topmost** layer (`Layer = 0`) and a non-game full-screen app (such as full-screen video or a presentation) runs on the same monitor, it silently hides out of the way. When a **full-screen game** is in the foreground, topmost widgets stay visible so you can view live FPS and hardware overlays.
- **Config & One-Click Screenshot Export**: Every widget's context menu includes a **More** submenu with **Config** (opens the instance's JSON file directly) and **Export -> Export as PNG / Copy to Clipboard** (WYSIWYG transparent card and desktop background compositing), plus **Refresh** at the bottom to hot-reload config edits.
