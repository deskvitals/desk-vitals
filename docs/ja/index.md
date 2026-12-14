# DeskVitals ドキュメント

> 動的プラグイン拡張と宣言的レイアウトに対応した、軽量なネイティブ C++20 クロスプラットフォーム（Windows 10/11 & macOS 13+）デスクトップハードウェア・ネットワーク・ディスク・リモートサーバー監視ダッシュボード。

**言語 / Language**：[简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · 日本語 · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## 主な特長

- **ネイティブ軽量設計と極小メモリ常駐**：Windows 版は Win32 API + GDI+ レイヤードウィンドウ（必要時のみ DirectComposition をロード）、macOS 版はネイティブ AppKit + CoreGraphics を採用。ネイティブ EMI による CPU 消費電力取得（`pdh.dll` 常駐ゼロ）および NVIDIA `NvAPI`/`NVML` 厳密排他戦略により、標準状態の常駐物理メモリを極めて低く抑えます。
- **オンデマンドテレメトリとマルチベンダー対応**：すべてのウィジェットは現在表示に必要なフィールド（`MetricField` ビットマスク）のみをデータセットへ申告し、アクティブなサブスクライバーがないコレクターは自動的に一時停止または切断されます。NVIDIA / AMD / Intel GPU、インプロセス軽量 ETW によるゲーム FPS、および Windows の 2 段階 CPU 温度取得（ドライバー不要の ACPI + 公式サイト直接配布版でのオプション PawnIO）に対応しています。
- **マルチソースハイブリッド構成（`libssh2` 内蔵）**：Windows / macOS ローカルデータセットを標準内蔵し、インプロセス `libssh2` を介して任意の数のリモート Linux / macOS SSH ストリーミングデータセットを追加できます（外部 `ssh.exe` サブプロセス不要）。
- **6 種類の組み込みウィジェットと独立プラグインエコシステム**：`Status`（ステータス）、`Traffic`（トラフィック）、`Disk`（ディスク）、`Table`（概要テーブル）、`Booster`（メモリブースター）、`Clock`（デスクトップ時計）の 6 種類のウィジェットを内蔵し（いずれもワンクリックでの PNG 出力 / クリップボードコピーに対応）、独立したクロスプラットフォーム C++20 開発キット `WidgetSdk` を提供します。
- **9 言語と JSON Schema を標準搭載**：简体中文、繁體中文、English、日本語、한국어、Русский、Deutsch、Español、Português の 9 言語とローカル JSON Schema バリデーションおよび入力補完を標準搭載しています。

---

## ドキュメント一覧

### ユーザーガイド（User Guide）

- [クイックスタート](./guide/quick-start.md) — 動作環境、トレイメニュー構成、初回起動、スクリーンショット出力、日常的な操作方法
- [組み込みウィジェット](./guide/widgets.md) — ステータス、トラフィック、ディスク、概要テーブル、メモリブースター、時計の 6 ウィジェット、センサー無効時の表示、ウィンドウレイヤー動作
- [データセット管理](./guide/datasets.md) — ローカルハードウェアテレメトリ戦略（CPU 温度およびオプション PawnIO を含む）、Linux / macOS SSH リモート接続、トラブルシューティング
- [設定と高度なカスタマイズ](./guide/configuration.md) — クロスプラットフォーム設定ディレクトリ、30 日間日次ローテーションログ、グローバル単位体系、JSON Schema IntelliSense、カスタム `Layout`

### プラグイン開発者ガイド（Plugin Developer Guide）

- [アーキテクチャと SDK 概要](./dev/architecture.md) — レイヤー設計、プラグイン検出、ライフサイクル、C-ABI 契約
- [プラグイン開発クイックスタート](./dev/quick-start-plugin.md) — `WidgetPlugin.cmake` を用いたプラグイン DLL の作成・ビルド・デバッグ
- [WidgetSdk API リファレンス](./dev/api-reference.md) — `BaseWidget`、`IWidgetHost`、`IDatasetManager`、`MenuBuilder`、`I18n` リファレンス
- [宣言的レイアウト仕様](./dev/declarative-layout.md) — コード不要の JSON プリミティブレイアウト構文と `RenderContext` メトリクスバインディング
