# Especificação de layout declarativo

Tanto usuários finais quanto desenvolvedores de plugins podem substituir completamente a aparência de um widget em JSON usando `"Layout": { ... }`, sem escrever ou recompilar código de desenho em C++.

Quando um objeto `"Layout"` válido está presente na configuração do widget e o plugin chama:

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

o mecanismo de renderização mede, posiciona e pinta automaticamente a árvore de primitivas enquanto vincula os valores de telemetria ao vivo do `RenderContext`.

---

## 1. Propriedades comuns das primitivas

| Campo | Tipo | Padrão | Descrição |
| :--- | :--- | :--- | :--- |
| `type` | `string` | Obrigatório | `"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | Deslocamento relativo |
| `width`, `height` | `number` | `-1` (auto) | Dimensões explícitas (escaladas por `ScaleFactor` e DPI do monitor) |
| `margin` | `number \| [L,T,R,B]` | `0` | Margem externa (`marginLeft` / `marginTop` / `marginRight` / `marginBottom` também suportados) |
| `visible` | `boolean` | `true` | Alterna a visibilidade da primitiva |
| `displayMode` | `string` | `"always"` | Filtro de visibilidade por cena: `"always"`, `"desktop"`, `"focus"`, `"fullscreen"` ou `"gaming"` |

Strings de cor aceitam formatos hexadecimais de 6 dígitos `#RRGGBB` ou de 8 dígitos `#AARRGGBB`.

---

## 2. Tipos de primitivas

### `container`

Agrupa primitivas filhas, controla a direção do fluxo e pinta fundos de cartão:

| Campo | Tipo | Padrão | Descrição |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | `"vertical"`, `"horizontal"` ou posicionamento absoluto (`x`/`y`) |
| `spacing` | `number` | `6.0` | Espaçamento entre filhos |
| `padding` | `number \| [L,T,R,B]` | `0` | Preenchimento interno (`paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom` também suportados) |
| `bgColor` | `string` | Transparente | Cor de preenchimento do fundo |
| `borderColor` | `string` | Transparente | Cor do contorno da borda |
| `borderWidth` | `number` | `1.0` | Largura da borda |
| `borderRadius` | `number` | `6.0` | Raio dos cantos |
| `applyWidgetOpacity` | `boolean` | `false` | Multiplicar pelo `OpacityMode` global do widget |
| `backgroundImage` | `string` | `""` | Caminho da imagem de fundo |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | Opacidade da imagem (`0.0 ~ 1.0`) |
| `children` | `array` | `[]` | Array de primitivas filhas |

### `text`

| Campo | Tipo | Padrão | Descrição |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Chave de métrica vinculada de `RenderContext` (renderiza `text` estático se vazio) |
| `text` | `string` | `""` | String estática |
| `fallbackText` | `string` | `"-"` | Texto substituto quando a métrica está ausente/indisponível |
| `fontFamily` | `string` | `"Segoe UI"` | Nome da família da fonte |
| `fontSize` | `number` | `9.5` | Tamanho base da fonte em pt |
| `bold` | `boolean` | `false` | Alternador de estilo negrito |
| `fontColor` / `color` | `string` | Branco | Cor do texto |
| `align` | `string` | `"left"` | `"left"` / `"center"` / `"right"` |
| `unit` | `string` | Auto | Substitui o sufixo de unidade da métrica |
| `unitScale` | `number` | `0.78` | Escala da fonte da unidade em relação a `fontSize` |
| `unitColor` | `string` | Primário suave | Cor do texto da unidade |
| `unitGap` | `number` | `3.0` | Espaçamento entre valor e unidade |
| `unitPosition` | `string` | `"bottom"` | Alinhamento vertical da unidade |

### `bar` (barra de progresso / proporção dupla)

| Campo | Tipo | Padrão | Descrição |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Chave da métrica primária |
| `bindSecondary` | `string` | `""` | Chave opcional da métrica secundária (para barras de proporção upload/download) |
| `max` | `number` | `100.0` | Máximo de escala completa |
| `autoRange` | `boolean` | `false` | Normaliza o intervalo automaticamente |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | Preenchimento primário / preenchimento secundário / fundo da trilha |
| `borderRadius` | `number` | `3.0` | Raio dos cantos |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` ou `"vertical"` |

### `line` (sparkline / gráfico de histórico)

| Campo | Tipo | Padrão | Descrição |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Chave de métrica (adiciona pontos de histórico automaticamente a cada atualização de quadro) |
| `historySize` | `integer` | `60` | Máximo de amostras de histórico (mínimo `2`) |
| `min` / `max` | `number` | `0.0` / `100.0` | Limites fixos do eixo Y |
| `autoRange` | `boolean` | `true` | Ajusta automaticamente o eixo Y ao mínimo/máximo visível |
| `lineWidth` | `number` | `1.6` | Largura do traço |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | Cor da linha / preenchimento de área / fundo |
| `borderRadius` | `number` | `4.0` | Raio dos cantos |

### `divider`

| Campo | Tipo | Padrão | Descrição |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` ou `"vertical"` |
| `thickness` | `number` | `1.0` | Espessura da linha |
| `spacing` | `number` | `5.0` | Margem ao redor do divisor |
| `color` | `string` | Cinza sutil | Cor do traço do divisor |

---

## 3. Chaves integradas de `RenderContext`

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

## 4. Exemplo de configuração (Mini CPU / RAM / Sparkline)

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
