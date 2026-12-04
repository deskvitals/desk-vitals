# Início rápido de plugins

Clone [desk-monitor](https://github.com/halo-apps/desk-monitor) (ou baixe o pacote independente `WidgetSdk` em Releases) para obter um kit de desenvolvimento de plugins C++20 pronto para uso **sem precisar do código-fonte interno do host ou do runtime**:

```text
desk-monitor/
├── include/          # Cabeçalhos públicos C++20 (BaseWidget / Primitives / UI / Datasets / Common)
├── lib/WidgetSdk.lib # Biblioteca de importação MSVC x64 Release (vincula em tempo de execução à WidgetSdk.dll do host)
├── cmake/WidgetPlugin.cmake
├── examples/         # Exemplos de plugins de código aberto (MinimalWidget)
└── widgets/          # Widgets colaborativos da comunidade
```

---

## 1. Preparar os arquivos do plugin

Use `examples/MinimalWidget/` como modelo inicial:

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

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` configura automaticamente:
- C++20 (`cxx_std_20`), UTF-8 (`/utf-8`) e CRT dinâmico `/MD` compatível com o host;
- Vinculação com `WidgetSdk.lib`, `user32`, `gdi32` e `gdiplus`;
- Saída em `widgets/<WIDGET_ID>/` com implantação automática de `widget.json`, `config.json`, `lang/` e `schemas/`.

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

## 2. Implementar o widget em C++

Herde de `Monitor::BaseWidget` para receber automaticamente arraste, troca de camadas Topmost/Desktop/Wallpaper, ocultação em tela cheia, opacidade e escala DPI, persistência em JSON e menus de contexto:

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
> **Não fixe IDs específicos de plataforma como `"windows_local_1"` dentro dos plugins** para manter seu código portável para futuras plataformas (Linux / macOS): use sempre `Monitor::AppEnv::BuiltInLocalDatasetId()`. Se o plugin permitir selecionar conjuntos de dados, liste-os via `dm.ListDatasets()` (`desc.builtIn == true` identifica a fonte local integrada do host) e salve o ID escolhido na configuração do widget.

---

## 3. Compilar e implantar

1. **Compilar DLL Release x64** (compatível com a ABI do host `DeskMonitor.exe` / `WidgetSdk.dll`):
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **Implantar**: Copie a pasta gerada `build/Release/widgets/Minimal/` (ou `Clock/`) para o diretório `widgets/` ao lado de `DeskMonitor.exe` e reinicie o aplicativo.
3. **Localização (`lang/*.json`)**: O host prefixa automaticamente as traduções do plugin com o `"id"` definido em `widget.json`, portanto mantenha as chaves planas nos arquivos de idioma do plugin (por exemplo, `{ "Menu": "Clock", "Style": "Style" }`), sem um invólucro externo `"WidgetId"`.
4. **IntelliSense de configuração localizada (`schemas/*.schema.json`)**: Adicione `schemas/<lang>.schema.json` na pasta do seu plugin referenciando `../../../schemas/<lang>/widget-base.schema.json` dentro de `allOf` para que os usuários tenham preenchimento automático e descrições `$schema` localizadas ao editar configurações.
