# DeskVitals 文件中心

> 輕量級原生 C++20 跨平台（Windows 10/11 & macOS 13+）桌面硬體、網路、磁碟與遠端伺服器監控面板，支援動態外掛擴充與宣告式圖元配置。

**語言 / Language**：[简体中文](../index.md) · 繁體中文 · [English](../en/index.md) · [日本語](../ja/index.md) · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## 核心特色

- **原生輕量化與低記憶體駐留**：Windows 端基於 Win32 API + GDI+ 分層視窗（按需載入 DirectComposition），macOS 端基於原生 AppKit + CoreGraphics；採用原生 EMI 擷取 CPU 功耗（零 `pdh.dll` 駐留）與 NVIDIA `NvAPI`/`NVML` 嚴格互斥策略，預設常駐實體記憶體極低。
- **按需遙測與多廠商硬體支援**：所有元件皆向資料來源回報目前顯示所需欄位（`MetricField` 位元遮罩），無活躍訂閱的擷取器會自動休眠或中斷連線；支援 NVIDIA / AMD / Intel 顯示卡、處理程序內輕量 ETW 遊戲 FPS，以及 Windows 雙策略 CPU 溫度（免驅動 ACPI + 官網直發版可選 PawnIO）。
- **多資料來源混合編排（內建 `libssh2`）**：內建 Windows / macOS 本機資料來源，並支援透過處理程序內 `libssh2` 新增任意數量的遠端 Linux / macOS SSH 串流資料來源（零外部 `ssh.exe` 子處理程序）。
- **六大內建元件與獨立外掛生態系**：內建 `Status`（狀態）、`Traffic`（流量）、`Disk`（磁碟）、`Table`（總覽）、`Booster`（記憶體加速）、`Clock`（桌面時鐘）六大元件（皆支援一鍵匯出 PNG / 剪貼簿），並提供獨立的 `WidgetSdk` C++20 跨平台開發套件。
- **開箱即用多語言與 Schema**：內建簡體中文、繁體中文、English、日本語、한국어、Русский、Deutsch、Español、Português 9 種語言與本機 JSON Schema 驗證提示。

---

## 文件導覽

### 使用指南（User Guide）

- [快速上手](./guide/quick-start.md) — 執行環境需求、系統匣選單結構、首次啟用、截圖匯出與日常操作
- [內建元件說明](./guide/widgets.md) — 狀態、流量、磁碟、總覽、加速球、時鐘六大元件、感測器停用提示與圖層行為
- [資料來源管理](./guide/datasets.md) — 本機硬體遙測策略（含 CPU 溫度與可選 PawnIO）、Linux / macOS SSH 遠端接入與疑難排解
- [設定與進階自訂](./guide/configuration.md) — 跨平台設定目錄、30 天每日日誌、全域單位規則、JSON Schema 智慧提示與自訂 `Layout`

### 外掛開發指南（Plugin Developer Guide）

- [架構與 SDK 概觀](./dev/architecture.md) — 專案分層、外掛探索機制、生命週期與 C-ABI 介面契約
- [外掛開發快速入門](./dev/quick-start-plugin.md) — 使用 `WidgetPlugin.cmake` 建立、編譯與除錯您的第一個外掛 DLL
- [WidgetSdk API 參考](./dev/api-reference.md) — `BaseWidget`、`IWidgetHost`、`IDatasetManager`、`MenuBuilder` 與 `I18n` 介面參考
- [宣告式圖元 Layout 規範](./dev/declarative-layout.md) — 免編譯 JSON 圖元配置語法與 `RenderContext` 指標繫結規範
