# DeskVitals

> 极轻量原生 C++20 桌面硬件、网络与远程服务器监控看板 —— 同时提供第三方原生插件开发套件（`WidgetSdk`）及官方多语种使用与开发文档。

[官方网站 (deskvitals.com)](https://deskvitals.com) · [下载安装版 / DMG (Releases)](https://github.com/deskvitals/desk-vitals/releases) · [问题反馈与建议 (Issues)](https://github.com/deskvitals/desk-vitals/issues) · [文档中心](./docs/index.md) · [插件开发入门](./docs/dev/quick-start-plugin.md)

---

## 仓库定位说明

**本仓库是 `DeskVitals` 对外公开的开发者生态与分发仓库**，承载：
- **官方软件发布与反馈**：[Releases](https://github.com/deskvitals/desk-vitals/releases) 安装包/DMG 分发、客户端内置更新检测目标，以及 [Issues](https://github.com/deskvitals/desk-vitals/issues) 用户反馈与需求追踪；
- **插件开发套件（`include/`、`lib/`、`cmake/`、`examples/`，MIT）**：面向第三方 C++20 插件开发者的 `WidgetSdk` 公开头文件、`WidgetSdk.lib` / `libWidgetSdk.dylib`、`WidgetPlugin.cmake` 与开源示例组件源码（`MinimalWidget`），`widgets/` 目录预留用于社区共建组件；
- **文档中心（`docs/`）**：提供完整 9 种语言（含中文与 [English](./docs/en/index.md)）官方用户指南与插件开发文档（同步展示于官网 `https://deskvitals.com/docs/`）。

> [!NOTE]
> `DeskVitals.exe` / `DeskVitals.app` 桌面客户端主程序、本机采集器、六大内置挂件、多语言/Schema 资产与授权模块在私有仓库维护；本公开仓库仅分发公共插件 SDK、示例与文档，**不包含闭源客户端及运行时内部源码**。

---

## 核心特性

- **原生极致轻量，告别冗余驻留开销**
  Windows 端采用纯 Win32 API + GDI+ 分层窗口（壁纸层按需加载 DirectComposition），macOS 端采用原生 AppKit + CoreGraphics，无 Electron / WebView 运行时负担，日常常驻物理内存极低。
- **按需采集（`MetricField` 订阅调度）**
  每个组件仅向数据源申报当前展示的指标字段；隐藏组件或取消勾选某个子维度（如关闭 FPS 或 Top 5 进程监控）时，后台对应采集器立即停用。
- **本机监控 + 多台 Linux / macOS SSH 远端主机**
  内置 Windows / macOS 本机采集器，同时支持挂载多个 `Linux (SSH)` / `macOS (SSH)` 远端主机数据源，支持自定义采样周期、独立启用/禁用开关与一键刷新。
- **六大内置桌面组件（支持多实例、任意拖拽、样式裁剪与自定义 JSON 布局）**
  - **状态（Status）**：提供默认 HUD 条、极简科技单行（Tech）、进度条卡片（Card）三种样式，支持 GPU / FPS / CPU / 内存 / 磁盘 / 网速子维度按需开关；
  - **流量（Traffic）**：本机或远端实时上下行速率、会话累计流量与 Top 5 进程带宽排行（支持单实例独立清零会话基线）；
  - **磁盘（Disk）**：磁盘读写速度、会话累计吞吐与 Top 5 进程磁盘 I/O 排行；
  - **总览（Table）**：多数据源同框对比表格，支持排序与全局/实例级自定义列；
  - **内存加速（Booster）**：极简桌面加速球，支持靠边自动折叠为迷你百分比胶囊，点击或长按蓄力释放闲置进程工作集并触发火箭发射与冲击波动效；
  - **桌面时钟（Clock）**：支持数字时钟与模拟表盘双样式、全球常用时区（自动处理夏令时）、12/24 小时制、日期与星期显示，可独立多开对比多地时间。
- **三层桌面兼容与多场景细节**
  - 支持 **顶层**（可稳固停靠任务栏且全屏/游戏自动避让）、**桌面**（位于桌面图标之上、普通窗口之下）、**壁纸**（嵌入桌面图标之下）三层切换；
  - 支持鼠标点击穿透、9 国语言无缝切换（简/繁中文、English、日本語、한국어、Русский、Deutsch、Español、Português）及编辑器 `$schema` 智能提示。

---

## 获取客户端与授权说明

- **下载体验**：前往 [GitHub Releases](https://github.com/deskvitals/desk-vitals/releases) 或官网 [deskvitals.com/download](https://deskvitals.com/download/) 下载最新版本（Windows 10/11 x64 / macOS 13+）。
- **免费与 Pro 权益**：
  - 官网安装版 / 绿色版内置 **7 天全功能试用**（开放多数据源与全部组件能力）；
  - 试用到期后，**本机核心硬件与流量监测永久免费保留**；如需持续启用多台 Linux SSH 远端数据源，可在软件托盘菜单「**授权与激活**」或官网购买一次买断授权（含 1 年免费更新权益与永久回退保障，最多绑定 3 台设备）。

---

## 目录结构

```text
desk-vitals/
├── include/                    # WidgetSdk 公开 C++20 头文件（BaseWidget / Primitives / UI / Datasets）
├── lib/
│   ├── WidgetSdk.lib           # Windows MSVC x64 Release 导入库（运行时由同级 WidgetSdk.dll 提供）
│   └── libWidgetSdk.dylib      # macOS Universal (arm64 + x86_64) 动态库
├── cmake/WidgetPlugin.cmake    # 插件 CMake helper（widget_add_plugin）
├── examples/                   # 官方开源桌面组件示例源码（MinimalWidget）
├── widgets/                    # 社区共建桌面组件目录（待提交）
├── docs/
│   ├── index.md                # 简体中文文档总入口（guide/ + dev/）
│   ├── en/                     # English Documentation
│   └── {zh-TW,ja,ko,de,es,pt-BR,ru}/  # 其余 7 种语言完整文档
├── CMakeLists.txt              # 一键构建全部开源组件的根 CMake 入口
└── LICENSE                     # MIT License（适用于本公开仓库内容）
```

---

## 第三方插件开发快速开始

环境要求：
- **Windows**：Windows 10/11、CMake ≥ 3.20、Visual Studio 2022+（x64 C++20 工具链）
- **macOS**：macOS 13+、CMake ≥ 3.20、Xcode Command Line Tools（Clang C++20）

```powershell
# Windows (x64)
cmake -B build -A x64
cmake --build build --config Release
```

```bash
# macOS
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

构建完成后，将产物目录 `Minimal/` 整体拷贝到客户端的 `widgets/` 目录（Windows：`DeskVitals.exe` 同级 `widgets/`；macOS：`DeskVitals.app/Contents/PlugIns/widgets/`）并重启客户端，即可加载示例桌面组件。

更多接入细节与文档请查阅：
- [官方文档总导航](./docs/index.md)
- [快速上手与日常操作](./docs/guide/quick-start.md)
- [内置组件详细说明](./docs/guide/widgets.md)
- [插件开发快速入门](./docs/dev/quick-start-plugin.md)
- [WidgetSdk 接口参考](./docs/dev/api-reference.md)
