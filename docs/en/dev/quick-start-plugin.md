# Plugin Quick Start

Clone [desk-vitals](https://github.com/deskvitals/desk-vitals) (or download the standalone `WidgetSdk` archive from Releases) to get a ready-to-use C++20 plugin development kit **with zero internal host or runtime source code required**:

```text
desk-vitals/
├── include/          # Public C++20 headers (BaseWidget / Primitives / UI / Datasets / Common)
├── lib/WidgetSdk.lib # MSVC x64 Release import library (links at runtime to host WidgetSdk.dll)
├── cmake/WidgetPlugin.cmake
├── examples/         # Open-source widget plugin examples (MinimalWidget)
└── widgets/          # Community-contributed widget plugins
```

---

## 1. Prepare Plugin Files

Use `examples/MinimalWidget/` as a starter template:

### `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.20)
project(MinimalWidgetPlugin LANGUAGES CXX)

# Point to cmake/ at the root of desk-vitals (or pass -DWIDGET_SDK_DIR=...)
list(APPEND CMAKE_MODULE_PATH "<path-to-desk-vitals>/cmake")
include(WidgetPlugin)

widget_add_plugin(MinimalWidget MinimalWidgetPlugin
    SOURCES MinimalWidget.cpp
)
```

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` automatically configures:
- C++20 (`cxx_std_20`), UTF-8 (`/utf-8`), and `/MD` dynamic CRT matching the host;
- Linking against `WidgetSdk.lib`, `user32`, `gdi32`, and `gdiplus`;
- Outputting to `widgets/<WIDGET_ID>/` with automatic deployment of `widget.json`, `config.json`, `new-instance.json`, `lang/`, and `schemas/`.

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

        const float scale = (GetScale() < 0.5f) ? 1.0f : GetScale();
        Gdiplus::Graphics& gM = m_canvas.GetMeasureGraphics();
        const float uiScale = scale * Monitor::RenderHelper::GetDpiScale(gM);

        const Gdiplus::Font* font = Monitor::RenderHelper::GetCachedFont(
            L"Segoe UI", 9.0f * scale, Gdiplus::FontStyleBold);

        wchar_t text[48]{};
        if (!snap.hasData) {
            swprintf_s(text, L"CPU -- | RAM --");
        } else {
            swprintf_s(text, L"CPU %.0f%% | RAM %.0f%%", snap.cpuPercent, snap.ramPercent);
        }

        Gdiplus::StringFormat sfMeasure(Gdiplus::StringFormat::GenericTypographic());
        sfMeasure.SetFormatFlags(Gdiplus::StringFormatFlagsMeasureTrailingSpaces | Gdiplus::StringFormatFlagsNoWrap);
        Gdiplus::RectF boundActual, boundStable;
        gM.MeasureString(text, -1, font, Gdiplus::PointF(0, 0), &sfMeasure, &boundActual);
        gM.MeasureString(L"CPU 99% | RAM 99%", -1, font, Gdiplus::PointF(0, 0), &sfMeasure, &boundStable);

        const float padX = 12.0f * uiScale;
        const float padY = 8.0f * uiScale;
        const float contentW = (std::max)(boundActual.Width, boundStable.Width);
        const float contentH = (std::max)(boundActual.Height, font->GetHeight(&gM));
        const int w = static_cast<int>(std::ceil(contentW + padX * 2.0f));
        const int h = static_cast<int>(std::ceil(contentH + padY * 2.0f));

        int renderW = 0, renderH = 0;
        Gdiplus::Graphics* g = BeginLayeredFrame(w, h, renderW, renderH);
        if (!g) return;

        DrawWidgetBackground(
            *g, Gdiplus::Rect(0, 0, renderW - 1, renderH - 1),
            static_cast<int>(std::lround(7.0f * uiScale)),
            Gdiplus::Color(255, 22, 26, 36),
            Gdiplus::Color(255, 12, 16, 24),
            Gdiplus::Color(220, 48, 60, 84));

        Gdiplus::SolidBrush brush(Gdiplus::Color(240, 245, 255));
        Gdiplus::StringFormat sfCenter(Gdiplus::StringFormat::GenericTypographic());
        sfCenter.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
        sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        g->DrawString(
            text, -1, font,
            Gdiplus::RectF(0.0f, 0.0f, static_cast<float>(renderW), static_cast<float>(renderH)),
            &sfCenter, &brush);

        CommitLayeredFrame();
    }

protected:
    InitialRect GetInitialRect(int screenW, int screenH) const override {
        return InitialRect{ (std::max)(24, screenW - 220), (std::max)(24, screenH - 120), 176, 36 };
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

1. **Build Release x64 DLL** (matching the host `DeskVitals.exe` / `WidgetSdk.dll` ABI):
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **Deploy**: Copy the generated `build/Release/widgets/Minimal/` (or `Clock/`) folder into the `widgets/` directory next to `DeskVitals.exe` and restart the app.
3. **Localization (`lang/*.json`)**: The host automatically prefixes plugin translations with the `"id"` defined in `widget.json`, so keep keys flat inside your plugin language files (e.g., `{ "Menu": "Clock", "Style": "Style" }`) without an outer `"WidgetId"` wrapper.
4. **Localized Config IntelliSense (`schemas/*.schema.json`)**: Add `schemas/<lang>.schema.json` under your plugin folder referencing `../../../schemas/<lang>/widget-base.schema.json` inside `allOf` so users automatically get localized `$schema` autocomplete and descriptions when editing configs.
