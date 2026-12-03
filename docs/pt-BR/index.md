# Documentação do DeskMonitor

> Monitor de área de trabalho nativo em Win32 / C++20 leve para hardware, rede e servidores remotos, com extensões dinâmicas de plugins e layouts declarativos em JSON.

**Idioma / Language**: [简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · [日本語](../ja/index.md) · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · [Español](../es/index.md) · Português · [Русский](../ru/index.md)

## Principais destaques

- **Pegada nativa ultraleve**: Construído diretamente sobre a API Win32 e janelas em camadas GDI+ (com DirectComposition sob demanda para a camada de papel de parede), mantendo o uso de memória física em repouso em torno de 1–2 MB.
- **Telemetria sob demanda**: Cada widget informa apenas os campos que está exibindo no momento (máscara de bits `MetricField`). Coletores e fluxos SSH são suspensos ou desconectados automaticamente quando não há assinantes ativos.
- **Orquestração híbrida multifonte**: Já vem com a fonte de telemetria local do Windows integrada e permite adicionar quantos fluxos SSH remotos do Linux (`linux.ssh`) você precisar.
- **Ecossistema modular de plugins**: Inclui os widgets integrados `Status`, `Traffic`, `Disk`, `Table` e `Booster`, além de um kit de desenvolvimento C++20 independente (`WidgetSdk`).
- **9 idiomas integrados e JSON Schemas**: Inclui pacotes de localização em `zh-CN`, `zh-TW`, `en-US`, `ja-JP`, `ko-KR`, `ru-RU`, `de-DE`, `es-ES` e `pt-BR`, além de IntelliSense `$schema` para editores.

---

## Índice da documentação

### Guia do usuário

- [Início rápido](./guide/quick-start.md) — Requisitos do sistema, menu da bandeja, primeira execução e controles do dia a dia
- [Widgets integrados](./guide/widgets.md) — Status, Traffic, Disk, Tabela geral, Memory Booster, camadas de janela e aparência
- [Gerenciamento de conjuntos de dados](./guide/datasets.md) — Coletor local do Windows, configuração remota de Linux SSH, intervalos de coleta e solução de problemas
- [Configuração e personalização](./guide/configuration.md) — Estrutura do diretório de configuração, unidades globais, JSON Schema IntelliSense e `Layout` personalizado

### Guia para desenvolvedores de plugins

- [Arquitetura e visão geral do SDK](./dev/architecture.md) — Design em camadas, descoberta de plugins, ciclo de vida e contrato C-ABI
- [Início rápido de plugins](./dev/quick-start-plugin.md) — Crie, compile e depure sua primeira DLL de plugin com `WidgetPlugin.cmake`
- [Referência da API do WidgetSdk](./dev/api-reference.md) — Referência de `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder` e `I18n`
- [Especificação de layout declarativo](./dev/declarative-layout.md) — Sintaxe JSON de primitivas sem código e vínculos de métricas do `RenderContext`
