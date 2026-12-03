# Справочник API WidgetSdk

Сводка основных интерфейсов и вспомогательных средств C++ для разработки нативных плагинов (полные определения см. в заголовочных файлах в каталоге `include/`).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Рекомендуемый базовый класс для всех нативных плагинов.

### Хуки жизненного цикла и отрисовки

| Метод | Описание |
| :--- | :--- |
| `void Redraw() override` | **Обязателен**. Проверьте `ShouldSkipRender()`, затем выполняйте отрисовку между `BeginLayeredFrame()` и `CommitLayeredFrame()` |
| `void OnInitialized() override` | Вызывается один раз после загрузки конфигурации и создания окна Win32/DComp |
| `void OnRefresh() override` | Вызывается, когда пользователь нажимает **Обновить (Refresh)** и JSON-конфигурация перезагружается |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Вызывается в главном потоке UI при обновлении любого набора данных; фильтруйте по целевому `datasetId` перед вызовом `Redraw()` |
| `void OnHostStateChanged() override` | Срабатывает при изменении глобального языка, стиля единиц измерения или доступных наборов данных |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Предоставляет запасные координаты и размер окна при отсутствии координат в конфигурации |

### Сохранение конфигурации и подписки по требованию

| Метод | Описание |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Вызывается после загрузки `config.json` по умолчанию и пользовательского JSON для чтения собственных ключей |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Вызывается внутри `SaveWidgetConfig()` для сериализации пользовательских ключей |
| `std::string GetConfigSchemaName() const override` | Запасное имя файла глобальной схемы при отсутствии локального каталога `schemas/` у плагина (по умолчанию `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Вызывается из `SyncDatasetSubscriptions()`; передавайте требуемые битовые маски `MetricField` через `dm.UpdateSubscription(...)` |

### Расширения меню, значки и локализация

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: добавляйте радиокнопки, флажки, подменю и лямбда-обработчики в контекстное меню и меню трея без ручного управления идентификаторами команд Win32.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: верните `true` и нарисуйте векторный значок размером `sizePx × sizePx`, чтобы отобразить собственный значок в трее для группы вашего плагина.
- **`std::wstring Tr(const std::string& key) const`**: получает перевод `<WidgetId>.<key>` из файла `lang/<code>.json` плагина.

### Вспомогательные функции отрисовки

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: обрабатывает плавную интерполяцию размеров и открывает контекст `Graphics*` GDI+ с двойной буферизацией.
- **`DrawWidgetBackground(...)`**: рисует скруглённый градиентный фон карточки, границы, `OpacityMode` и `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: автоматически отправляет кадр либо в DirectComposition (слой обоев `WS_CHILD`), либо в `UpdateLayeredWindow` (`WS_POPUP`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Доступен через `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: перечисляет локальные и удалённые наборы данных (`id`, `type`, `displayName`, `builtIn`, `enabled`, `configured`, `connected`, `active`, `intervalMs` и т.д.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: запрашивает метаданные одного набора данных.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: считывает последний неизменяемый снимок метрик.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: объявляет требуемые флаги `MetricField` (`fieldsMask == 0` отменяет подписку).
- `void ClearSubscriber(const std::string& subscriberKey)`: очищает все подписки, принадлежащие данному подписчику.

---

## 3. `Monitor::DatasetSnapshot` и `MetricField` (`Datasets/DatasetSnapshot.h`)

### Битовая маска `MetricField`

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
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### Сводка полей снимка

- **Состояние и возможности**: `datasetId`, `enabled`, `configured`, `connected`, `hasData`, `supportedFields` (проверяется через `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuClockMhz`, `cpuPowerWatts`.
- **RAM / Disk**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Сеть и трафик по процессам**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Другие полезные утилиты

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): предоставляет `ExecuteHostCommand("telemetry.reset_session")` / `"telemetry.reset_disk_session"`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal`, `NotifyWidgetStateChanged` и `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): предоставляет `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` и `CreateRoundedRectanglePath`.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): предоставляет `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (с учётом глобальных настроек Compact / Standard / Bits) и `FormatTimeSpan`.
