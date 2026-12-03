# Referencia de la API de WidgetSdk

Resumen de las principales interfaces y utilidades C++ para el desarrollo de plugins nativos (consulta las cabeceras en `include/` para ver las definiciones completas).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Clase base recomendada para todos los plugins nativos.

### Ciclo de vida y ganchos de renderizado

| Método | Descripción |
| :--- | :--- |
| `void Redraw() override` | **Obligatorio**. Protege con `ShouldSkipRender()` y dibuja entre `BeginLayeredFrame()` y `CommitLayeredFrame()` |
| `void OnInitialized() override` | Se invoca una vez cargada la configuración y creada la ventana Win32/DComp |
| `void OnRefresh() override` | Se invoca cuando el usuario hace clic en **Refresh** y se recarga la configuración JSON |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Se llama en el hilo principal de interfaz cuando se actualiza cualquier conjunto de datos; filtra por el `datasetId` objetivo antes de llamar a `Redraw()` |
| `void OnHostStateChanged() override` | Se dispara cuando cambian el idioma global, el estilo de unidades o los conjuntos de datos disponibles |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Proporciona el origen y tamaño de ventana de respaldo cuando no existen coordenadas en la configuración |

### Persistencia de configuración y suscripciones bajo demanda

| Método | Descripción |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Se llama tras cargar `config.json` predeterminado y el JSON de configuración del usuario para leer claves personalizadas |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Se llama dentro de `SaveWidgetConfig()` para serializar claves personalizadas |
| `std::string GetConfigSchemaName() const override` | Nombre de archivo del esquema global de respaldo cuando no existe `schemas/` local del plugin (por defecto `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Llamado por `SyncDatasetSubscriptions()`; informa las máscaras de bits `MetricField` requeridas mediante `dm.UpdateSubscription(...)` |

### Extensiones de menú, iconos y localización

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Inyecta opciones de radio, casillas de verificación, submenús y lambdas en los menús contextuales y de bandeja sin gestionar IDs de comandos Win32.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: Devuelve `true` y dibuja un icono vectorial de `sizePx × sizePx` para mostrar un icono de bandeja personalizado para tu grupo de plugins.
- **`std::wstring Tr(const std::string& key) const`**: Resuelve `<WidgetId>.<key>` desde el archivo `lang/<code>.json` del plugin.

### Utilidades de dibujo

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: Gestiona la interpolación suave de tamaño y abre un contexto `Graphics*` GDI+ con doble búfer.
- **`DrawWidgetBackground(...)`**: Renderiza degradados de tarjetas redondeadas, bordes, `OpacityMode` y `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: Confirma automáticamente en DirectComposition (capa de fondo de pantalla `WS_CHILD`) o `UpdateLayeredWindow` (`WS_POPUP`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Se obtiene mediante `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: Enumera los conjuntos de datos locales y remotos (`id`, `type`, `displayName`, `builtIn`, `enabled`, `configured`, `connected`, `active`, `intervalMs`, etc.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: Consulta metadatos de un único conjunto de datos.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: Lee la última instantánea inmutable de métricas.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: Declara las banderas `MetricField` requeridas (`fieldsMask == 0` cancela la suscripción).
- `void ClearSubscriber(const std::string& subscriberKey)`: Limpia todas las suscripciones pertenecientes a este suscriptor.

---

## 3. `Monitor::DatasetSnapshot` y `MetricField` (`Datasets/DatasetSnapshot.h`)

### Máscara de bits `MetricField`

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

### Resumen de campos de la instantánea

- **Estado y capacidades**: `datasetId`, `enabled`, `configured`, `connected`, `hasData`, `supportedFields` (verifica mediante `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuClockMhz`, `cpuPowerWatts`.
- **RAM / Disco**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Red y tráfico por proceso**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Otras utilidades útiles

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): Expone `ExecuteHostCommand("telemetry.reset_session")` / `"telemetry.reset_disk_session"`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal`, `NotifyWidgetStateChanged` y `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): Proporciona `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` y `CreateRoundedRectanglePath`.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): Proporciona `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (respetando la configuración global Compact / Standard / Bits) y `FormatTimeSpan`.
