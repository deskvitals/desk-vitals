# 声明式图元 Layout 规范

无论是终端用户还是插件开发者，都可以通过在组件配置 JSON 中编写 `"Layout": { ... }` 声明式图元树，在不编写或修改 C++ 绘制代码的情况下完全自定义组件界面样式。

当组件配置中包含有效的 `"Layout"` 且插件内调用了：

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

渲染引擎即接管测量（`Measure`）与绘制（`Render`），并结合 `RenderContext` 自动绑定实时遥测数据与场景过滤。

---

## 1. 通用图元属性（所有图元共用）

| 字段 | 类型 | 默认值 | 说明 |
| :--- | :--- | :--- | :--- |
| `type` | `string` | 必填 | 图元类型：`"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | 相对定位偏移量 |
| `width`, `height` | `number` | `-1`（自适应） | 指定宽高（单位按 `ScaleFactor` 与 DPI 缩放） |
| `margin` | `number \| [L,T,R,B]` | `0` | 四周外边距（也支持 `marginLeft` / `marginTop` / `marginRight` / `marginBottom`） |
| `visible` | `boolean` | `true` | 是否显示 |
| `displayMode` | `string` | `"always"` | 场景条件显示：如 `"always"`，或匹配 `"desktop"` / `"focus"` / `"fullscreen"` / `"gaming"` |

颜色字符串格式支持 6 位十六进制 `#RRGGBB` 或带透明度的 8 位 `#AARRGGBB`。

---

## 2. 五类图元详解

### `container`（容器）

用于组合子图元、排版方向及卡片外框背景：

| 字段 | 类型 | 默认值 | 说明 |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | 排列方向：`"vertical"`（纵向流）、`"horizontal"`（横向流）或其它值（如 `"absolute"`，按子元素 `x` / `y` 定位） |
| `spacing` | `number` | `6.0` | 子图元间距 |
| `padding` | `number \| [L,T,R,B]` | `0` | 内边距（同样支持 `paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom`） |
| `bgColor` | `string` | 透明 | 背景填充色 |
| `borderColor` | `string` | 透明 | 边框颜色 |
| `borderWidth` | `number` | `1.0` | 边框线宽 |
| `borderRadius` | `number` | `6.0` | 圆角半径 |
| `applyWidgetOpacity` | `boolean` | `false` | 是否乘算组件全局 `OpacityMode` 透明度 |
| `backgroundImage` | `string` | `""` | 容器背景图片路径 |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | 图片不透明度（`0.0 ~ 1.0`） |
| `children` | `array` | `[]` | 子图元对象数组 |

### `text`（文本与单位）

| 字段 | 类型 | 默认值 | 说明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 绑定的 `RenderContext` 指标 Key（留空则显示静态 `text`） |
| `text` | `string` | `""` | 静态文本 |
| `fallbackText` | `string` | `"-"` | 指标无数据或无效时的占位符 |
| `fontFamily` | `string` | `"Segoe UI"` | 字体族名称 |
| `fontSize` | `number` | `9.5` | 基础字号（pt） |
| `bold` | `boolean` | `false` | 是否加粗 |
| `fontColor` / `color` | `string` | 默认白色 | 主文本颜色 |
| `align` | `string` | `"left"` | 对齐方式（`"left"` / `"center"` / `"right"`） |
| `unit` | `string` | 自动读取指标单位 | 覆盖或自定义后缀单位 |
| `unitScale` | `number` | `0.78` | 单位相对主文本的字号缩放比例 |
| `unitColor` | `string` | 跟随主文本淡化 | 单位颜色 |
| `unitGap` | `number` | `3.0` | 主数值与单位之间距 |
| `unitPosition` | `string` | `"bottom"` | 单位对齐位置 |

### `bar`（进度条 / 双比例条）

| 字段 | 类型 | 默认值 | 说明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 主进度指标 Key |
| `bindSecondary` | `string` | `""` | 可选第二段进度指标 Key（用于对比条，如上传/下载比例） |
| `max` | `number` | `100.0` | 满刻度值 |
| `autoRange` | `boolean` | `false` | 是否自动归一化范围 |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | 主填充色 / 第二填充色 / 轨道底色 |
| `borderRadius` | `number` | `3.0` | 圆角半径 |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` 或 `"vertical"` |

### `line`（历史趋势折线图）

| 字段 | 类型 | 默认值 | 说明 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 指标 Key（组件每次更新自动追加历史采样点） |
| `historySize` | `integer` | `60` | 最多保留的历史点数（最小 `2`） |
| `min` / `max` | `number` | `0.0` / `100.0` | 纵轴固定上下界 |
| `autoRange` | `boolean` | `true` | 是否按窗口内极值自动缩放纵轴 |
| `lineWidth` | `number` | `1.6` | 折线宽度 |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | 线条颜色 / 下方填充面积色 / 背景底色 |
| `borderRadius` | `number` | `4.0` | 容器圆角 |

### `divider`（分割线）

| 字段 | 类型 | 默认值 | 说明 |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` 或 `"vertical"` |
| `thickness` | `number` | `1.0` | 线宽 |
| `spacing` | `number` | `5.0` | 两侧留白距离 |
| `color` | `string` | 默认微弱分割灰 | 线条颜色 |

---

## 3. 内置组件已注入的 `RenderContext` 指标 Key

### `Status`（状态组件）

- `host.name`（文本）
- `fps`
- `gpu.util`、`gpu.clock`、`gpu.temp`、`gpu.power`
- `cpu.util`、`cpu.clock`、`cpu.temp`、`cpu.power`
- `ram.util`、`disk.util`
- `disk.read`、`disk.write`
- `net.up`、`net.down`

### `Traffic`（流量组件）

- `session.duration`、`session.total`、`session.up`、`session.down`
- `net.up`、`net.down`
- `ratio.up`、`ratio.down`

### `Disk`（磁盘组件）

- `host.name`（文本）
- `session.duration`、`session.total`、`session.read`、`session.write`
- `disk.read`、`disk.write`、`disk.util`
- `ratio.read`、`ratio.write`

---

## 4. 配置示例（迷你 CPU/内存/走势条）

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
