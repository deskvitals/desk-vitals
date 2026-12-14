# 設定と高度なカスタマイズ

## 1. 設定ファイルの保存場所

デフォルトでは、ユーザーデータはシステムのユーザー設定ディレクトリに永続保存されます（Windows は `%APPDATA%\DeskVitals\`、macOS は `~/Library/Application Support/DeskVitals/`）：

```text
%APPDATA%\DeskVitals\
├── app.json                    # グローバル設定（ConfigVersion、自動起動、言語、単位スタイルなど）
├── backups\                    # 設定バージョン自動アップグレード前に保存されるスナップショットバックアップ
├── datasets\                   # データセット設定ディレクトリ
│   ├── windows_local_1.json    # macOS 版は macos_local_1.json
│   ├── linux_ssh_*.json
│   └── macos_ssh_*.json
├── widgets\                    # 各ウィジェットインスタンス設定およびカスタムアセット
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   ├── Table_1.json
│   ├── Booster_1.json
│   └── Clock_1.json
└── log\                        # 日次ローテーション実行ログ（app-YYYY-MM-DD.log、30 日間自動保持）とクラッシュ記録（crash.log）
```

> [!TIP]
> ポータブル運用や複数環境の分離を行いたい場合は、起動前に環境変数 `DESKVITALS_CONFIG_DIR` に任意のディレクトリを設定してください。`app.json`、`datasets/`、`widgets/`、`log/` のすべてがそのディレクトリから読み書きされます。

---

## 2. グローバル単位ルール（トレイ -> 設定 -> 単位）

邪魔にならない視認性と専門的な精度を両立するため、グローバル単位は 2 種類の表示スタイルと独立したネットワーク速度スイッチを提供しています：

- **コンパクト（デフォルト）**：簡潔で省スペースな表記（例：`1.2M/s`、`850K`）。
- **標準**：完全な標準バイト単位表記（例：`1.2 MB/s`、`850 KB`）。
- **ビット単位の通信速度（独立チェックボックス）**：オンにすると**ネットワーク速度のみ**を回線事業者表記のビットレート（`Mbps` / `Kbps`）へ切り替え、ディスク読み書き速度と累計通信量はバイト単位のまま維持します。

---

## 3. 多言語サポート

現在 **9 言語の UI および Schema** を標準内蔵しており、トレイの **設定 -> 言語** から即座に切り替えられます：

- 简体中文（`zh-CN`）
- 繁體中文（`zh-TW`）
- English（`en-US`）
- 日本語（`ja-JP`）
- 한국어（`ko-KR`）
- Русский（`ru-RU`）
- Deutsch（`de-DE`）
- Español（`es-ES`）
- Português（`pt-BR`）

言語を切り替えると、ウィジェットメニュー、描画ヘッダー、およびウィジェット設定保存時に自動出力される `$schema` パスのすべてが選択した言語へ同期更新されます。

---

## 4. JSON Schema IntelliSense とカスタム外観

ウィジェットの右クリックメニューから **詳細 -> 設定** を開くと、設定ファイルの先頭行に対応するローカル `$schema`（例：`schemas/ja-JP.schema.json` または `widget-base.schema.json`）が自動関連付けされます。VS Code などのモダンなエディタで開けば、列挙候補の補完、型チェック、日本語でのフィールド説明がそのまま利用できます。

主な拡張カスタマイズ機能：

- **画面端アンカー**：固定の `PosX` / `PosY` の代わりに `Left` / `Right` と `Top` / `Bottom`（96-DPI 論理ピクセル単位）を使用することで、ウィジェットの表示幅が動的に伸縮しても指定した画面端にぶれず固定されます。
- **カスタム背景画像**：`BackgroundImage`（絶対パス、または `widgets/` やプラグインディレクトリからの相対パス）、`BackgroundImageMode`（`cover` / `contain` / `stretch` / `center`）、および `BackgroundImageOpacity` を設定できます。
- **カスタム `Layout` プリミティブツリー**：設定ファイルに `"Layout": { ... }` を追加するだけで、純粋な JSON によってウィジェットの描画レイアウトを自在に差し替えられます。詳細な記述方法は [宣言的レイアウト仕様](../dev/declarative-layout.md) を参照してください。
