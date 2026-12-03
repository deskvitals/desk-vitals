# Спецификация декларативного макета

И конечные пользователи, и разработчики плагинов могут полностью переопределить внешний вид виджета в JSON с помощью блока `"Layout": { ... }`, не написав и не перекомпилировав ни строчки кода отрисовки на C++.

Когда в конфигурации виджета присутствует корректный объект `"Layout"`, а плагин вызывает:

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

движок рендеринга автоматически измеряет, размещает и отрисовывает дерево примитивов, привязывая актуальные значения телеметрии из `RenderContext`.

---

## 1. Общие свойства примитивов

| Поле | Тип | По умолчанию | Описание |
| :--- | :--- | :--- | :--- |
| `type` | `string` | Обязательно | `"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | Относительное смещение |
| `width`, `height` | `number` | `-1` (авто) | Явные размеры (масштабируются с учётом `ScaleFactor` и DPI монитора) |
| `margin` | `number \| [L,T,R,B]` | `0` | Внешний отступ (также поддерживаются `marginLeft` / `marginTop` / `marginRight` / `marginBottom`) |
| `visible` | `boolean` | `true` | Переключатель видимости примитива |
| `displayMode` | `string` | `"always"` | Фильтр видимости по сцене: `"always"`, `"desktop"`, `"focus"`, `"fullscreen"` или `"gaming"` |

Строки цвета поддерживают 6-значный `#RRGGBB` или 8-значный `#AARRGGBB` шестнадцатеричный формат.

---

## 2. Типы примитивов

### `container`

Группирует дочерние примитивы, управляет направлением потока и рисует фон карточки:

| Поле | Тип | По умолчанию | Описание |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | `"vertical"`, `"horizontal"` или абсолютное позиционирование (`x`/`y`) |
| `spacing` | `number` | `6.0` | Промежуток между дочерними элементами |
| `padding` | `number \| [L,T,R,B]` | `0` | Внутренний отступ (также поддерживаются `paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom`) |
| `bgColor` | `string` | Прозрачный | Цвет заливки фона |
| `borderColor` | `string` | Прозрачный | Цвет обводки границы |
| `borderWidth` | `number` | `1.0` | Толщина границы |
| `borderRadius` | `number` | `6.0` | Радиус скругления углов |
| `applyWidgetOpacity` | `boolean` | `false` | Умножать на глобальный параметр виджета `OpacityMode` |
| `backgroundImage` | `string` | `""` | Путь к фоновому изображению |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | Прозрачность изображения (`0.0 ~ 1.0`) |
| `children` | `array` | `[]` | Массив дочерних примитивов |

### `text`

| Поле | Тип | По умолчанию | Описание |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Привязанный ключ метрики `RenderContext` (если пусто — рисует статический `text`) |
| `text` | `string` | `""` | Статическая строка |
| `fallbackText` | `string` | `"-"` | Заполнитель, когда метрика отсутствует или недоступна |
| `fontFamily` | `string` | `"Segoe UI"` | Название семейства шрифта |
| `fontSize` | `number` | `9.5` | Базовый размер шрифта в pt |
| `bold` | `boolean` | `false` | Полужирное начертание |
| `fontColor` / `color` | `string` | Белый | Цвет текста |
| `align` | `string` | `"left"` | `"left"` / `"center"` / `"right"` |
| `unit` | `string` | Авто | Переопределение суффикса единицы измерения |
| `unitScale` | `number` | `0.78` | Масштаб шрифта единицы относительно `fontSize` |
| `unitColor` | `string` | Приглушённый основной | Цвет текста единицы измерения |
| `unitGap` | `number` | `3.0` | Расстояние между значением и единицей |
| `unitPosition` | `string` | `"bottom"` | Вертикальное выравнивание единицы измерения |

### `bar` (Шкала прогресса / Двойная шкала соотношения)

| Поле | Тип | По умолчанию | Описание |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Основной ключ метрики |
| `bindSecondary` | `string` | `""` | Необязательный вторичный ключ метрики (для шкал соотношения отдачи/загрузки) |
| `max` | `number` | `100.0` | Значение полной шкалы |
| `autoRange` | `boolean` | `false` | Автоматически нормализовать диапазон |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | Основная заливка / вторичная заливка / фон дорожки |
| `borderRadius` | `number` | `3.0` | Радиус скругления углов |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` или `"vertical"` |

### `line` (Спарклайн / График истории)

| Поле | Тип | По умолчанию | Описание |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | Ключ метрики (автоматически добавляет точки истории при каждом обновлении кадра) |
| `historySize` | `integer` | `60` | Максимум точек истории (минимум `2`) |
| `min` / `max` | `number` | `0.0` / `100.0` | Фиксированные границы оси Y |
| `autoRange` | `boolean` | `true` | Автоматически масштабировать ось Y по видимым min/max |
| `lineWidth` | `number` | `1.6` | Толщина линии |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | Цвет линии / заливка области / фон |
| `borderRadius` | `number` | `4.0` | Радиус скругления углов |

### `divider`

| Поле | Тип | По умолчанию | Описание |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` или `"vertical"` |
| `thickness` | `number` | `1.0` | Толщина линии |
| `spacing` | `number` | `5.0` | Отступ вокруг разделителя |
| `color` | `string` | Тонкий серый | Цвет линии разделителя |

---

## 3. Встроенные ключи `RenderContext`

### Виджет `Status`

- `host.name` (текст)
- `fps`
- `gpu.util`, `gpu.clock`, `gpu.temp`, `gpu.power`
- `cpu.util`, `cpu.clock`, `cpu.temp`, `cpu.power`
- `ram.util`, `disk.util`
- `disk.read`, `disk.write`
- `net.up`, `net.down`

### Виджет `Traffic`

- `session.duration`, `session.total`, `session.up`, `session.down`
- `net.up`, `net.down`
- `ratio.up`, `ratio.down`

### Виджет `Disk`

- `host.name` (текст)
- `session.duration`, `session.total`, `session.read`, `session.write`
- `disk.read`, `disk.write`, `disk.util`
- `ratio.read`, `ratio.write`

---

## 4. Пример конфигурации (мини-блок CPU / RAM / спарклайн)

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
