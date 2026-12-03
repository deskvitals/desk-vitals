# Обзор архитектуры и SDK

DeskMonitor использует слабосвязанную архитектуру **«Микро-хост + общий WidgetSdk + динамический плагин DLL»**, благодаря которой сторонние виджеты рабочего стола можно собирать, распространять и обновлять независимо, без пересборки основного приложения-хоста.

---

## 1. Уровни модулей

| Модуль | Артефакт | Обязанности |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + публичные `include/` и `lib/` | Экспортирует базовые классы виджетов (`BaseWidget`), хост окон (`FloatingWindowHost`), рендереры GDI+/DComp (`LayeredCanvas`/`RenderHelper`), декларативные JSON-примитивы (`Primitives`), дерево меню (`MenuTree`/`MenuBuilder`), локализацию (`I18n`) и контракты наборов данных (`IDatasetManager`/`DatasetSnapshot`) |
| **Хост DeskMonitor** | `DeskMonitor.exe` | Контроль единственного экземпляра, контроллер трея, обнаружение плагинов (`WidgetLoader`), оркестрация телеметрии (`TelemetryEngine`/`DatasetManager`) и обнаружение полноэкранного режима (`ScreenDetector`) |
| **Плагин виджета** | `widgets/<Id>/<Entry>.dll` | Автономная DLL на C++20, реализующая пользовательскую отрисовку, подменю и подписки на наборы данных по требованию |

---

## 2. Соглашение о каталогах плагинов

При запуске `WidgetLoader` сканирует `widgets/<WidgetId>/` рядом с `DeskMonitor.exe`. В папке каждого плагина должны находиться как минимум `widget.json` и входная DLL:

```text
widgets/
└── MyWidget/
    ├── widget.json              # Обязательно: манифест плагина (id / entry / multiple и т.д.)
    ├── MyWidget.dll             # Обязательно: скомпилированная DLL плагина
    ├── config.json              # Необязательно: заводская конфигурация по умолчанию
    ├── lang/                    # Необязательно: переводы виджета (<code>.json)
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # Необязательно: JSON-схемы конфигурации виджета
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### Поля манифеста `widget.json`

```json
{
  "id": "MyWidget",
  "name": "My Custom Widget",
  "version": "1.0.0",
  "author": "Your Name",
  "entry": "MyWidget.dll",
  "enabled": true,
  "multiple": false,
  "description": "Short plugin description"
}
```

- `id`: уникальный идентификатор плагина, также используемый как пространство имён переводов (`I18n::T("<WidgetId>", key)`) и префикс имени файла пользовательской конфигурации.
- `entry`: имя файла DLL плагина.
- `enabled`: определяет, загружает ли хост данный плагин.
- `multiple`:
  - `false` (одиночный экземпляр): конфигурация сохраняется в `%APPDATA%\DeskMonitor\widgets\<WidgetId>.json`; экспорт через `DECLARE_WIDGET_PLUGIN`.
  - `true` (множество экземпляров): поддерживает создание и удаление экземпляров через меню в трее; конфигурация сохраняется в `widgets\<WidgetId>_<InstanceId>.json`; экспорт через `DECLARE_MULTI_WIDGET_PLUGIN`.

---

## 3. Контракт C-ABI (`WIDGET_API_VERSION = 105`)

Плагины экспортируют точки входа C-ABI с помощью макросов `IWidgetHost.h` для проверки бинарной совместимости и безопасного завершения работы:

- `uint32_t GetWidgetApiVersion()`: текущее значение `105`. Проверяется в `WidgetLoader` перед созданием экземпляра.
- `IWidget* CreateWidget(IWidgetHost* host)`: создаёт одноэкземплярный виджет.
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`: создаёт многоэкземплярный виджет с назначенным хостом `instanceId` (например, `"1"`, `"2"`).
- `void DestroyWidget(IWidget* widget)`: уничтожает виджет, при этом удержание ссылки на модуль (`GetModuleHandleExW`) предотвращает преждевременную выгрузку.

---

## 4. Жизненный цикл виджета

1. **Конструирование**: сохраняйте только `host` и `instanceId`; не создавайте окна Win32 и не вызывайте виртуальные методы в конструкторе.
2. **Двухфазная инициализация `Initialize(const WidgetMetadata& meta)`**:
   - `BaseWidget` загружает `config.json` по умолчанию, накладывает пользовательскую конфигурацию, вычисляет безопасные начальные координаты, создаёт многослойное окно / окно DComp, вызывает `OnInitialized()`, `SyncDatasetSubscriptions()` и выполняет первую отрисовку `Redraw()`.
3. **Время выполнения**:
   - Хост вызывает `OnDatasetUpdated(const std::string& datasetId)` в потоке UI при обновлении подписанных наборов данных.
   - `OnHostStateChanged()` срабатывает при изменении языка, глобальных единиц измерения или состава наборов данных.
   - Выбор пункта **Обновить (Refresh)** перезагружает JSON-конфигурацию и вызывает `OnRefresh()`.
4. **Завершение**: отменяет все подписки на поля наборов данных, уничтожает окно и корректно освобождает поверхности GDI+/DComp.
