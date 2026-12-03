# Quick Start

## System Requirements

- **OS**: Windows 10 (version 1703 or later, x64) or Windows 11 (x64).
- **Remote SSH Dependency**: Built-in Windows 10 1809+ OpenSSH client (`C:\Windows\System32\OpenSSH\ssh.exe`) or any `ssh.exe` available on `PATH`.
- **Game FPS Monitoring (Optional)**: Dynamically loads NVIDIA FrameView SDK (`FvSDK_x64.dll`) on demand only when a full-screen game is detected and FPS display is enabled.

## First Launch & Tray Menu

After launching `DeskMonitor.exe`, no cluttered main window pops up. The app lives quietly in the system tray and loads enabled desktop widgets.

Right-click the tray icon to access three menu sections from top to bottom:

1. **Widget Groups (By Plugin Type)**
   - Lists available widget types directly at the top level (such as **Status**, **Traffic**, **Disk**, **Table**, **Booster**).
   - Visible widget instances show a green status dot on the left; inside each multi-instance submenu you can manage instances, toggle visibility, bind datasets, or click **New** to create another instance.
   - **Double-clicking the tray icon** restores visibility for all loaded widgets at once.
2. **Dataset Management (Datasets)**
   - Shows live status indicators for local and remote Linux SSH datasets (green dot = active and connected, grey dot = idle/offline, hollow disabled icon = disabled, no dot = host not configured yet).
   - Allows toggling **Enable**, opening JSON configs, switching polling intervals, manually refreshing, or adding **New -> Linux (SSH)**.
3. **Global Settings (Settings / Licensing / Exit)**
   - **Auto-start**: Launches automatically at Windows sign-in via `HKCU\...\Run`.
   - **Restart**: Cleanly restarts the host and all loaded plugins.
   - **Language**: Switches UI and generated config `$schema` language across 9 locales in real time.
   - **Units**: Switches global speed/traffic formatting (Compact / Standard / Bits speed).
   - **Logs**: Opens the log directory (`app.log` / `crash.log`).

## Common Interactions

- **Drag to Move**: When **Click-Through** is off, drag any widget body to place it anywhere on your desktop, screen edges, or taskbar (when set to **Topmost**).
- **Full-Screen Auto-Avoidance**: When a widget is in the **Topmost** layer (`Layer = 0`) and a full-screen app or game runs on the same monitor, it automatically hides and pauses rendering, then restores once you exit full-screen.
- **Per-Widget Refresh**: Every widget context menu includes **Refresh** right above **More** so external JSON config edits take effect immediately.
