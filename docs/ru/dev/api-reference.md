# Справочник API WidgetSdk

В этом документе приведены наиболее часто используемые интерфейсы и правила SDK для разработки нативных C++-плагинов (полные определения см. в соответствующих заголовочных файлах в `include/`).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Всем плагинам рекомендуется наследоваться напрямую от `BaseWidget`.

### Основные хуки жизненного цикла и отрисовки (переопределение)

| Метод | Описание |
| :--- | :--- |
| `void Redraw() override` | **Обязателен**. Сначала вызовите `ShouldSkipRender()`, чтобы пропустить скрытое состояние, затем отправьте прозрачный многослойный кадр или поверхность DirectComposition через `BeginLayeredFrame()` -> отрисовка -> `CommitLayeredFrame()` |
| `void OnInitialized() override` | Вызывается после того, как `Initialize` завершит чтение конфигурации и создание окна |
| `void OnRefresh() override` | Вызывается после нажатия пользователем пункта «Обновить» в меню и повторного чтения JSON-конфигурации |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Вызывается хостом в главном потоке после обновления любого набора данных; виджет должен сначала проверить, интересует ли его данный `datasetId`, прежде чем перерисовываться |
| `void OnHostStateChanged() override` | Вызывается после изменения языка, глобальных единиц измерения либо добавления/удаления/изменения наборов данных |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Возвращает позицию и размер окна по умолчанию, когда в конфигурации не заданы явные координаты или привязки к краям |

### Сохранение конфигурации и подписки по требованию

| Метод | Описание |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Последовательно вызывается после чтения стандартного `config.json` и пользовательского JSON для загрузки собственных полей |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Вызывается при обратной записи файла через `SaveWidgetConfig()` для сохранения пользовательских полей |
| `std::string GetConfigSchemaName() const override` | Имя файла общей схемы, используемой как резервная при отсутствии локального каталога `schemas/` у плагина (по умолчанию `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Вызывается методом `SyncDatasetSubscriptions()` при включении/обновлении/изменении конфигурации виджета; здесь через `dm.UpdateSubscription(...)` передаётся требуемая битовая маска `MetricField` |

### Расширение меню, значки и локализация

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: с помощью `MenuBuilder` добавляет радиокнопки, флажки, подменю и обработчики в контекстное меню виджета и подменю трея без ручного управления идентификаторами команд Win32.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: при возврате `true` и отрисовке векторного значка `sizePx × sizePx` в верхнем уровне меню трея отображается фирменный значок виджета.
- **`std::wstring Tr(const std::string& key) const`**: автоматически формирует ключ `<WidgetId>.<key>` для поиска перевода в файле `lang/<code>.json` самого плагина.

### Вспомогательные методы отрисовки

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: автоматически синхронизирует плавное изменение размеров и открывает контекст рисования GDI+ с двойной буферизацией (с включённым сглаживанием текста ClearType).
- **`DrawWidgetBackground(...)`**: централизованно обрабатывает градиент фона, скруглённую рамку, прозрачность `OpacityMode` и `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: автоматически отправляет кадр в зависимости от `WS_CHILD` (слой обоев DComp) или `WS_POPUP` (`UpdateLayeredWindow`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Доступен через `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: перечисляет сводки по локальному и всем удалённым наборам данных (`id`, `type`, `displayName`, `configured`, `connected`, `active`, `intervalMs` и др.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: запрашивает метаданные указанного набора данных.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: читает последний снимок метрик только для чтения.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: объявляет объединение текущих подписанных полей; `fieldsMask == 0` эквивалентно отвязке от этого источника.
- `void ClearSubscriber(const std::string& subscriberKey)`: одним вызовом очищает подписки виджета на все источники.

---

## 3. `Monitor::DatasetSnapshot` и `MetricField` (`Datasets/DatasetSnapshot.h`)

### Битовая маска по требованию `MetricField`

```cpp
MetricField::None        // 0
MetricField::Cpu         // 1 << 0
MetricField::Ram         // 1 << 1
MetricField::Disk        // 1 << 2
MetricField::Net         // 1 << 3
MetricField::Gpu         // 1 << 4
MetricField::Fps         // 1 << 5
MetricField::ProcessNet  // 1 << 6
MetricField::DiskIo      // 1 << 7
MetricField::ProcessDisk // 1 << 8
MetricField::GpuPower    // 1 << 9 (отдельно от Gpu; для переключения на NVML по требованию без лишнего потребления памяти)
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### Сводка основных полей `DatasetSnapshot`

- **Состояние и поддерживаемые возможности**: `datasetId`, `configured`, `connected`, `hasData`, `supportedFields` (проверка через `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuTempUnavailableReason` (`CpuTempUnavailableReason`: `None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`), `cpuClockMhz`, `cpuPowerWatts`, `cpuPowerUnavailable`.
- **RAM / Диск**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `procDiskRequiresRoot`, `diskVolumes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUnavailable`, `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Сеть и трафик процессов**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Другие полезные утилиты

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): поддерживает `ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal` (обеспечивает стабильную нумерацию одноимённых виджетов), `NotifyWidgetStateChanged` и `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): предоставляет `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` и `CreateRoundedRectanglePath`.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): предоставляет `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (автоматически учитывают глобальные настройки Компактный / Стандартный / Скорость сети в битах) и `FormatTimeSpan`.
