# Referencia de la API de WidgetSdk

Este documento enumera las interfaces y convenciones más utilizadas del SDK al desarrollar plugins nativos en C++ (consulta los archivos de cabecera correspondientes en `include/` para ver todos los detalles).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Se recomienda que todos los plugins hereden directamente de `BaseWidget`.

### Ganchos frecuentes del ciclo de vida y renderizado (sobrescribibles)

| Método | Descripción |
| :--- | :--- |
| `void Redraw() override` | **Obligatorio**. Llama primero a `ShouldSkipRender()` para omitir el estado oculto y, a continuación, confirma un fotograma transparente en capas o una superficie DirectComposition mediante `BeginLayeredFrame()` -> dibujo -> `CommitLayeredFrame()` |
| `void OnInitialized() override` | Se dispara después de que `Initialize` termine de leer la configuración y crear la ventana |
| `void OnRefresh() override` | Se dispara cuando el usuario hace clic en «Actualizar» en el menú y se vuelve a leer la configuración JSON |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Se dispara en el hilo principal del host cuando se actualiza cualquier conjunto de datos; el widget debe comprobar primero si le interesa ese `datasetId` antes de redibujar |
| `void OnHostStateChanged() override` | Se dispara tras cambiar el idioma, las unidades globales o añadir, modificar o eliminar conjuntos de datos |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Devuelve la posición y el tamaño predeterminados de la ventana cuando no hay coordenadas explícitas ni anclajes configurados |

### Persistencia de configuración y suscripciones bajo demanda

| Método | Descripción |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Se invoca sucesivamente tras leer `config.json` predeterminado y el JSON de configuración del usuario para cargar campos personalizados |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Se invoca al escribir el archivo en `SaveWidgetConfig()` para guardar campos personalizados |
| `std::string GetConfigSchemaName() const override` | Nombre de archivo del esquema común de respaldo cuando el plugin no dispone de `schemas/` local (predeterminado `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Llamado por `SyncDatasetSubscriptions()` al activar, actualizar o modificar la configuración del widget; informa la máscara de bits `MetricField` necesaria mediante `dm.UpdateSubscription(...)` |

### Extensiones de menú, iconos y localización

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Inyecta botones de opción, casillas, submenús y callbacks en el menú contextual del widget y en el submenú de la bandeja mediante `MenuBuilder`, sin gestionar manualmente IDs de comandos Win32.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: Al devolver `true` y dibujar un icono vectorial de `sizePx × sizePx`, el menú principal de la bandeja mostrará el icono exclusivo del widget.
- **`std::wstring Tr(const std::string& key) const`**: Construye automáticamente `<WidgetId>.<key>` y consulta el texto traducido en el archivo `lang/<code>.json` del propio plugin.

### Métodos auxiliares de dibujo

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: Sincroniza automáticamente las transiciones suaves de tamaño y abre un contexto de dibujo GDI+ con doble búfer (con suavizado de texto ClearType activado).
- **`DrawWidgetBackground(...)`**: Gestiona de forma unificada el degradado de fondo, el borde redondeado, la transparencia `OpacityMode` y `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: Envía automáticamente el fotograma según se trate de `WS_CHILD` (DComp en la capa de fondo de pantalla) o `WS_POPUP` (`UpdateLayeredWindow`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Se obtiene mediante `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: Enumera los resúmenes de los conjuntos de datos locales y todos los remotos (`id`, `type`, `displayName`, `configured`, `connected`, `active`, `intervalMs`, etc.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: Consulta los metadatos de un conjunto de datos específico.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: Lee la última instantánea de métricas en modo solo lectura.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: Declara la unión actual de campos suscritos; `fieldsMask == 0` equivale a desvincular esa fuente.
- `void ClearSubscriber(const std::string& subscriberKey)`: Limpia de una vez todas las suscripciones del widget en todos los conjuntos de datos.

---

## 3. `Monitor::DatasetSnapshot` y `MetricField` (`Datasets/DatasetSnapshot.h`)

### Máscara de bits bajo demanda `MetricField`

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
MetricField::GpuPower    // 1 << 9 (independiente de Gpu; para cambiar a NVML bajo demanda y evitar memoria residente)
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### Resumen de campos frecuentes de `DatasetSnapshot`

- **Estado y capacidades**: `datasetId`, `configured`, `connected`, `hasData`, `supportedFields` (puede comprobarse con `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuTempUnavailableReason` (`CpuTempUnavailableReason`: `None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`), `cpuClockMhz`, `cpuPowerWatts`, `cpuPowerUnavailable`.
- **RAM / Disco**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `procDiskRequiresRoot`, `diskVolumes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUnavailable`, `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Red y tráfico por proceso**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Otras clases de utilidad frecuentes

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): Admite `ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal` (proporciona numeración estable para widgets con el mismo nombre), `NotifyWidgetStateChanged` y `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): Proporciona `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` y `CreateRoundedRectanglePath`.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): Proporciona `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (responde automáticamente a los ajustes globales Compacto / Estándar / Velocidad de red en bits) y `FormatTimeSpan`.
