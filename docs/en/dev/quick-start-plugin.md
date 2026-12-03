# Plugin Quick Start

Clone [desk-monitor](https://github.com/halo-apps/desk-monitor) (or download the standalone `WidgetSdk` archive from Releases) to get a ready-to-use C++20 plugin development kit **with zero internal host or runtime source code required**:

```text
desk-monitor/
├── include/          # Public C++20 headers (BaseWidget / Primitives / UI / Datasets / Common)
├── lib/WidgetSdk.lib # MSVC x64 Release import library (links at runtime to host WidgetSdk.dll)
├── cmake/WidgetPlugin.cmake
└── widgets/          # Open-source widget plugins (MinimalWidget / ClockWidget)
```

---

## 1. Prepare Plugin Files

Use `widgets/MinimalWidget/` (or the richer `widgets/ClockWidget/`) as a starter template:

### `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.20)
project(MinimalWidgetPlugin LANGUAGES CXX)

# Point to cmake/ at the root of desk-monitor (or pass -DWIDGET_SDK_DIR=...)
list(APPEND CMAKE_MODULE_PATH "<path-to-desk-monitor>/cmake")
include(WidgetPlugin)

widget_add_plugin(MinimalWidget MinimalWidgetPlugin
    SOURCES MinimalWidget.cpp
)
```

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` automatically configures:
- C++20 (`cxx_std_20`), UTF-8 (`/utf-8`), and `/MD` dynamic CRT matching the host;
- Linking against `WidgetSdk.lib`, `user32`, `gdi32`, and `gdiplus`;
- Outputting to `widgets/<WIDGET_ID>/` with automatic deployment of `widget.json`, `config.json`, `lang/`, and `schemas/`.

### `widget.json`

```json
{
  "id": "MinimalWidget",
  "name": "Minimal Widget",
  "version": "1.0.0",
  "author": "Your Name",
  "entry": "MinimalWidgetPlugin.dll",
  "enabled": true,
  "multiple": false,
  "description": "Minimal desktop widget plugin example"
}
```

---

## 2. Implement the Widget in C++

Inherit from `Monitor::BaseWidget` to automatically get dragging, Topmost/Desktop/Wallpaper layer switching, full-screen avoidance, opacity & DPI scaling, JSON persistence, and context menus:

```cpp
#include "Common/AppEnv.h"
#include "Datasets/IDatasetManager.h"
#include "Widgets/BaseWidget.h"

namespace {

class MyWidget : public Monitor::BaseWidget {
public:
    explicit MyWidget(Monitor::IWidgetHost* host)
        : BaseWidget(host) {
        m_layer = 1; // Attach to desktop layer by default
    }

    void OnDatasetUpdated(const std::string& datasetId) override {
        if (datasetId != Monitor::AppEnv::BuiltInLocalDatasetId() || ShouldSkipRender()) return;
        Redraw();
    }

    void Redraw() override {
        if (ShouldSkipRender()) return;
        if (HasCustomLayout() && RenderCustomLayout()) return;

        Monitor::DatasetSnapshot snap;
        if (m_host) {
            if (auto* dm = m_host->GetDatasetManager()) {
                if (auto ptr = dm->GetSnapshot(Monitor::AppEnv::BuiltInLocalDatasetId())) {
                    snap = *ptr;
                }
            }
        }

        const float scale = GetScale() < 0.5f ? 1.0f : GetScale();
        const int w = static_cast<int>(180.0f * scale);
        const int h = static_cast<int>(40.0f * scale);

        int renderW = 0, renderH = 0;
        Gdiplus::Graphics* g = BeginLayeredFrame(w, h, renderW, renderH);
        if (!g) return;

        DrawWidgetBackground(
            *g, Gdiplus::Rect(0, 0, renderW - 1, renderH - 1),
            static_cast<int>(6 * scale),
            Gdiplus::Color(255, 20, 24, 34),
            Gdiplus::Color(255, 12, 16, 24),
            Gdiplus::Color(220, 46, 58, 82));

        const Gdiplus::Font* font = Monitor::RenderHelper::GetCachedFont(
            L"Segoe UI", 9.0f * scale, Gdiplus::FontStyleBold);
        Gdiplus::SolidBrush brush(Gdiplus::Color(240, 245, 255));
        wchar_t text[48];
        if (!snap.hasData) {
            swprintf_s(text, L"CPU - | RAM -");
        } else {
            swprintf_s(text, L"CPU %.0f%% | RAM %.0f%%", snap.cpuPercent, snap.ramPercent);
        }
        g->DrawString(text, -1, font, Gdiplus::PointF(12.0f * scale, 10.0f * scale), &brush);

        CommitLayeredFrame();
    }

protected:
    InitialRect GetInitialRect(int screenW, int screenH) const override {
        return InitialRect{ screenW - 220, screenH - 120, 180, 40 };
    }

    void OnSyncDatasetSubscriptions(Monitor::IDatasetManager& dm, const std::string& subscriberKey) override {
        dm.UpdateSubscription(subscriberKey, Monitor::AppEnv::BuiltInLocalDatasetId(),
            Monitor::MetricField::Cpu | Monitor::MetricField::Ram);
    }
};

} // namespace

DECLARE_WIDGET_PLUGIN(MyWidget)
```

> [!IMPORTANT]
> **Do not hardcode platform-specific IDs like `"windows_local_1"` inside plugins** so your code remains portable across future platforms (Linux / macOS): always use `Monitor::AppEnv::BuiltInLocalDatasetId()`. If your plugin allows dataset selection, enumerate datasets via `dm.ListDatasets()` (`desc.builtIn == true` identifies the host's local built-in source) and persist the chosen ID in your widget config.

---

## 3. Build & Deploy

1. **Build Release x64 DLL** (matching the host `DeskMonitor.exe` / `WidgetSdk.dll` ABI):
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **Deploy**: Copy the generated `build/Release/widgets/Minimal/` (or `Clock/`) folder into the `widgets/` directory next to `DeskMonitor.exe` and restart the app.
