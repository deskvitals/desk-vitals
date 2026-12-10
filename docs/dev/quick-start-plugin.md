# 插件开发快速入门

克隆 [desk-vitals](https://github.com/deskvitals/desk-vitals)（或从 Release 下载独立 `WidgetSdk` 压缩包）即可直接获得开箱即用的插件开发套件，**无需主程序或 `WidgetSdk` 内部源码**：

```text
desk-vitals/
├── include/          # 全部公共头文件（BaseWidget / Primitives / UI / Datasets / Common）
├── lib/WidgetSdk.lib # MSVC x64 Release 导入库（运行时依赖宿主 DeskVitals 同级的 WidgetSdk.dll）
├── cmake/WidgetPlugin.cmake
├── examples/         # 开源插件参考实现（MinimalWidget）
└── widgets/          # 社区共建桌面组件目录
```

---

## 1. 准备插件工程文件

以仓库自带开源示例插件 `examples/MinimalWidget/` 为模板创建目录：

### `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.20)
project(MinimalWidgetPlugin LANGUAGES CXX)

# 指向本仓库的 cmake 目录（或通过 -DWIDGET_SDK_DIR=... 传入仓库根目录）
list(APPEND CMAKE_MODULE_PATH "<path-to-desk-vitals>/cmake")
include(WidgetPlugin)

widget_add_plugin(MinimalWidget MinimalWidgetPlugin
    SOURCES MinimalWidget.cpp
)
```

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` 会自动配置：
- C++20（`cxx_std_20`）、UTF-8（`/utf-8`）及与宿主一致的 `/MD` 动态运行时；
- 链接 `WidgetSdk.lib`、`user32`、`gdi32`、`gdiplus`；
- 将产物输出至 `widgets/<WIDGET_ID>/`，并自动复制 `widget.json`、`config.json`、`new-instance.json`、`lang/` 与 `schemas/`。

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
  "description": "最小化桌面组件插件示例"
}
```

---

## 2. 编写插件 C++ 实现

继承 `Monitor::BaseWidget` 即可免费获得窗口拖拽、置顶/桌面/桌底三层切换、全屏避让、透明度与缩放、JSON 配置持久化、右键菜单等全套基础能力。

```cpp
#include "Common/AppEnv.h"
#include "Datasets/IDatasetManager.h"
#include "Widgets/BaseWidget.h"

namespace {

class MyWidget : public Monitor::BaseWidget {
public:
    explicit MyWidget(Monitor::IWidgetHost* host)
        : BaseWidget(host) {
        m_layer = 1; // 默认贴附桌面层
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
> **切勿在插件中硬编码 `"windows_local_1"` 等带平台前缀的数据源 ID**，以保证未来拓展到 Linux / macOS 时无需修改插件代码：可通过 `Monitor::AppEnv::BuiltInLocalDatasetId()` 获取当前宿主平台内置本机数据源 ID；若插件支持自由切换数据源，则通过 `dm.ListDatasets()` 枚举所有数据源（其中 `desc.builtIn == true` 表示当前平台本机内置源）让用户在右键菜单勾选并保存至自身配置文件。

---

## 3. 编译与部署调试

1. **构建 Release DLL**（注意与宿主 `DeskVitals.exe` / `WidgetSdk.dll` 匹配 Release / x64 ABI）：
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **拷贝部署**：将生成的 `build/Release/widgets/MinimalWidget/` 目录完整复制至宿主 `DeskVitals.exe` 同级的 `widgets/` 下。
3. **验证日志与调试**：若插件未加载，可在托盘 **设置 -> 日志** 打开 `app.log` 检查 API 版本匹配情况或清单解析日志。
4. **多语言目录说明（`lang/*.json`）**：宿主加载插件时会自动以 `widget.json` 中的 `"id"` 作为命名空间前缀，因此插件语言包内直接平铺写法（如 `{ "Menu": "时钟", "Style": "样式" }`）即可，**无需**在外层再包一层 `"WidgetId": { ... }`。
5. **配置文件智能提示（`schemas/*.schema.json`）**：在插件目录下新增 `schemas/<lang>.schema.json`（如 `zh-CN.schema.json`、`en-US.schema.json`）并通过 `"allOf": [{ "$ref": "../../../schemas/<lang>/widget-base.schema.json" }, ...]` 继承基础组件配置，即可在用户切换语言或打开配置文件时自动获得对应语种的编辑器 `$schema` 提示。
6. **单元测试支持**：在 `widget_add_plugin(... TESTS MyWidgetTests.cpp)` 中可利用 `DESKVITALS_CONFIG_DIR` 环境变量创建隔离临时配置目录进行无界面测试。
