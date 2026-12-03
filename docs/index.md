# DeskMonitor 文档中心

> 轻量级原生 Win32 / C++20 桌面硬件、网络与远程服务器监控看板，支持动态插件扩展与声明式图元布局。

**语言 / Language**：简体中文 · [繁體中文](./zh-TW/index.md) · [English](./en/index.md) · [日本語](./ja/index.md) · [한국어](./ko/index.md) · [Deutsch](./de/index.md) · [Español](./es/index.md) · [Português](./pt-BR/index.md) · [Русский](./ru/index.md)

## 核心特点

- **原生轻量化**：基于 Win32 API 与 GDI+ 分层窗口架构（按需加载 DirectComposition），默认驻留物理内存极低。
- **按需遥测采集**：所有组件向数据源上报当前展示所需字段（`MetricField` 位掩码），无活跃订阅的采集器自动挂起或断开连接。
- **多数据源混合编排**：内置本机 Windows 遥测数据源（`windows_local_1`），并支持添加任意多个远端 Linux SSH 流式数据源（`linux.ssh`）。
- **模块化插件生态**：内置 `Monitor`（状态）、`Traffic`（流量）、`Disk`（磁盘）、`Table`（总览）四大组件，并提供独立的 `WidgetSdk` C++ 开发套件。
- **开箱即用多语言与 Schema**：内置简体中文、繁体中文、English、日本語、한국어、Русский、Deutsch、Español、Português 9 种语言与本地 JSON Schema 校验提示。

---

## 文档导航

### 使用说明书（User Guide）

- [快速上手](./guide/quick-start.md) — 运行要求、托盘菜单结构、首次启用与日常操作
- [内置组件说明](./guide/widgets.md) — 状态组件、流量组件、总览表格、图层位置与个性化外观
- [数据源管理](./guide/datasets.md) — 本机监控、Linux SSH 远端主机接入、采样频率与故障排查
- [配置与高级定制](./guide/configuration.md) — 配置目录说明、全局单位体系、JSON Schema 智能提示与自定义 `Layout`

### 插件开发说明书（Plugin Developer Guide）

- [架构与 SDK 概览](./dev/architecture.md) — 工程分层、插件发现机制、生命周期与 C-ABI 接口契约
- [插件开发快速入门](./dev/quick-start-plugin.md) — 使用 `WidgetPlugin.cmake` 创建、编译并调试第一个插件 DLL
- [WidgetSdk 接口参考](./dev/api-reference.md) — `BaseWidget`、`IWidgetHost`、`IDatasetManager`、`MenuBuilder` 与 `I18n` 参考
- [声明式图元 Layout 规范](./dev/declarative-layout.md) — 免编译 JSON 图元布局语法与 `RenderContext` 指标绑定规范
