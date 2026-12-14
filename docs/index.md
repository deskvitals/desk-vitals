# DeskVitals 文档中心

> 轻量级原生 C++20 跨平台（Windows 10/11 & macOS 13+）桌面硬件、网络、磁盘与远程服务器监控看板，支持动态插件扩展与声明式图元布局。

**语言 / Language**：简体中文 · [繁體中文](./zh-TW/index.md) · [English](./en/index.md) · [日本語](./ja/index.md) · [한국어](./ko/index.md) · [Deutsch](./de/index.md) · [Español](./es/index.md) · [Português](./pt-BR/index.md) · [Русский](./ru/index.md)

## 核心特点

- **原生轻量化与低内存驻留**：Windows 端基于 Win32 API + GDI+ 分层窗口（按需加载 DirectComposition），macOS 端基于原生 AppKit + CoreGraphics；采用原生 EMI 采集 CPU 功耗（零 `pdh.dll` 驻留）与 NVIDIA `NvAPI`/`NVML` 严格互斥策略，默认常驻物理内存极低。
- **按需遥测与多厂商硬件支持**：所有组件向数据源上报当前展示所需字段（`MetricField` 位掩码），无活跃订阅的采集器自动挂起或断开连接；支持 NVIDIA / AMD / Intel 显卡、进程内轻量 ETW 游戏 FPS 与 Windows 双策略 CPU 温度（免驱 ACPI + 直装版可选 PawnIO）。
- **多数据源混合编排（内置 `libssh2`）**：内置 Windows / macOS 本机数据源，并支持通过进程内 `libssh2` 添加任意多个远端 Linux / macOS SSH 流式数据源（零外部 `ssh.exe` 子进程）。
- **六大内置组件与独立插件生态**：内置 `Status`（状态）、`Traffic`（流量）、`Disk`（磁盘）、`Table`（总览）、`Booster`（内存加速）、`Clock`（桌面时钟）六大组件（均支持一键导出 PNG / 剪贴板），并提供独立的 `WidgetSdk` C++20 跨平台开发套件。
- **开箱即用多语言与 Schema**：内置简体中文、繁體中文、English、日本語、한국어、Русский、Deutsch、Español、Português 9 种语言与本地 JSON Schema 校验提示。

---

## 文档导航

### 使用说明书（User Guide）

- [快速上手](./guide/quick-start.md) — 运行要求、托盘菜单结构、首次启用、截图导出与日常操作
- [内置组件说明](./guide/widgets.md) — 状态、流量、磁盘、总览、加速球、时钟六大组件、传感器禁用提示与图层行为
- [数据源管理](./guide/datasets.md) — 本机硬件遥测策略（含 CPU 温度与可选 PawnIO）、Linux / macOS SSH 远端接入与故障排查
- [配置与高级定制](./guide/configuration.md) — 跨平台配置目录、30 天按天日志、全局单位体系、JSON Schema 智能提示与自定义 `Layout`

### 插件开发说明书（Plugin Developer Guide）

- [架构与 SDK 概览](./dev/architecture.md) — 工程分层、插件发现机制、生命周期与 C-ABI 接口契约
- [插件开发快速入门](./dev/quick-start-plugin.md) — 使用 `WidgetPlugin.cmake` 创建、编译并调试第一个插件 DLL
- [WidgetSdk 接口参考](./dev/api-reference.md) — `BaseWidget`、`IWidgetHost`、`IDatasetManager`、`MenuBuilder` 与 `I18n` 参考
- [声明式图元 Layout 规范](./dev/declarative-layout.md) — 免编译 JSON 图元布局语法与 `RenderContext` 指标绑定规范
