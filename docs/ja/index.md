# DeskMonitor ドキュメント

> 動的プラグイン拡張と宣言的 JSON レイアウトに対応した、軽量なネイティブ Win32 / C++20 デスクトップハードウェア・ネットワーク・リモートサーバー監視ツール。

**言語 / Language**：[简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · 日本語 · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## 主な特長

- **超軽量ネイティブ設計**：Win32 API と GDI+ レイヤードウィンドウ（壁紙レイヤーではオンデマンドで DirectComposition を使用）上に直接構築されており、アイドル時の物理メモリ消費を約 1〜2 MB に抑えます。
- **オンデマンドテレメトリ**：各ウィジェットは現在表示しているフィールド（`MetricField` ビットマスク）のみを報告します。アクティブなサブスクライバーが存在しない場合、コレクターと SSH ストリームは自動的に一時停止または切断されます。
- **マルチソースハイブリッド構成**：組み込みの Windows ローカルテレメトリソースに加え、任意の数のリモート Linux SSH ストリーム（`linux.ssh`）を追加できます。
- **モジュラープラグインエコシステム**：組み込みの `Status`、`Traffic`、`Disk`、`Table`、`Booster` ウィジェットと、独立した `WidgetSdk` C++20 開発キットを提供します。
- **9 言語と JSON Schema を標準搭載**：`zh-CN`、`zh-TW`、`en-US`、`ja-JP`、`ko-KR`、`ru-RU`、`de-DE`、`es-ES`、`pt-BR` のローカライズパックおよびエディタ用 `$schema` IntelliSense を備えています。

---

## ドキュメント一覧

### ユーザーガイド（User Guide）

- [クイックスタート](./guide/quick-start.md) — 動作環境、トレイメニュー構成、初回起動、日常的な操作方法
- [組み込みウィジェット](./guide/widgets.md) — Status、Traffic、Disk、概要テーブル、メモリブースター、ウィンドウレイヤー、外観設定
- [データセット管理](./guide/datasets.md) — ローカル Windows コレクター、リモート Linux SSH 設定、ポーリング間隔、トラブルシューティング
- [設定と高度なカスタマイズ](./guide/configuration.md) — 設定ディレクトリの構成、グローバル単位設定、JSON Schema IntelliSense、カスタム `Layout`

### プラグイン開発者ガイド（Plugin Developer Guide）

- [アーキテクチャと SDK 概要](./dev/architecture.md) — レイヤー設計、プラグイン検出、ライフサイクル、C-ABI 契約
- [プラグイン開発クイックスタート](./dev/quick-start-plugin.md) — `WidgetPlugin.cmake` を用いたプラグイン DLL の作成・ビルド・デバッグ
- [WidgetSdk API リファレンス](./dev/api-reference.md) — `BaseWidget`、`IWidgetHost`、`IDatasetManager`、`MenuBuilder`、`I18n` リファレンス
- [宣言的レイアウト仕様](./dev/declarative-layout.md) — コード不要の JSON プリミティブレイアウト構文と `RenderContext` メトリクスバインディング
