# Referência da API do WidgetSdk

Resumo das principais interfaces e utilitários C++ para desenvolvimento de plugins nativos (consulte os cabeçalhos em `include/` para definições completas).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Classe base recomendada para todos os plugins nativos.

### Ciclo de vida e ganchos de renderização

| Método | Descrição |
| :--- | :--- |
| `void Redraw() override` | **Obrigatório**. Proteja com `ShouldSkipRender()` e desenhe entre `BeginLayeredFrame()` e `CommitLayeredFrame()` |
| `void OnInitialized() override` | Invocado após carregar a configuração e criar a janela Win32/DComp |
| `void OnRefresh() override` | Invocado quando o usuário clica em **Refresh** e a configuração JSON é recarregada |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Chamado na thread principal de UI quando qualquer conjunto de dados é atualizado; filtre pelo `datasetId` de destino antes de chamar `Redraw()` |
| `void OnHostStateChanged() override` | Disparado quando o idioma global, o estilo de unidades ou os conjuntos de dados disponíveis mudam |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Fornece origem e tamanho de janela de fallback quando não há coordenadas na configuração |

### Persistência de configuração e assinaturas sob demanda

| Método | Descrição |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Chamado após carregar o `config.json` padrão e o JSON de configuração do usuário para ler chaves personalizadas |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Chamado dentro de `SaveWidgetConfig()` para serializar chaves personalizadas |
| `std::string GetConfigSchemaName() const override` | Nome de arquivo do esquema global de fallback quando não houver `schemas/` local do plugin (padrão `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Chamado por `SyncDatasetSubscriptions()`; informe as máscaras de bits `MetricField` necessárias via `dm.UpdateSubscription(...)` |

### Extensões de menu, ícones e localização

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Injeta opções de rádio, caixas de seleção, submenus e lambdas nos menus de contexto e da bandeja sem gerenciar IDs de comando Win32.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: Retorne `true` e desenhe um ícone vetorial de `sizePx × sizePx` para exibir um ícone personalizado na bandeja para seu grupo de plugins.
- **`std::wstring Tr(const std::string& key) const`**: Resolve `<WidgetId>.<key>` a partir de `lang/<code>.json` do plugin.

### Utilitários de desenho

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: Gerencia interpolação suave de tamanho e abre um contexto `Graphics*` GDI+ com buffer duplo.
- **`DrawWidgetBackground(...)`**: Renderiza gradientes de cartão arredondados, bordas, `OpacityMode` e `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: Confirma automaticamente para DirectComposition (camada de papel de parede `WS_CHILD`) ou `UpdateLayeredWindow` (`WS_POPUP`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Obtido via `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: Enumera conjuntos de dados locais e remotos (`id`, `type`, `displayName`, `builtIn`, `enabled`, `configured`, `connected`, `active`, `intervalMs`, etc.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: Consulta metadados de um único conjunto de dados.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: Lê o snapshot imutável mais recente das métricas.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: Declara as flags `MetricField` necessárias (`fieldsMask == 0` cancela a assinatura).
- `void ClearSubscriber(const std::string& subscriberKey)`: Limpa todas as assinaturas pertencentes a este assinante.

---

## 3. `Monitor::DatasetSnapshot` e `MetricField` (`Datasets/DatasetSnapshot.h`)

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

### Resumo dos campos do snapshot

- **Estado e capacidades**: `datasetId`, `enabled`, `configured`, `connected`, `hasData`, `supportedFields` (verifique com `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuClockMhz`, `cpuPowerWatts`.
- **RAM / Disco**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Rede e tráfego por processo**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Outros utilitários úteis

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): Expõe `ExecuteHostCommand("telemetry.reset_session")` / `"telemetry.reset_disk_session"`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal`, `NotifyWidgetStateChanged` e `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): Fornece `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` e `CreateRoundedRectanglePath`.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): Fornece `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (respeitando as configurações globais Compact / Standard / Bits) e `FormatTimeSpan`.
