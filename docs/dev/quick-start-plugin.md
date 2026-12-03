# 插件开发快速入门

克隆 [desk-monitor](https://github.com/halo-apps/desk-monitor)（或从 Release 下载独立 `WidgetSdk` 压缩包）即可直接获得开箱即用的插件开发套件，**无需主程序或 `WidgetSdk` 内部源码**：

```text
desk-monitor/
├── include/          # 全部公共头文件（BaseWidget / Primitives / UI / Datasets / Common）
├── lib/WidgetSdk.lib # MSVC x64 Release 导入库（运行时依赖宿主 DeskMonitor 同级的 WidgetSdk.dll）
├── cmake/WidgetPlugin.cmake
└── widgets/          # 开源插件参考实现（MinimalWidget / ClockWidget）
```

---

## 1. 准备插件工程文件

以仓库自带开源插件 `widgets/MinimalWidget/`（或功能更丰富的 `widgets/ClockWidget/`）为模板创建目录：

### `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.20)
project(MinimalWidgetPlugin LANGUAGES CXX)

# 指向本仓库的 cmake 目录（或通过 -DWIDGET_SDK_DIR=... 传入仓库根目录）
list(APPEND CMAKE_MODULE_PATH "<path-to-desk-monitor>/cmake")
include(WidgetPlugin)

widget_add_plugin(MinimalWidget MinimalWidgetPlugin
    SOURCES MinimalWidget.cpp
)
```

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` 会自动配置：
- C++20（`cxx_std_20`）、UTF-8（`/utf-8`）及与宿主一致的 `/MD` 动态运行时；
- 链接 `WidgetSdk.lib`、`user32`、`gdi32`、`gdiplus`；
- 将产物输出至 `widgets/<WIDGET_ID>/`，并自动复制 `widget.json`、`config.json`、`lang/` 与 `schemas/`。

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
> **切勿在插件中硬编码 `"windows_local_1"` 等带平台前缀的数据源 ID**，以保证未来拓展到 Linux / macOS 时无需修改插件代码：可通过 `Monitor::AppEnv::BuiltInLocalDatasetId()` 获取当前宿主平台内置本机数据源 ID；若插件支持自由切换数据源，则通过 `dm.ListDatasets()` 枚举所有数据源（其中 `desc.builtIn == true` 表示当前平台本机内置源）让用户在右键菜单勾选并保存至自身配置文件。

---

## 3. 编译与部署调试

1. **构建 Release DLL**（注意与宿主 `DeskMonitor.exe` / `WidgetSdk.dll` 匹配 Release / x64 ABI）：
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **拷贝部署**：将生成的 `build/Release/widgets/MinimalWidget/` 目录完整复制至宿主 `DeskMonitor.exe` 同级的 `widgets/` 下。
3. **验证日志与调试**：若插件未加载，可在托盘 **设置 -> 日志** 打开 `app.log` 检查 API 版本匹配情况或清单解析日志。
4. **单元测试支持**：在 `widget_add_plugin(... TESTS MyWidgetTests.cpp)` 中可利用 `MONITOR_CONFIG_DIR` 环境变量创建隔离临时配置目录进行无界面测试。
