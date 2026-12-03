# Declarative Layout Specification

Both end users and plugin developers can override a widget's appearance completely in JSON using `"Layout": { ... }` without writing or recompiling C++ drawing code.

When a valid `"Layout"` object is present in widget config and the plugin calls:

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

the rendering engine automatically measures, lays out, and paints the primitive tree while binding live telemetry values from `RenderContext`.

---

## 1. Common Primitive Properties

| Field | Type | Default | Description |
| :--- | :--- | :--- | :--- |
| `type` | `string` | Required | `"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | Relative offset |
| `width`, `height` | `number` | `-1` (auto) | Explicit dimensions (scaled by `ScaleFactor` and monitor DPI) |
| `margin` | `number \| [L,T,R,B]` | `0` | Outer margin (`marginLeft` / `marginTop` / `marginRight` / `marginBottom` also supported) |
| `visible` | `boolean` | `true` | Toggle primitive visibility |
| `displayMode` | `string` | `"always"` | Scene visibility filter: `"always"`, `"desktop"`, `"focus"`, `"fullscreen"`, or `"gaming"` |

Color strings support 6-digit `#RRGGBB` or 8-digit `#AARRGGBB` hex formats.

---

## 2. Primitive Types

### `container`

Groups child primitives, controls flow direction, and paints card backgrounds:

| Field | Type | Default | Description |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | `"vertical"`, `"horizontal"`, or absolute (`x`/`y`) positioning |
| `spacing` | `number` | `6.0` | Gap between children |
| `padding` | `number \| [L,T,R,B]` | `0` | Inner padding (`paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom` also supported) |
| `bgColor` | `string` | Transparent | Background fill color |
| `borderColor` | `string` | Transparent | Border stroke color |
| `borderWidth` | `number` | `1.0` | Border width |
| `borderRadius` | `number` | `6.0` | Corner radius |
| `applyWidgetOpacity` | `boolean` | `false` | Multiply with global widget `OpacityMode` |
| `backgroundImage` | `string` | `""` | Background image path |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | Image opacity (`0.0 ~ 1.0`) |
| `children` | `array` | `[]` | Array of child primitives |

### `text`

| Field | Type | Default | Description |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Bound `RenderContext` metric key (renders static `text` if empty) |
| `text` | `string` | `""` | Static string |
| `fallbackText` | `string` | `"-"` | Placeholder when metric is missing/unavailable |
| `fontFamily` | `string` | `"Segoe UI"` | Font family name |
| `fontSize` | `number` | `9.5` | Base font size in pt |
| `bold` | `boolean` | `false` | Bold style toggle |
| `fontColor` / `color` | `string` | White | Text color |
| `align` | `string` | `"left"` | `"left"` / `"center"` / `"right"` |
| `unit` | `string` | Auto | Override metric unit suffix |
| `unitScale` | `number` | `0.78` | Unit font scale relative to `fontSize` |
| `unitColor` | `string` | Muted primary | Unit text color |
| `unitGap` | `number` | `3.0` | Spacing between value and unit |
| `unitPosition` | `string` | `"bottom"` | Unit vertical alignment |

### `bar` (Progress / Dual-Ratio Bar)

| Field | Type | Default | Description |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Primary metric key |
| `bindSecondary` | `string` | `""` | Optional secondary metric key (for upload/download ratio bars) |
| `max` | `number` | `100.0` | Full-scale maximum |
| `autoRange` | `boolean` | `false` | Automatically normalize range |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | Primary fill / secondary fill / track background |
| `borderRadius` | `number` | `3.0` | Corner radius |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` or `"vertical"` |

### `line` (Sparkline / History Graph)

| Field | Type | Default | Description |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Metric key (automatically appends history points per frame update) |
| `historySize` | `integer` | `60` | Max history samples (minimum `2`) |
| `min` / `max` | `number` | `0.0` / `100.0` | Fixed Y-axis bounds |
| `autoRange` | `boolean` | `true` | Auto-scale Y-axis to visible min/max |
| `lineWidth` | `number` | `1.6` | Stroke width |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | Line color / area fill / background |
| `borderRadius` | `number` | `4.0` | Corner radius |

### `divider`

| Field | Type | Default | Description |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` or `"vertical"` |
| `thickness` | `number` | `1.0` | Line thickness |
| `spacing` | `number` | `5.0` | Margin around divider |
| `color` | `string` | Subtle grey | Divider stroke color |

---

## 3. Built-in `RenderContext` Keys

### `Status` Widget

- `host.name` (text)
- `fps`
- `gpu.util`, `gpu.clock`, `gpu.temp`, `gpu.power`
- `cpu.util`, `cpu.clock`, `cpu.temp`, `cpu.power`
- `ram.util`, `disk.util`
- `disk.read`, `disk.write`
- `net.up`, `net.down`

### `Traffic` Widget

- `session.duration`, `session.total`, `session.up`, `session.down`
- `net.up`, `net.down`
- `ratio.up`, `ratio.down`

### `Disk` Widget

- `host.name` (text)
- `session.duration`, `session.total`, `session.read`, `session.write`
- `disk.read`, `disk.write`, `disk.util`
- `ratio.read`, `ratio.write`

---

## 4. Example Configuration (Mini CPU / RAM / Sparkline)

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
