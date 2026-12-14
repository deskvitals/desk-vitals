# Configuração e personalização avançada

## 1. Caminho dos arquivos de configuração

Por padrão, os dados do usuário são salvos de forma persistente no diretório de configuração do sistema (`%APPDATA%\DeskVitals\` no Windows e `~/Library/Application Support/DeskVitals/` no macOS):

```text
%APPDATA%\DeskVitals\
├── app.json                    # Configuração global (ConfigVersion, inicialização automática, idioma, estilo de unidades etc.)
├── backups\                    # Diretório de backups de snapshot salvos antes da atualização automática da versão de configuração
├── datasets\                   # Diretório de arquivos de configuração de conjuntos de dados
│   ├── windows_local_1.json    # No macOS: macos_local_1.json
│   ├── linux_ssh_*.json
│   └── macos_ssh_*.json
├── widgets\                    # Configurações por instância de widget e recursos personalizados
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   ├── Table_1.json
│   ├── Booster_1.json
│   └── Clock_1.json
└── log\                        # Logs de execução rotacionados diariamente (app-YYYY-MM-DD.log, retenção automática de 30 dias) e registros de falha (crash.log)
```

> [!TIP]
> Para versão portátil ou isolamento de múltiplos ambientes, defina a variável de ambiente `DESKVITALS_CONFIG_DIR` apontando para qualquer diretório personalizado antes de iniciar o programa; `app.json`, `datasets/`, `widgets/` e `log/` serão lidos e gravados integralmente nesse local.

---

## 2. Regras globais de unidades (Bandeja -> Configurações -> Unidades)

Para equilibrar leitura limpa com precisão profissional, as unidades globais oferecem dois níveis de exibição mais um interruptor independente para velocidade de rede:

- **Compacto (estilo padrão)**: Formato conciso e de baixa ocupação (por exemplo, `1.2M/s`, `850K`).
- **Padrão**: Unidades completas de bytes (por exemplo, `1.2 MB/s`, `850 KB`).
- **Velocidade de rede em bits (caixa de seleção independente)**: Quando ativada, altera **apenas a velocidade de rede** para a taxa de bits no padrão de operadoras (`Mbps` / `Kbps`), mantendo as velocidades de leitura/gravação de disco e o tráfego acumulado em formato de bytes.

---

## 3. Suporte multilíngue

Atualmente inclui **9 idiomas de interface e Schema integrados**, alternáveis instantaneamente em **Configurações -> Idioma** na bandeja:

- 简体中文 (`zh-CN`)
- 繁體中文 (`zh-TW`)
- English (`en-US`)
- 日本語 (`ja-JP`)
- 한국어 (`ko-KR`)
- Русский (`ru-RU`)
- Deutsch (`de-DE`)
- Español (`es-ES`)
- Português (`pt-BR`)

Ao alternar o idioma, os menus dos widgets, os cabeçalhos renderizados e o caminho `$schema` gravado automaticamente ao salvar configurações de widgets são atualizados simultaneamente para o idioma selecionado.

---

## 4. IntelliSense de JSON Schema e aparência personalizada

Ao abrir **Mais -> Configuração** no menu de contexto de um widget, a primeira linha do arquivo de configuração é associada automaticamente ao `$schema` local correspondente (como `schemas/pt-BR.schema.json` ou `widget-base.schema.json`). Ao abrir no VS Code ou em outros editores modernos, você obtém sugestões de valores enumerados, validação de tipos e descrições localizadas dos campos.

Os recursos mais comuns de personalização incluem:

- **Ancoragem às bordas da tela**: Use `Left` / `Right` e `Top` / `Bottom` (em pixels lógicos de 96 DPI) no lugar de `PosX` / `PosY` fixos. Quando o conteúdo do widget alargar ou estreitar dinamicamente, a borda ancorada permanecerá firmemente alinhada sem deslocamento.
- **Imagem de fundo personalizada**: Configure `BackgroundImage` (suporta caminho absoluto ou relativo a `widgets/` ou ao diretório do plugin), `BackgroundImageMode` (`cover` / `contain` / `stretch` / `center`) e `BackgroundImageOpacity`.
- **Árvore declarativa personalizada `Layout`**: Adicione `"Layout": { ... }` na configuração para assumir o desenho do layout do widget com JSON puro; consulte os detalhes em [Especificação de layout declarativo](../dev/declarative-layout.md).
