# Referência da API do WidgetSdk

Este documento reúne as interfaces e restrições mais utilizadas do SDK ao desenvolver plugins nativos em C++ (consulte os cabeçalhos correspondentes em `include/` para detalhes completos).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Recomenda-se que todos os plugins herdem diretamente de `BaseWidget`.

### Ganchos comuns de ciclo de vida e renderização (sobrescrita)

| Método | Descrição |
| :--- | :--- |
| `void Redraw() override` | **Obrigatório**. Chame `ShouldSkipRender()` primeiro para ignorar o estado oculto e, em seguida, envie quadros em camadas transparentes ou superfície DirectComposition via `BeginLayeredFrame()` -> desenho -> `CommitLayeredFrame()` |
| `void OnInitialized() override` | Disparado após `Initialize` concluir a leitura da configuração e a criação da janela |
| `void OnRefresh() override` | Disparado após o usuário clicar em «Atualizar» no menu e a configuração JSON ser recarregada |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Disparado na thread principal do host quando qualquer conjunto de dados é atualizado; o widget deve verificar primeiro se o `datasetId` corresponde ao seu interesse antes de redesenhar |
| `void OnHostStateChanged() override` | Disparado após alterações de idioma, unidades globais ou inclusão/remoção/edição de conjuntos de dados |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Retorna a posição e o tamanho padrão da janela quando não há coordenadas explícitas nem âncoras configuradas |

### Persistência de configuração e assinaturas sob demanda

| Método | Descrição |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Chamado em sequência após ler o `config.json` padrão e o JSON de configuração do usuário para carregar campos personalizados |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Chamado ao gravar de volta o arquivo via `SaveWidgetConfig()`, salvando campos personalizados |
| `std::string GetConfigSchemaName() const override` | Nome do arquivo de Schema comum usado como fallback quando não há diretório `schemas/` local do plugin (padrão `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Chamado por `SyncDatasetSubscriptions()` ao ativar/atualizar/alterar a configuração do widget; informe aqui a máscara de bits `MetricField` necessária via `dm.UpdateSubscription(...)` |

### Extensões de menu, ícones e localização

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Use `MenuBuilder` para injetar opções de rádio, caixas de seleção, submenus e callbacks no menu de contexto do widget e no submenu da bandeja sem precisar escrever IDs de comando Win32 manualmente.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: Ao retornar `true` e desenhar um ícone vetorial `sizePx × sizePx`, o menu principal da bandeja exibirá o ícone exclusivo do widget.
- **`std::wstring Tr(const std::string& key) const`**: Concatena automaticamente `<WidgetId>.<key>` para buscar o texto traduzido no arquivo `lang/<code>.json` do próprio plugin.

### Métodos auxiliares de desenho

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: Sincroniza automaticamente transições suaves de tamanho e abre um contexto de desenho GDI+ com buffer duplo (com suavização de texto ClearType ativada).
- **`DrawWidgetBackground(...)`**: Trata de forma unificada o gradiente de fundo, bordas arredondadas, opacidade `OpacityMode` e `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: Encaminha automaticamente o envio do quadro conforme `WS_CHILD` (camada de papel de parede DComp) ou `WS_POPUP` (`UpdateLayeredWindow`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Obtido por meio de `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: Enumera os resumos dos conjuntos de dados locais e remotos (`id`, `type`, `displayName`, `configured`, `connected`, `active`, `intervalMs` etc.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: Consulta os metadados de um conjunto de dados específico.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: Lê o snapshot de métricas somente leitura mais recente.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: Declara a união de campos atualmente assinados; `fieldsMask == 0` equivale a desvincular dessa fonte.
- `void ClearSubscriber(const std::string& subscriberKey)`: Limpa de uma só vez todas as assinaturas do widget em todas as fontes.

---

## 3. `Monitor::DatasetSnapshot` e `MetricField` (`Datasets/DatasetSnapshot.h`)

### Máscara de bits sob demanda `MetricField`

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
MetricField::GpuPower    // 1 << 9 (independente de Gpu; usado para alternar sob demanda para NVML e evitar memória residente)
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### Resumo dos campos comuns de `DatasetSnapshot`

- **Estado e capacidades de suporte**: `datasetId`, `configured`, `connected`, `hasData`, `supportedFields` (verifique com `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuTempUnavailableReason` (`CpuTempUnavailableReason`: `None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`), `cpuClockMhz`, `cpuPowerWatts`, `cpuPowerUnavailable`.
- **RAM / Disco**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `procDiskRequiresRoot`, `diskVolumes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUnavailable`, `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Rede e tráfego por processo**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Outras classes utilitárias comuns

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): Suporta `ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal` (fornece numeração estável para widgets com o mesmo nome), `NotifyWidgetStateChanged` e `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): Fornece `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` e `CreateRoundedRectanglePath`.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): Fornece `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (respondendo automaticamente às configurações globais Compacto / Padrão / Velocidade de rede em bits) e `FormatTimeSpan`.
