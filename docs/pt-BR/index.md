# Documentação do DeskVitals

> Painel de monitoramento nativo e leve em C++20 multiplataforma (Windows 10/11 e macOS 13+) para hardware, rede, disco e servidores remotos, com suporte a plugins dinâmicos e layouts declarativos de primitivas.

**Idioma / Language**: [简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · [日本語](../ja/index.md) · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · [Español](../es/index.md) · Português · [Русский](../ru/index.md)

## Principais destaques

- **Leveza nativa e baixíssimo uso de memória**: No Windows, construído sobre Win32 API + janelas em camadas GDI+ (carregando DirectComposition sob demanda); no macOS, baseado em AppKit + CoreGraphics nativos. Utiliza EMI nativo para coletar a potência da CPU (zero residência de `pdh.dll`) e estratégia estritamente mutuamente exclusiva entre `NvAPI` e `NVML` da NVIDIA, mantendo a memória física residente padrão extremamente baixa.
- **Telemetria sob demanda e suporte a hardware multifabricante**: Todos os widgets informam às fontes de dados os campos atualmente exibidos (máscara de bits `MetricField`), suspendendo ou desconectando automaticamente coletores sem assinantes ativos. Suporta placas de vídeo NVIDIA / AMD / Intel, FPS em jogos via ETW leve no próprio processo e temperatura de CPU com dupla estratégia no Windows (ACPI sem driver + PawnIO opcional na versão de distribuição direta).
- **Orquestração híbrida multifonte (`libssh2` integrado)**: Inclui fontes de dados locais do Windows / macOS integradas e permite adicionar quantas fontes de streaming SSH remotas de Linux / macOS desejar via `libssh2` no próprio processo (zero subprocessos externos `ssh.exe`).
- **Seis widgets integrados e ecossistema independente de plugins**: Inclui seis widgets integrados — `Status`, `Traffic`, `Disk`, `Table`, `Booster` e `Clock` (todos com exportação em um clique para PNG / área de transferência) — e disponibiliza o kit de desenvolvimento multiplataforma independente `WidgetSdk` em C++20.
- **Multilíngue pronto para uso e JSON Schema**: Suporte integrado para 9 idiomas (简体中文, 繁體中文, English, 日本語, 한국어, Русский, Deutsch, Español e Português) e dicas de validação com JSON Schema local.

---

## Navegação da documentação

### Guia do usuário (User Guide)

- [Início rápido](./guide/quick-start.md) — Requisitos do sistema, estrutura do menu da bandeja, primeira execução, exportação de captura de tela e operações diárias
- [Widgets integrados](./guide/widgets.md) — Os seis widgets (Status, Traffic, Disk, Table, Booster e Clock), dicas de sensores desabilitados e comportamento de camadas
- [Gerenciamento de conjuntos de dados](./guide/datasets.md) — Estratégia de telemetria de hardware local (incluindo temperatura de CPU e PawnIO opcional), acesso remoto Linux / macOS SSH e solução de problemas
- [Configuração e personalização avançada](./guide/configuration.md) — Diretório de configuração multiplataforma, logs diários com retenção de 30 dias, sistema global de unidades, IntelliSense de JSON Schema e `Layout` personalizado

### Guia para desenvolvedores de plugins (Plugin Developer Guide)

- [Arquitetura e visão geral do SDK](./dev/architecture.md) — Camadas do projeto, descoberta de plugins, ciclo de vida e contrato C-ABI
- [Início rápido de plugins](./dev/quick-start-plugin.md) — Crie, compile e depure sua primeira DLL de plugin usando `WidgetPlugin.cmake`
- [Referência da API do WidgetSdk](./dev/api-reference.md) — Referência de `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder` e `I18n`
- [Especificação de layout declarativo](./dev/declarative-layout.md) — Sintaxe JSON de primitivas sem compilação e vínculos de métricas do `RenderContext`
