# 宣告式圖元 Layout 規範

終端使用者與外掛開發者皆可直接在 JSON 中使用 `"Layout": { ... }` 完整覆寫元件外觀，無須撰寫或重新編譯 C++ 繪圖程式碼。

當元件設定檔包含有效的 `"Layout"` 物件且外掛呼叫了：

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

繪圖引擎便會自動測量、排版並繪製圖元樹，同時從 `RenderContext` 繫結即時遙測數值。

---

## 1. 通用圖元屬性

| 欄位 | 型別 | 預設值 | 說明 |
| :--- | :--- | :--- | :--- |
| `type` | `string` | 必填 | `"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | 相對偏移量 |
| `width`, `height` | `number` | `-1`（自動） | 明確尺寸（會依 `ScaleFactor` 與顯示器 DPI 縮放） |
| `margin` | `number \| [L,T,R,B]` | `0` | 外邊距（亦支援 `marginLeft` / `marginTop` / `marginRight` / `marginBottom`） |
| `visible` | `boolean` | `true` | 切換圖元顯示狀態 |
| `displayMode` | `string` | `"always"` | 場景顯示條件篩選：`"always"`、`"desktop"`、`"focus"`、`"fullscreen"` 或 `"gaming"` |

色彩字串支援 6 位數 `#RRGGBB` 或 8 位數 `#AARRGGBB` 十六進位格式。

---

## 2. 圖元型別

### `container`

用於群組子圖元、控制排版流向與繪製卡片背景：

| 欄位 | 型別 | 預設值 | 說明 |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | `"vertical"`、`"horizontal"` 或絕對（`x`/`y`）定位 |
| `spacing` | `number` | `6.0` | 子元素間距 |
| `padding` | `number \| [L,T,R,B]` | `0` | 內邊距（亦支援 `paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom`） |
| `bgColor` | `string` | 透明 | 背景填充色 |
| `borderColor` | `string` | 透明 | 邊框描邊色 |
| `borderWidth` | `number` | `1.0` | 邊框寬度 |
| `borderRadius` | `number` | `6.0` | 圓角半徑 |
| `applyWidgetOpacity` | `boolean` | `false` | 是否乘上全域元件 `OpacityMode` |
| `backgroundImage` | `string` | `""` | 背景圖片路徑 |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | 圖片不透明度（`0.0 ~ 1.0`） |
| `children` | `array` | `[]` | 子圖元陣列 |

### `text`

| 欄位 | 型別 | 預設值 | 說明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 繫結的 `RenderContext` 指標 Key（留空則繪製靜態 `text`） |
| `text` | `string` | `""` | 靜態字串 |
| `fallbackText` | `string` | `"-"` | 指標缺失或無法使用時的預留佔位文字 |
| `fontFamily` | `string` | `"Segoe UI"` | 字型家族名稱 |
| `fontSize` | `number` | `9.5` | 基礎字級（pt） |
| `bold` | `boolean` | `false` | 粗體樣式開關 |
| `fontColor` / `color` | `string` | 白色 | 文字色彩 |
| `align` | `string` | `"left"` | `"left"` / `"center"` / `"right"` |
| `unit` | `string` | 自動 | 覆寫指標單位後綴 |
| `unitScale` | `number` | `0.78` | 單位相對於 `fontSize` 的字型縮放比例 |
| `unitColor` | `string` | 淡化主色 | 單位文字色彩 |
| `unitGap` | `number` | `3.0` | 數值與單位間的間距 |
| `unitPosition` | `string` | `"bottom"` | 單位垂直對齊位置 |

### `bar`（進度條 / 雙比例條）

| 欄位 | 型別 | 預設值 | 說明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 主指標 Key |
| `bindSecondary` | `string` | `""` | 選用的次要指標 Key（用於上傳/下載雙比例條） |
| `max` | `number` | `100.0` | 滿刻度最大值 |
| `autoRange` | `boolean` | `false` | 自動正規化範圍 |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | 主填充色 / 次要填充色 / 軌道底色 |
| `borderRadius` | `number` | `3.0` | 圓角半徑 |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` 或 `"vertical"` |

### `line`（迷你趨勢折線圖 / 歷史曲線圖）

| 欄位 | 型別 | 預設值 | 說明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 指標 Key（每次畫面更新時自動附加歷史取樣點） |
| `historySize` | `integer` | `60` | 最大歷史樣本數（最小值 `2`） |
| `min` / `max` | `number` | `0.0` / `100.0` | 固定 Y 軸邊界 |
| `autoRange` | `boolean` | `true` | 依可見最小/最大值自動縮放 Y 軸 |
| `lineWidth` | `number` | `1.6` | 線條描邊寬度 |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | 折線色彩 / 面積填充色 / 背景色 |
| `borderRadius` | `number` | `4.0` | 圓角半徑 |

### `divider`

| 欄位 | 型別 | 預設值 | 說明 |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` 或 `"vertical"` |
| `thickness` | `number` | `1.0` | 線條粗細 |
| `spacing` | `number` | `5.0` | 分隔線周圍邊距 |
| `color` | `string` | 淺灰色 | 分隔線描邊色彩 |

---

## 3. 內建 `RenderContext` Key

### `Status` 元件

- `host.name`（文字）
- `fps`
- `gpu.util`, `gpu.clock`, `gpu.temp`, `gpu.power`
- `cpu.util`, `cpu.clock`, `cpu.temp`, `cpu.power`
- `ram.util`, `disk.util`
- `disk.read`, `disk.write`
- `net.up`, `net.down`

### `Traffic` 元件

- `session.duration`, `session.total`, `session.up`, `session.down`
- `net.up`, `net.down`
- `ratio.up`, `ratio.down`

### `Disk` 元件

- `host.name`（文字）
- `session.duration`, `session.total`, `session.read`, `session.write`
- `disk.read`, `disk.write`, `disk.util`
- `ratio.read`, `ratio.write`

---

## 4. 設定範例（迷你 CPU / RAM / 趨勢折線圖）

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
