# 外掛開發快速入門

複製 [desk-monitor](https://github.com/halo-apps/desk-monitor)（或從 Releases 下載獨立的 `WidgetSdk` 壓縮檔），即可取得開箱即用的 C++20 外掛開發套件，**完全無需主程式或執行階段內部原始碼**：

```text
desk-monitor/
├── include/          # 公開 C++20 標頭檔（BaseWidget / Primitives / UI / Datasets / Common）
├── lib/WidgetSdk.lib # MSVC x64 Release 匯入程式庫（執行階段連結至宿主 WidgetSdk.dll）
├── cmake/WidgetPlugin.cmake
└── widgets/          # 開源元件外掛範例（MinimalWidget / ClockWidget）
```

---

## 1. 準備外掛檔案

可使用 `widgets/MinimalWidget/`（或功能更豐富的 `widgets/ClockWidget/`）作為範本：

### `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.20)
project(MinimalWidgetPlugin LANGUAGES CXX)

# 指向 desk-monitor 根目錄的 cmake/（或傳入 -DWIDGET_SDK_DIR=...）
list(APPEND CMAKE_MODULE_PATH "<path-to-desk-monitor>/cmake")
include(WidgetPlugin)

widget_add_plugin(MinimalWidget MinimalWidgetPlugin
    SOURCES MinimalWidget.cpp
)
```

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` 會自動設定：
- C++20（`cxx_std_20`）、UTF-8（`/utf-8`）以及與宿主相符的 `/MD` 動態 CRT；
- 連結 `WidgetSdk.lib`、`user32`、`gdi32` 與 `gdiplus`；
- 輸出至 `widgets/<WIDGET_ID>/`，並自動部署 `widget.json`、`config.json`、`lang/` 與 `schemas/`。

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

## 2. 使用 C++ 實作元件

繼承 `Monitor::BaseWidget` 即可自動獲得拖曳移動、置頂/桌面/桌布三層圖層切換、全螢幕避讓、透明度與 DPI 縮放、JSON 持久化以及右鍵選單等功能：

```cpp
#include "Common/AppEnv.h"
#include "Datasets/IDatasetManager.h"
#include "Widgets/BaseWidget.h"

namespace {

class MyWidget : public Monitor::BaseWidget {
public:
    explicit MyWidget(Monitor::IWidgetHost* host)
        : BaseWidget(host) {
        m_layer = 1; // 預設貼附桌面圖層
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
> **切勿在外掛內部硬編碼 `"windows_local_1"` 等與平台綁定的 ID**，以確保您的程式碼在未來跨平台（Linux / macOS）時維持可攜性：請一律使用 `Monitor::AppEnv::BuiltInLocalDatasetId()`。若您的外掛支援切換資料來源，請透過 `dm.ListDatasets()` 列舉資料來源（`desc.builtIn == true` 代表宿主的本機內建來源）並將選定的 ID 持久化儲存於元件設定檔中。

---

## 3. 編譯與部署

1. **建置 Release x64 DLL**（需與宿主 `DeskMonitor.exe` / `WidgetSdk.dll` 的 ABI 一致）：
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **部署**：將產生的 `build/Release/widgets/Minimal/`（或 `Clock/`）資料夾複製到 `DeskMonitor.exe` 同層的 `widgets/` 目錄下，並重新啟動應用程式。
3. **在地化（`lang/*.json`）**：宿主會自動為外掛翻譯加上 `widget.json` 中定義的 `"id"` 前綴，因此請在外掛語系檔內保持扁平鍵值（例如 `{ "Menu": "時鐘", "Style": "樣式" }`），無須再包一層 `"WidgetId"`。
4. **在地化設定智慧提示（`schemas/*.schema.json`）**：在外掛資料夾下新增 `schemas/<lang>.schema.json`，並於 `allOf` 中參照 `../../../schemas/<lang>/widget-base.schema.json`，使用者在編輯設定檔時即可自動獲得在地化的 `$schema` 自動補全與欄位說明。
