# Plugin-Schnellstart

Klonen Sie [desk-monitor](https://github.com/halo-apps/desk-monitor) (oder laden Sie das eigenständige `WidgetSdk`-Archiv aus den Releases herunter), um ein sofort einsatzbereites C++20-Plugin-Entwicklerkit **ohne internen Host- oder Laufzeit-Quellcode** zu erhalten:

```text
desk-monitor/
├── include/          # Öffentliche C++20-Header (BaseWidget / Primitives / UI / Datasets / Common)
├── lib/WidgetSdk.lib # MSVC-x64-Release-Importbibliothek (verlinkt zur Laufzeit mit Host-WidgetSdk.dll)
├── cmake/WidgetPlugin.cmake
├── examples/         # Open-Source-Widget-Plugin-Beispiele (MinimalWidget)
└── widgets/          # Gemeinschaftliche Widget-Plugins
```

---

## 1. Plugin-Dateien vorbereiten

Verwenden Sie `examples/MinimalWidget/` als Startvorlage:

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

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` konfiguriert automatisch:
- C++20 (`cxx_std_20`), UTF-8 (`/utf-8`) und dynamische CRT `/MD` passend zum Host;
- Verlinkung gegen `WidgetSdk.lib`, `user32`, `gdi32` und `gdiplus`;
- Ausgabe nach `widgets/<WIDGET_ID>/` mit automatischer Bereitstellung von `widget.json`, `config.json`, `lang/` und `schemas/`.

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

## 2. Widget in C++ implementieren

Erben Sie von `Monitor::BaseWidget`, um automatisch Verschieben per Ziehen, Wechsel der Ebenen Topmost/Desktop/Wallpaper, Vollbild-Ausblendung, Deckkraft- & DPI-Skalierung, JSON-Persistenz und Kontextmenüs zu erhalten:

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
> **Codieren Sie keine plattformspezifischen IDs wie `"windows_local_1"` fest in Plugins**, damit Ihr Code auf zukünftige Plattformen (Linux / macOS) portierbar bleibt: Verwenden Sie immer `Monitor::AppEnv::BuiltInLocalDatasetId()`. Wenn Ihr Plugin eine Datenquellen-Auswahl erlaubt, zählen Sie Quellen über `dm.ListDatasets()` auf (`desc.builtIn == true` kennzeichnet die integrierte lokale Quelle des Hosts) und speichern Sie die gewählte ID in Ihrer Widget-Konfiguration.

---

## 3. Kompilieren & Bereitstellen

1. **Release-x64-DLL kompilieren** (passend zur ABI von Host-`DeskMonitor.exe` / `WidgetSdk.dll`):
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **Bereitstellen**: Kopieren Sie den erzeugten Ordner `build/Release/widgets/Minimal/` (oder `Clock/`) in das Verzeichnis `widgets/` neben `DeskMonitor.exe` und starten Sie die Anwendung neu.
3. **Lokalisierung (`lang/*.json`)**: Der Host stellt Plugin-Übersetzungen automatisch die in `widget.json` definierte `"id"` voran; halten Sie die Schlüssel in Ihren Plugin-Sprachdateien daher flach (z. B. `{ "Menu": "Clock", "Style": "Style" }`) ohne äußeren `"WidgetId"`-Wrapper.
4. **Lokalisierte Konfigurations-IntelliSense (`schemas/*.schema.json`)**: Fügen Sie unter Ihrem Plugin-Ordner `schemas/<lang>.schema.json` hinzu und verweisen Sie innerhalb von `allOf` auf `../../../schemas/<lang>/widget-base.schema.json`, damit Benutzer beim Bearbeiten von Konfigurationen automatisch lokalisierte `$schema`-Autovervollständigung und -Beschreibungen erhalten.
