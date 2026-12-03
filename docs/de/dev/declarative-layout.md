# Spezifikation für deklarative Layouts

Sowohl Endanwender als auch Plugin-Entwickler können das Erscheinungsbild eines Widgets vollständig in JSON über `"Layout": { ... }` überschreiben, ohne C++-Zeichencode schreiben oder neu kompilieren zu müssen.

Wenn in der Widget-Konfiguration ein gültiges `"Layout"`-Objekt vorhanden ist und das Plugin Folgendes aufruft:

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

misst, ordnet und zeichnet die Rendering-Engine den Primitivbaum automatisch und bindet dabei Live-Telemetriewerte aus `RenderContext`.

---

## 1. Gemeinsame Primitiv-Eigenschaften

| Feld | Typ | Standard | Beschreibung |
| :--- | :--- | :--- | :--- |
| `type` | `string` | Erforderlich | `"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | Relativer Versatz |
| `width`, `height` | `number` | `-1` (auto) | Explizite Abmessungen (skaliert mit `ScaleFactor` und Monitor-DPI) |
| `margin` | `number \| [L,T,R,B]` | `0` | Außenabstand (`marginLeft` / `marginTop` / `marginRight` / `marginBottom` ebenfalls unterstützt) |
| `visible` | `boolean` | `true` | Sichtbarkeit des Primitivs umschalten |
| `displayMode` | `string` | `"always"` | Szenen-Sichtbarkeitsfilter: `"always"`, `"desktop"`, `"focus"`, `"fullscreen"` oder `"gaming"` |

Farbzeichenketten unterstützen 6-stellige `#RRGGBB`- oder 8-stellige `#AARRGGBB`-Hexadezimalformate.

---

## 2. Primitiv-Typen

### `container`

Gruppiert untergeordnete Primitive, steuert die Flussrichtung und zeichnet Kartenhintergründe:

| Feld | Typ | Standard | Beschreibung |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | `"vertical"`, `"horizontal"` oder absolute Positionierung (`x`/`y`) |
| `spacing` | `number` | `6.0` | Abstand zwischen untergeordneten Elementen |
| `padding` | `number \| [L,T,R,B]` | `0` | Innenabstand (`paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom` ebenfalls unterstützt) |
| `bgColor` | `string` | Transparent | Hintergrund-Füllfarbe |
| `borderColor` | `string` | Transparent | Rahmenfarbe |
| `borderWidth` | `number` | `1.0` | Rahmenbreite |
| `borderRadius` | `number` | `6.0` | Eckenradius |
| `applyWidgetOpacity` | `boolean` | `false` | Mit dem globalen Widget-`OpacityMode` multiplizieren |
| `backgroundImage` | `string` | `""` | Pfad zum Hintergrundbild |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | Bilddeckkraft (`0.0 ~ 1.0`) |
| `children` | `array` | `[]` | Array untergeordneter Primitive |

### `text`

| Feld | Typ | Standard | Beschreibung |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Gebundener `RenderContext`-Metrikschlüssel (rendert statisches `text`, falls leer) |
| `text` | `string` | `""` | Statische Zeichenkette |
| `fallbackText` | `string` | `"-"` | Platzhalter, wenn Metrik fehlt/nicht verfügbar ist |
| `fontFamily` | `string` | `"Segoe UI"` | Name der Schriftfamilie |
| `fontSize` | `number` | `9.5` | Basisschriftgröße in pt |
| `bold` | `boolean` | `false` | Fettdruck umschalten |
| `fontColor` / `color` | `string` | Weiß | Textfarbe |
| `align` | `string` | `"left"` | `"left"` / `"center"` / `"right"` |
| `unit` | `string` | Auto | Suffix der Metrikeinheit überschreiben |
| `unitScale` | `number` | `0.78` | Schriftgrößenfaktor der Einheit relativ zu `fontSize` |
| `unitColor` | `string` | Gedämpfte Primärfarbe | Textfarbe der Einheit |
| `unitGap` | `number` | `3.0` | Abstand zwischen Wert und Einheit |
| `unitPosition` | `string` | `"bottom"` | Vertikale Ausrichtung der Einheit |

### `bar` (Fortschritts- / Doppelverhältnis-Balken)

| Feld | Typ | Standard | Beschreibung |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Primärer Metrikschlüssel |
| `bindSecondary` | `string` | `""` | Optionaler sekundärer Metrikschlüssel (für Upload-/Download-Verhältnisbalken) |
| `max` | `number` | `100.0` | Vollausschlag-Maximalwert |
| `autoRange` | `boolean` | `false` | Bereich automatisch normalisieren |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | Primärfüllung / Sekundärfüllung / Spurhintergrund |
| `borderRadius` | `number` | `3.0` | Eckenradius |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` oder `"vertical"` |

### `line` (Sparkline / Verlaufsdiagramm)

| Feld | Typ | Standard | Beschreibung |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Metrikschlüssel (fügt bei jeder Frame-Aktualisierung automatisch Verlaufspunkte hinzu) |
| `historySize` | `integer` | `60` | Maximale Anzahl an Verlaufsstichproben (Minimum `2`) |
| `min` / `max` | `number` | `0.0` / `100.0` | Feste Grenzen der Y-Achse |
| `autoRange` | `boolean` | `true` | Y-Achse automatisch auf sichtbares Minimum/Maximum skalieren |
| `lineWidth` | `number` | `1.6` | Linienstärke |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | Linienfarbe / Flächenfüllung / Hintergrund |
| `borderRadius` | `number` | `4.0` | Eckenradius |

### `divider`

| Feld | Typ | Standard | Beschreibung |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` oder `"vertical"` |
| `thickness` | `number` | `1.0` | Linienstärke |
| `spacing` | `number` | `5.0` | Abstand um die Trennlinie |
| `color` | `string` | Dezentes Grau | Linienfarbe der Trennlinie |

---

## 3. Integrierte `RenderContext`-Schlüssel

### `Status`-Widget

- `host.name` (Text)
- `fps`
- `gpu.util`, `gpu.clock`, `gpu.temp`, `gpu.power`
- `cpu.util`, `cpu.clock`, `cpu.temp`, `cpu.power`
- `ram.util`, `disk.util`
- `disk.read`, `disk.write`
- `net.up`, `net.down`

### `Traffic`-Widget

- `session.duration`, `session.total`, `session.up`, `session.down`
- `net.up`, `net.down`
- `ratio.up`, `ratio.down`

### `Disk`-Widget

- `host.name` (Text)
- `session.duration`, `session.total`, `session.read`, `session.write`
- `disk.read`, `disk.write`, `disk.util`
- `ratio.read`, `ratio.write`

---

## 4. Beispielkonfiguration (Mini-CPU / RAM / Sparkline)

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
