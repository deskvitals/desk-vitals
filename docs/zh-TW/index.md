# DeskMonitor 文件中心

> 輕量級原生 Win32 / C++20 桌面硬體、網路與遠端伺服器監控面板，支援動態外掛擴充與宣告式圖元配置。

**語言 / Language**：[简体中文](../index.md) · 繁體中文 · [English](../en/index.md) · [日本語](../ja/index.md) · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## 核心特色

- **原生極致輕量**：直接建構於 Win32 API 與 GDI+ 分層視窗架構（桌面底層模式按需載入 DirectComposition），常駐實體記憶體僅約 1–2 MB。
- **按需遙測擷取**：所有元件皆會回報目前顯示所需的欄位（`MetricField` 位元遮罩），無活躍訂閱者時，背景擷取器與 SSH 串流會自動休眠或中斷連線。
- **多資料來源混合編排**：內建本機 Windows 遙測資料來源，並支援新增任意數量的遠端 Linux SSH 串流資料來源（`linux.ssh`）。
- **模組化外掛生態系**：內建 `Status`、`Traffic`、`Disk`、`Table`、`Booster` 五大元件，並提供獨立的 `WidgetSdk` C++20 開發套件。
- **開箱即用 9 國語言與 JSON Schema**：內建 `zh-CN`、`zh-TW`、`en-US`、`ja-JP`、`ko-KR`、`ru-RU`、`de-DE`、`es-ES`、`pt-BR` 在地化語系包與編輯器 `$schema` 智慧提示。

---

## 文件導覽

### 使用指南（User Guide）

- [快速上手](./guide/quick-start.md) — 系統需求、系統匣選單結構、首次啟動與日常操作
- [內建元件說明](./guide/widgets.md) — Status、Traffic、Disk、總覽表格、記憶體加速球、視窗圖層與外觀設定
- [資料來源管理](./guide/datasets.md) — 本機 Windows 擷取器、遠端 Linux SSH 設定、取樣頻率與疑難排解
- [設定與進階自訂](./guide/configuration.md) — 設定目錄結構、全域單位規則、JSON Schema 智慧提示與自訂 `Layout`

### 外掛開發指南（Plugin Developer Guide）

- [架構與 SDK 概觀](./dev/architecture.md) — 分層架構設計、外掛探索機制、生命週期與 C-ABI 介面契約
- [外掛開發快速入門](./dev/quick-start-plugin.md) — 使用 `WidgetPlugin.cmake` 建立、編譯與除錯您的第一個外掛 DLL
- [WidgetSdk API 參考](./dev/api-reference.md) — `BaseWidget`、`IWidgetHost`、`IDatasetManager`、`MenuBuilder` 與 `I18n` 介面參考
- [宣告式圖元 Layout 規範](./dev/declarative-layout.md) — 免編譯 JSON 圖元配置語法與 `RenderContext` 指標繫結規範
