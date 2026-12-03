# Especificación de diseño declarativo

Tanto los usuarios finales como los desarrolladores de plugins pueden sobrescribir por completo la apariencia de un widget en JSON usando `"Layout": { ... }` sin escribir ni recompilar código de dibujo en C++.

Cuando existe un objeto `"Layout"` válido en la configuración del widget y el plugin llama a:

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

el motor de renderizado mide, distribuye y pinta automáticamente el árbol de primitivas mientras enlaza los valores de telemetría en vivo desde `RenderContext`.

---

## 1. Propiedades comunes de primitivas

| Campo | Tipo | Predeterminado | Descripción |
| :--- | :--- | :--- | :--- |
| `type` | `string` | Obligatorio | `"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | Desplazamiento relativo |
| `width`, `height` | `number` | `-1` (auto) | Dimensiones explícitas (escaladas por `ScaleFactor` y el DPI del monitor) |
| `margin` | `number \| [L,T,R,B]` | `0` | Margen exterior (`marginLeft` / `marginTop` / `marginRight` / `marginBottom` también compatibles) |
| `visible` | `boolean` | `true` | Alterna la visibilidad de la primitiva |
| `displayMode` | `string` | `"always"` | Filtro de visibilidad por escena: `"always"`, `"desktop"`, `"focus"`, `"fullscreen"` o `"gaming"` |

Las cadenas de color admiten formatos hexadecimales de 6 dígitos `#RRGGBB` o de 8 dígitos `#AARRGGBB`.

---

## 2. Tipos de primitivas

### `container`

Agrupa primitivas hijas, controla la dirección del flujo y pinta los fondos de tarjeta:

| Campo | Tipo | Predeterminado | Descripción |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | `"vertical"`, `"horizontal"` o posicionamiento absoluto (`x`/`y`) |
| `spacing` | `number` | `6.0` | Separación entre hijos |
| `padding` | `number \| [L,T,R,B]` | `0` | Relleno interior (`paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom` también compatibles) |
| `bgColor` | `string` | Transparente | Color de relleno del fondo |
| `borderColor` | `string` | Transparente | Color de trazo del borde |
| `borderWidth` | `number` | `1.0` | Grosor del borde |
| `borderRadius` | `number` | `6.0` | Radio de las esquinas |
| `applyWidgetOpacity` | `boolean` | `false` | Multiplicar por el `OpacityMode` global del widget |
| `backgroundImage` | `string` | `""` | Ruta de la imagen de fondo |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | Opacidad de la imagen (`0.0 ~ 1.0`) |
| `children` | `array` | `[]` | Arreglo de primitivas hijas |

### `text`

| Campo | Tipo | Predeterminado | Descripción |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Clave de métrica enlazada de `RenderContext` (renderiza `text` estático si está vacía) |
| `text` | `string` | `""` | Cadena estática |
| `fallbackText` | `string` | `"-"` | Texto provisional cuando la métrica falta o no está disponible |
| `fontFamily` | `string` | `"Segoe UI"` | Nombre de la familia tipográfica |
| `fontSize` | `number` | `9.5` | Tamaño de fuente base en pt |
| `bold` | `boolean` | `false` | Interruptor de estilo en negrita |
| `fontColor` / `color` | `string` | Blanco | Color del texto |
| `align` | `string` | `"left"` | `"left"` / `"center"` / `"right"` |
| `unit` | `string` | Auto | Sobrescribe el sufijo de unidad de la métrica |
| `unitScale` | `number` | `0.78` | Escala de fuente de la unidad respecto a `fontSize` |
| `unitColor` | `string` | Primario atenuado | Color del texto de la unidad |
| `unitGap` | `number` | `3.0` | Espaciado entre el valor y la unidad |
| `unitPosition` | `string` | `"bottom"` | Alineación vertical de la unidad |

### `bar` (barra de progreso / proporción dual)

| Campo | Tipo | Predeterminado | Descripción |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Clave de métrica primaria |
| `bindSecondary` | `string` | `""` | Clave de métrica secundaria opcional (para barras de proporción subida/bajada) |
| `max` | `number` | `100.0` | Máximo de escala completa |
| `autoRange` | `boolean` | `false` | Normaliza automáticamente el rango |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | Relleno primario / relleno secundario / fondo de pista |
| `borderRadius` | `number` | `3.0` | Radio de las esquinas |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` o `"vertical"` |

### `line` (gráfico de chispa / historial)

| Campo | Tipo | Predeterminado | Descripción |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Clave de métrica (agrega puntos de historial automáticamente en cada actualización de fotograma) |
| `historySize` | `integer` | `60` | Máximo de muestras de historial (mínimo `2`) |
| `min` / `max` | `number` | `0.0` / `100.0` | Límites fijos del eje Y |
| `autoRange` | `boolean` | `true` | Autoajusta el eje Y al mínimo/máximo visible |
| `lineWidth` | `number` | `1.6` | Grosor del trazo |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | Color de línea / relleno de área / fondo |
| `borderRadius` | `number` | `4.0` | Radio de las esquinas |

### `divider`

| Campo | Tipo | Predeterminado | Descripción |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` o `"vertical"` |
| `thickness` | `number` | `1.0` | Grosor de la línea |
| `spacing` | `number` | `5.0` | Margen alrededor del divisor |
| `color` | `string` | Gris sutil | Color del trazo del divisor |

---

## 3. Claves integradas de `RenderContext`

### Widget `Status`

- `host.name` (texto)
- `fps`
- `gpu.util`, `gpu.clock`, `gpu.temp`, `gpu.power`
- `cpu.util`, `cpu.clock`, `cpu.temp`, `cpu.power`
- `ram.util`, `disk.util`
- `disk.read`, `disk.write`
- `net.up`, `net.down`

### Widget `Traffic`

- `session.duration`, `session.total`, `session.up`, `session.down`
- `net.up`, `net.down`
- `ratio.up`, `ratio.down`

### Widget `Disk`

- `host.name` (texto)
- `session.duration`, `session.total`, `session.read`, `session.write`
- `disk.read`, `disk.write`, `disk.util`
- `ratio.read`, `ratio.write`

---

## 4. Configuración de ejemplo (Mini CPU / RAM / gráfico de historial)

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
