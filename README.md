# DeskMonitor Plugin SDK & Documentation

> `DeskMonitor` 官方文档中心、多语言资源与 JSON Schema，以及第三方原生 C++20 插件开发套件（`WidgetSdk` 公开头文件、导入库与最小示例，不含闭源宿主及运行时内部源码）。

## 仓库定位（三仓拆分）

- **`desk-monitor`（本仓库，公开 MIT）**：
  - `sdk/`：插件开发套件（公开 ABI/基础库头文件 `include/`、导入库 `lib/WidgetSdk.lib`、`cmake/WidgetPlugin.cmake` 与最小示例 `examples/MinimalWidget/`）
  - `docs/`：官方用户手册与插件开发指南
  - `lang/` & `schemas/`：9 国语言基础资源包与配置 JSON Schema（欢迎社区提交翻译与校对 PR）
  - 同时作为 GitHub Releases 官方安装包 / 绿色版的公开发布仓库。
- **`desk-monitor-app`（私有仓库）**：Windows 主程序（`DeskMonitor.exe`）、`WidgetSdk.dll` 运行时实现、本机/SSH 遥测采集器、五大内置挂件与商业授权模块。
- **`desk-monitor-web`（私有仓库）**：官网前端（Astro）与授权/支付服务端（Cloudflare Workers + Hono + D1）。

---

## 目录结构

```text
desk-monitor/
├── sdk/
│   ├── include/                # WidgetSdk 公开 C++ 头文件（IWidget / BaseWidget / Primitives / UI / Datasets）
│   ├── lib/WidgetSdk.lib       # MSVC x64 Release 导入库（运行时由宿主 DeskMonitor 同级的 WidgetSdk.dll 提供）
│   ├── cmake/WidgetPlugin.cmake
│   └── examples/MinimalWidget/ # 最小可编译插件示例
├── docs/                       # 使用说明书（guide/）与插件开发文档（dev/）
├── lang/                       # 9 语种界面文案基准包
├── schemas/                    # 9 语种配置文件 JSON Schema
└── LICENSE                     # MIT License
```

---

## 快速编译示例插件

前置要求：Windows 10/11、CMake ≥ 3.20、Visual Studio 2022（x64 C++20 工具链）。

```powershell
cmake -S sdk/examples/MinimalWidget -B build -A x64
cmake --build build --config Release
```

编译产物位于 `build/Release/widgets/Minimal/`，将其整体复制到已安装的 `DeskMonitor.exe` 同级 `widgets/` 目录下并重启客户端即可加载测试。

详细接入步骤请阅读 [docs/dev/quick-start-plugin.md](./docs/dev/quick-start-plugin.md) 与 [docs/index.md](./docs/index.md)。
