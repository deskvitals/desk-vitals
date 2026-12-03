# 플러그인 빠른 시작

[desk-monitor](https://github.com/halo-apps/desk-monitor)를 복제(또는 Releases에서 독립형 `WidgetSdk` 아카이브 다운로드)하면 **내부 호스트나 런타임 소스 코드 없이도 바로 사용할 수 있는** C++20 플러그인 개발 키트를 얻을 수 있습니다:

```text
desk-monitor/
├── include/          # 공개 C++20 헤더(BaseWidget / Primitives / UI / Datasets / Common)
├── lib/WidgetSdk.lib # MSVC x64 Release 임포트 라이브러리(런타임에 호스트 WidgetSdk.dll과 링크)
├── cmake/WidgetPlugin.cmake
└── widgets/          # 오픈 소스 위젯 플러그인(MinimalWidget / ClockWidget)
```

---

## 1. 플러그인 파일 준비

`widgets/MinimalWidget/`(또는 기능이 더 풍부한 `widgets/ClockWidget/`)를 시작 템플릿으로 사용하세요:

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

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)`은 다음을 자동으로 구성합니다:
- 호스트와 일치하는 C++20 (`cxx_std_20`), UTF-8 (`/utf-8`) 및 `/MD` 동적 CRT;
- `WidgetSdk.lib`, `user32`, `gdi32` 및 `gdiplus` 링크;
- `widgets/<WIDGET_ID>/`로 출력 및 `widget.json`, `config.json`, `lang/`, `schemas/` 자동 배포.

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

## 2. C++로 위젯 구현

`Monitor::BaseWidget`을 상속하면 드래그 이동, Topmost/Desktop/Wallpaper 레이어 전환, 전체 화면 회피, 불투명도 및 DPI 배율 조정, JSON 영속성, 컨텍스트 메뉴가 자동으로 제공됩니다:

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
> 향후 다른 플랫폼(Linux / macOS)에서도 코드가 이식 가능하도록 **플러그인 내부에 `"windows_local_1"` 같은 플랫폼 종속 ID를 하드코딩하지 마세요**. 항상 `Monitor::AppEnv::BuiltInLocalDatasetId()`를 사용하세요. 플러그인이 데이터셋 선택을 허용한다면 `dm.ListDatasets()`를 통해 데이터셋을 열거하고(`desc.builtIn == true`로 호스트의 기본 로컬 소스를 식별) 선택한 ID를 위젯 설정에 저장하세요.

---

## 3. 빌드 및 배포

1. **Release x64 DLL 빌드** (호스트 `DeskMonitor.exe` / `WidgetSdk.dll` ABI와 일치):
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **배포**: 생성된 `build/Release/widgets/Minimal/` (또는 `Clock/`) 폴더를 `DeskMonitor.exe` 옆의 `widgets/` 디렉터리에 복사한 후 앱을 다시 시작합니다.
3. **로컬라이제이션 (`lang/*.json`)**: 호스트가 `widget.json`에 정의된 `"id"`를 플러그인 번역 앞에 자동으로 붙이므로, 플러그인 언어 파일 내부의 키는 바깥쪽 `"WidgetId"` 래퍼 없이 평면적으로 유지하세요(예: `{ "Menu": "Clock", "Style": "Style" }`).
4. **현지화된 설정 IntelliSense (`schemas/*.schema.json`)**: 플러그인 폴더 아래에 `allOf` 내부에서 `../../../schemas/<lang>/widget-base.schema.json`을 참조하는 `schemas/<lang>.schema.json`을 추가하면 사용자가 설정을 편집할 때 현지화된 `$schema` 자동 완성과 설명을 자동으로 받을 수 있습니다.
