# Arquitetura e visão geral do SDK

O DeskMonitor utiliza uma arquitetura desacoplada de **"Micro-Host + WidgetSdk compartilhado + DLL de plugin dinâmico"** para que widgets de área de trabalho de terceiros possam ser compilados, distribuídos e atualizados de forma independente, sem recompilar o aplicativo host.

---

## 1. Camadas de módulos

| Módulo | Artefato | Responsabilidades |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + `include/` e `lib/` públicos | Exporta classes base de widgets (`BaseWidget`), host de janela (`FloatingWindowHost`), renderizadores GDI+/DComp (`LayeredCanvas`/`RenderHelper`), primitivas declarativas JSON (`Primitives`), árvore de menus (`MenuTree`/`MenuBuilder`), localização (`I18n`) e contratos de conjuntos de dados (`IDatasetManager`/`DatasetSnapshot`) |
| **DeskMonitor Host** | `DeskMonitor.exe` | Gerenciamento de instância única, controlador da bandeja, descoberta de plugins (`WidgetLoader`), orquestração de telemetria (`TelemetryEngine`/`DatasetManager`) e detecção de tela cheia (`ScreenDetector`) |
| **Widget Plugin** | `widgets/<Id>/<Entry>.dll` | DLL independente em C++20 que implementa renderização personalizada, submenus e assinaturas de conjuntos de dados sob demanda |

---

## 2. Convenção do diretório de plugins

Na inicialização, o `WidgetLoader` examina `widgets/<WidgetId>/` ao lado de `DeskMonitor.exe`. Cada pasta de plugin exige pelo menos `widget.json` e a DLL de entrada:

```text
widgets/
└── MyWidget/
    ├── widget.json              # Obrigatório: manifesto do plugin (id / entry / multiple etc.)
    ├── MyWidget.dll             # Obrigatório: DLL compilada do plugin
    ├── config.json              # Opcional: configuração padrão de fábrica
    ├── lang/                    # Opcional: traduções por widget (<code>.json)
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # Opcional: JSON Schemas de configuração do widget
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### Campos do manifesto `widget.json`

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

- `id`: ID exclusivo do plugin, também usado como namespace de tradução (`I18n::T("<WidgetId>", key)`) e prefixo do arquivo de configuração do usuário.
- `entry`: Nome do arquivo DLL do plugin.
- `enabled`: Controla se o host carrega este plugin.
- `multiple`:
  - `false` (instância única): Configuração armazenada em `%APPDATA%\DeskMonitor\widgets\<WidgetId>.json`; exporte via `DECLARE_WIDGET_PLUGIN`.
  - `true` (multi-instância): Permite criar e excluir instâncias pelo menu da bandeja; configuração armazenada em `widgets\<WidgetId>_<InstanceId>.json`; exporte via `DECLARE_MULTI_WIDGET_PLUGIN`.

---

## 3. Contrato C-ABI (`WIDGET_API_VERSION = 105`)

Os plugins exportam pontos de entrada C-ABI pelas macros de `IWidgetHost.h` para garantir verificação de compatibilidade binária e encerramento seguro:

- `uint32_t GetWidgetApiVersion()`: Atualmente `105`. Verificado pelo `WidgetLoader` antes da instanciação.
- `IWidget* CreateWidget(IWidgetHost* host)`: Cria um widget de instância única.
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`: Cria um widget multi-instância com o `instanceId` atribuído pelo host (por exemplo, `"1"`, `"2"`).
- `void DestroyWidget(IWidget* widget)`: Destrói o widget enquanto o travamento de referência de módulo (`GetModuleHandleExW`) evita descarregamento prematuro.

---

## 4. Ciclo de vida do widget

1. **Construção**: Armazene apenas `host` e `instanceId`; não crie janelas Win32 nem invoque métodos virtuais no construtor.
2. **`Initialize(const WidgetMetadata& meta)` em duas fases**:
   - O `BaseWidget` carrega o `config.json` padrão, sobrepõe a configuração do usuário, resolve coordenadas iniciais seguras, cria a janela em camadas/DComp, invoca `OnInitialized()`, chama `SyncDatasetSubscriptions()` e desenha o primeiro `Redraw()`.
3. **Tempo de execução**:
   - O host despacha `OnDatasetUpdated(const std::string& datasetId)` na thread de UI quando os conjuntos de dados assinados são atualizados.
   - `OnHostStateChanged()` é disparado quando idioma, unidades globais ou conjuntos de dados mudam.
   - Selecionar **Refresh** recarrega a configuração JSON e chama `OnRefresh()`.
4. **Encerramento**: Cancela a assinatura de todos os campos de conjuntos de dados, destrói a janela e libera com segurança as superfícies GDI+/DComp.
