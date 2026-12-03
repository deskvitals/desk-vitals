# Быстрый старт разработки плагина

Клонируйте [desk-monitor](https://github.com/halo-apps/desk-monitor) (или скачайте автономный архив `WidgetSdk` из раздела Releases), чтобы получить готовый к работе комплект разработки плагинов на C++20 **без необходимости в исходном коде хоста или среды выполнения**:

```text
desk-monitor/
├── include/          # Публичные заголовки C++20 (BaseWidget / Primitives / UI / Datasets / Common)
├── lib/WidgetSdk.lib # Библиотека импорта MSVC x64 Release (динамически связывается с хостом WidgetSdk.dll)
├── cmake/WidgetPlugin.cmake
└── widgets/          # Плагины виджетов с открытым исходным кодом (MinimalWidget / ClockWidget)
```

---

## 1. Подготовка файлов плагина

Используйте `widgets/MinimalWidget/` (или более функциональный `widgets/ClockWidget/`) в качестве стартового шаблона:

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

Функция `widget_add_plugin(WIDGET_ID TARGET_NAME ...)` автоматически настраивает:
- стандарт C++20 (`cxx_std_20`), кодировку UTF-8 (`/utf-8`) и динамическую CRT `/MD`, совместимую с хостом;
- компоновку с `WidgetSdk.lib`, `user32`, `gdi32` и `gdiplus`;
- вывод в `widgets/<WIDGET_ID>/` с автоматическим копированием `widget.json`, `config.json`, `lang/` и `schemas/`.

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

## 2. Реализация виджета на C++

Унаследуйтесь от `Monitor::BaseWidget`, чтобы автоматически получить перетаскивание, переключение слоёв Topmost/Desktop/Wallpaper, скрытие в полноэкранном режиме, прозрачность, масштабирование DPI, сохранение JSON и контекстные меню:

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
> **Не прописывайте жёстко платформенно-зависимые идентификаторы вроде `"windows_local_1"` внутри плагинов**, чтобы код оставался переносимым на будущие платформы (Linux / macOS): всегда используйте `Monitor::AppEnv::BuiltInLocalDatasetId()`. Если ваш плагин позволяет выбирать источник данных, перечисляйте наборы данных через `dm.ListDatasets()` (`desc.builtIn == true` определяет встроенный локальный источник хоста) и сохраняйте выбранный ID в конфигурации виджета.

---

## 3. Сборка и развёртывание

1. **Сборка Release x64 DLL** (совместимой по ABI с хостом `DeskMonitor.exe` / `WidgetSdk.dll`):
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **Развёртывание**: скопируйте созданную папку `build/Release/widgets/Minimal/` (или `Clock/`) в каталог `widgets/` рядом с `DeskMonitor.exe` и перезапустите приложение.
3. **Локализация (`lang/*.json`)**: хост автоматически добавляет префикс `"id"`, указанный в `widget.json`, к переводам плагина, поэтому храните ключи в языковых файлах плагина плоскими (например, `{ "Menu": "Clock", "Style": "Style" }`) без внешней обёртки `"WidgetId"`.
4. **Локализованные подсказки конфигурации (`schemas/*.schema.json`)**: добавьте `schemas/<lang>.schema.json` в папку плагина со ссылкой на `../../../schemas/<lang>/widget-base.schema.json` внутри `allOf`, чтобы пользователи автоматически получали локализованное автодополнение `$schema` и описания при редактировании конфигураций.
