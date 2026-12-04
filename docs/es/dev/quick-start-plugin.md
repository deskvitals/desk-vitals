# Inicio rápido de plugins

Clona [desk-monitor](https://github.com/halo-apps/desk-monitor) (o descarga el archivo independiente `WidgetSdk` desde Releases) para obtener un kit de desarrollo de plugins en C++20 listo para usar **sin necesidad de código fuente interno del host ni del entorno de ejecución**:

```text
desk-monitor/
├── include/          # Cabeceras públicas C++20 (BaseWidget / Primitives / UI / Datasets / Common)
├── lib/WidgetSdk.lib # Biblioteca de importación MSVC x64 Release (se enlaza en ejecución con WidgetSdk.dll del host)
├── cmake/WidgetPlugin.cmake
├── examples/         # Ejemplos de plugins de código abierto (MinimalWidget)
└── widgets/          # Plugins de widgets de la comunidad
```

---

## 1. Preparar los archivos del plugin

Usa `examples/MinimalWidget/` como plantilla inicial:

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

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` configura automáticamente:
- C++20 (`cxx_std_20`), UTF-8 (`/utf-8`) y CRT dinámico `/MD` coincidente con el host;
- Enlace contra `WidgetSdk.lib`, `user32`, `gdi32` y `gdiplus`;
- Salida hacia `widgets/<WIDGET_ID>/` con despliegue automático de `widget.json`, `config.json`, `lang/` y `schemas/`.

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

## 2. Implementar el widget en C++

Hereda de `Monitor::BaseWidget` para obtener automáticamente arrastre, cambio de capas Topmost/Desktop/Wallpaper, evasión de pantalla completa, opacidad y escalado DPI, persistencia JSON y menús contextuales:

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
> **No codifiques de forma rígida identificadores específicos de plataforma como `"windows_local_1"` dentro de los plugins** para que tu código siga siendo portable a futuras plataformas (Linux / macOS): utiliza siempre `Monitor::AppEnv::BuiltInLocalDatasetId()`. Si tu plugin permite seleccionar conjuntos de datos, enuméralos con `dm.ListDatasets()` (`desc.builtIn == true` identifica la fuente local integrada del host) y guarda el ID elegido en la configuración de tu widget.

---

## 3. Compilar y desplegar

1. **Compilar DLL Release x64** (coincidiendo con la ABI del host `DeskMonitor.exe` / `WidgetSdk.dll`):
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **Desplegar**: Copia la carpeta generada `build/Release/widgets/Minimal/` (o `Clock/`) dentro del directorio `widgets/` junto a `DeskMonitor.exe` y reinicia la aplicación.
3. **Localización (`lang/*.json`)**: El host antepone automáticamente el `"id"` definido en `widget.json` a las traducciones del plugin, así que mantén las claves planas dentro de tus archivos de idioma del plugin (por ejemplo, `{ "Menu": "Clock", "Style": "Style" }`) sin un contenedor externo `"WidgetId"`.
4. **IntelliSense de configuración localizada (`schemas/*.schema.json`)**: Agrega `schemas/<lang>.schema.json` dentro de la carpeta de tu plugin haciendo referencia a `../../../schemas/<lang>/widget-base.schema.json` dentro de `allOf` para que los usuarios obtengan automáticamente autocompletado y descripciones `$schema` localizadas al editar configuraciones.
