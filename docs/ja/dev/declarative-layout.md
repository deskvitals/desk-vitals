# 宣言的レイアウト仕様

エンドユーザーもプラグイン開発者も、C++ の描画コードを記述または再コンパイルすることなく、JSON 内の `"Layout": { ... }` を使ってウィジェットの外観を完全に上書きできます。

ウィジェット設定に有効な `"Layout"` オブジェクトが含まれており、プラグインが以下を呼び出す場合：

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

レンダリングエンジンは `RenderContext` からリアルタイムのテレメトリ値をバインドしながら、プリミティブツリーの計測・レイアウト・描画を自動的に実行します。

---

## 1. 共通プリミティブプロパティ

| フィールド | 型 | デフォルト | 説明 |
| :--- | :--- | :--- | :--- |
| `type` | `string` | 必須 | `"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | 相対オフセット |
| `width`, `height` | `number` | `-1`（自動） | 明示的サイズ（`ScaleFactor` とモニター DPI でスケーリング） |
| `margin` | `number \| [L,T,R,B]` | `0` | 外側マージン（`marginLeft` / `marginTop` / `marginRight` / `marginBottom` も利用可能） |
| `visible` | `boolean` | `true` | プリミティブの表示切り替え |
| `displayMode` | `string` | `"always"` | シーン表示フィルタ：`"always"`、`"desktop"`、`"focus"`、`"fullscreen"`、または `"gaming"` |

カラー文字列は 6 桁の `#RRGGBB` または 8 桁の `#AARRGGBB` 16 進数形式に対応しています。

---

## 2. プリミティブ種別

### `container`

子プリミティブをグループ化し、配置フロー方向とカード背景の描画を制御します：

| フィールド | 型 | デフォルト | 説明 |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | `"vertical"`、`"horizontal"`、または絶対（`x`/`y`）配置 |
| `spacing` | `number` | `6.0` | 子要素間の間隔 |
| `padding` | `number \| [L,T,R,B]` | `0` | 内側パディング（`paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom` も利用可能） |
| `bgColor` | `string` | 透明 | 背景塗りつぶし色 |
| `borderColor` | `string` | 透明 | 枠線の色 |
| `borderWidth` | `number` | `1.0` | 枠線の太さ |
| `borderRadius` | `number` | `6.0` | 角丸の半径 |
| `applyWidgetOpacity` | `boolean` | `false` | グローバルウィジェットの `OpacityMode` を乗算するかどうか |
| `backgroundImage` | `string` | `""` | 背景画像のパス |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | 画像の不透明度（`0.0 ~ 1.0`） |
| `children` | `array` | `[]` | 子プリミティブの配列 |

### `text`

| フィールド | 型 | デフォルト | 説明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | バインドする `RenderContext` メトリクスキー（空の場合は静的 `text` を描画） |
| `text` | `string` | `""` | 静的文字列 |
| `fallbackText` | `string` | `"-"` | メトリクス欠損/利用不可時のプレースホルダー |
| `fontFamily` | `string` | `"Segoe UI"` | フォントファミリー名 |
| `fontSize` | `number` | `9.5` | 基本フォントサイズ（pt） |
| `bold` | `boolean` | `false` | 太字スタイル切り替え |
| `fontColor` / `color` | `string` | 白 | テキスト色 |
| `align` | `string` | `"left"` | `"left"` / `"center"` / `"right"` |
| `unit` | `string` | 自動 | メトリクス単位サフィックスの上書き |
| `unitScale` | `number` | `0.78` | `fontSize` に対する単位フォント倍率 |
| `unitColor` | `string` | 抑えたメイン色 | 単位テキスト色 |
| `unitGap` | `number` | `3.0` | 数値と単位の間の余白 |
| `unitPosition` | `string` | `"bottom"` | 単位の垂直配置位置 |

### `bar`（プログレス / デュアル比率バー）

| フィールド | 型 | デフォルト | 説明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | プライマリメトリクスキー |
| `bindSecondary` | `string` | `""` | オプションのセカンダリメトリクスキー（アップロード/ダウンロード比率バー用） |
| `max` | `number` | `100.0` | フルスケール最大値 |
| `autoRange` | `boolean` | `false` | 範囲を自動的に正規化 |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | プライマリ塗りつぶし / セカンダリ塗りつぶし / トラック背景 |
| `borderRadius` | `number` | `3.0` | 角丸の半径 |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` または `"vertical"` |

### `line`（スパークライン / 履歴グラフ）

| フィールド | 型 | デフォルト | 説明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | メトリクスキー（フレーム更新ごとに履歴ポイントを自動追加） |
| `historySize` | `integer` | `60` | 最大履歴サンプル数（最小 `2`） |
| `min` / `max` | `number` | `0.0` / `100.0` | 固定 Y 軸の上下限 |
| `autoRange` | `boolean` | `true` | 表示中の最小/最大値に合わせて Y 軸を自動スケーリング |
| `lineWidth` | `number` | `1.6` | 線の太さ |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | 線の色 / エリア塗りつぶし / 背景 |
| `borderRadius` | `number` | `4.0` | 角丸の半径 |

### `divider`

| フィールド | 型 | デフォルト | 説明 |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` または `"vertical"` |
| `thickness` | `number` | `1.0` | 線の太さ |
| `spacing` | `number` | `5.0` | 区切り線周囲の余白 |
| `color` | `string` | 薄いグレー | 区切り線の色 |

---

## 3. 組み込み `RenderContext` キー

### `Status` ウィジェット

- `host.name`（テキスト）
- `fps`
- `gpu.util`, `gpu.clock`, `gpu.temp`, `gpu.power`
- `cpu.util`, `cpu.clock`, `cpu.temp`, `cpu.power`
- `ram.util`, `disk.util`
- `disk.read`, `disk.write`
- `net.up`, `net.down`

### `Traffic` ウィジェット

- `session.duration`, `session.total`, `session.up`, `session.down`
- `net.up`, `net.down`
- `ratio.up`, `ratio.down`

### `Disk` ウィジェット

- `host.name`（テキスト）
- `session.duration`, `session.total`, `session.read`, `session.write`
- `disk.read`, `disk.write`, `disk.util`
- `ratio.read`, `ratio.write`

---

## 4. 設定例（ミニ CPU / RAM / スパークライン）

```json
{
  "Layout": {
    "type": "container",
    "layout": "vertical",
    "spacing": 6,
    "padding": [10, 8, 10, 8],
    "bgColor": "#CC121620",
    "borderColor": "#40526B90",
    "borderRadius": 8,
    "applyWidgetOpacity": true,
    "children": [
      {
        "type": "container",
        "layout": "horizontal",
        "spacing": 12,
        "children": [
          { "type": "text", "text": "CPU", "fontSize": 8.5, "fontColor": "#94A3B8" },
          { "type": "text", "bind": "cpu.util", "fontSize": 9.5, "bold": true, "fontColor": "#F8FAFC" },
          { "type": "divider", "orientation": "vertical" },
          { "type": "text", "text": "RAM", "fontSize": 8.5, "fontColor": "#94A3B8" },
          { "type": "text", "bind": "ram.util", "fontSize": 9.5, "bold": true, "fontColor": "#F8FAFC" }
        ]
      },
      {
        "type": "line",
        "bind": "cpu.util",
        "width": 160,
        "height": 28,
        "historySize": 40,
        "lineColor": "#38BDF8",
        "fillColor": "#3338BDF8"
      }
    ]
  }
}
```
