# 設定と高度なカスタマイズ

## 1. 設定ディレクトリの構成

デフォルトでは、ユーザー設定は Windows のローミング AppData に保存されます：

```text
%APPDATA%\DeskMonitor\
├── app.json                    # グローバル設定（ConfigVersion、自動起動、言語、単位など）
├── backups\                    # 設定スキーマ移行前に自動保存されるスナップショット
├── datasets\                   # データセット設定ファイル
│   ├── windows_local_1.json
│   └── linux_ssh_*.json
├── widgets\                    # ウィジェットインスタンスごとの設定とカスタムアセット
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   └── Table_1.json
└── log\                        # 実行ログ（app.log）とクラッシュレポート（crash.log）
```

> [!TIP]
> ポータブル運用やマルチプロファイル分離を行う場合は、DeskMonitor 起動前に環境変数 `MONITOR_CONFIG_DIR` を任意のディレクトリに設定してください。すべての設定、データセット、ウィジェット、ログファイルがそのパスから読み書きされます。

---

## 2. グローバル単位システム（トレイ -> 設定 -> 単位）

DeskMonitor では 2 つの表示スタイルと独立したビット毎秒トグルを提供しています：

- **コンパクト（デフォルト）**：超短形式で省スペースな表記（例：`1.2M/s`、`850K`）。
- **標準**：完全なバイト単位表記（例：`1.2 MB/s`、`850 KB`）。
- **ネットワーク速度をビット表示（独立チェックボックス）**：**ネットワーク速度のみ** を ISP 式のビットレート（`Mbps` / `Kbps`）に切り替え、ディスクスループットと累計通信量はバイト単位のまま維持します。

---

## 3. 多言語サポート

**9 言語の完全な UI および Schema ロケール** を同梱しており、トレイの **設定 -> 言語** からリアルタイムに切り替えられます：

- 簡体字中国語（`zh-CN`）
- 繁体字中国語（`zh-TW`）
- English（`en-US`）
- 日本語（`ja-JP`）
- 한국어（`ko-KR`）
- Русский（`ru-RU`）
- Deutsch（`de-DE`）
- Español（`es-ES`）
- Português（`pt-BR`）

言語を切り替えると、すべてのメニュー、描画ヘッダー、および JSON 設定ファイルに保存される `$schema` URI が即座に更新されます。

---

## 4. JSON Schema IntelliSense とカスタムスタイリング

ウィジェットまたはデータセットで **設定** を開くと、DeskMonitor は JSON ファイルの先頭にローカライズされた `$schema` URI を書き込みます。VS Code などのモダンなエディタで開けば、入力補完、列挙候補、フィールド説明を利用できます。

主な高度なカスタマイズ項目：

- **画面端アンカー**：固定の `PosX` / `PosY` の代わりに `Left` / `Right` と `Top` / `Bottom`（96-DPI 論理ピクセル単位）を使用することで、テキスト幅が変化してもウィジェットを画面端にきれいに固定できます。
- **カスタム背景画像**：`BackgroundImage`（絶対パス、または `widgets/` やプラグインディレクトリからの相対パス）、`BackgroundImageMode`（`cover` / `contain` / `stretch` / `center`）、`BackgroundImageOpacity` を設定します。
- **カスタム宣言的 `Layout` ツリー**：JSON 内に `"Layout": { ... }` を追加すると、C++ コードを書かずに描画レイアウトを上書きできます。詳細は [宣言的レイアウト仕様](../dev/declarative-layout.md) を参照してください。
