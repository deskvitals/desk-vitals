# Configuração e personalização avançada

## 1. Estrutura do diretório de configuração

Por padrão, as configurações do usuário são armazenadas no AppData de roaming do Windows:

```text
%APPDATA%\DeskMonitor\
├── app.json                    # Configuração global (ConfigVersion, inicialização automática, idioma, unidades etc.)
├── backups\                    # Snapshots automáticos salvos antes de migrações de esquema de configuração
├── datasets\                   # Arquivos de configuração de conjuntos de dados
│   ├── windows_local_1.json
│   └── linux_ssh_*.json
├── widgets\                    # Configurações por instância de widget e recursos personalizados
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   └── Table_1.json
└── log\                        # Logs de execução (app.log) e relatórios de falha (crash.log)
```

> [!TIP]
> Para instalações portáteis ou isolamento de múltiplos perfis, defina a variável de ambiente `MONITOR_CONFIG_DIR` para qualquer diretório antes de iniciar o DeskMonitor. Todos os arquivos de configuração, conjuntos de dados, widgets e logs serão lidos e gravados nesse caminho.

---

## 2. Sistema global de unidades (Bandeja -> Settings -> Units)

O DeskMonitor oferece dois estilos de formatação além de uma opção independente para bits por segundo:

- **Compact (padrão)**: Formato ultracurto de baixa ocupação (por exemplo, `1.2M/s`, `850K`).
- **Standard**: Formato completo com unidade de bytes (por exemplo, `1.2 MB/s`, `850 KB`).
- **Velocidade de rede em bits (caixa de seleção independente)**: Alterna **apenas as velocidades de rede** para taxas de bits no estilo de operadoras (`Mbps` / `Kbps`), enquanto o throughput de disco e o tráfego acumulado continuam em unidades de bytes.

---

## 3. Suporte multilíngue

Inclui **9 idiomas completos de interface e esquema**, alternáveis ao vivo pela bandeja **Settings -> Language**:

- Chinês simplificado (`zh-CN`)
- Chinês tradicional (`zh-TW`)
- Inglês (`en-US`)
- Japonês (`ja-JP`)
- Coreano (`ko-KR`)
- Russo (`ru-RU`)
- Alemão (`de-DE`)
- Espanhol (`es-ES`)
- Português (`pt-BR`)

Alternar o idioma atualiza imediatamente todos os menus, cabeçalhos renderizados e URIs `$schema` gravadas nos arquivos de configuração JSON.

---

## 4. JSON Schema IntelliSense e estilo personalizado

Sempre que você abre **Config** em um widget ou conjunto de dados, o DeskMonitor grava a URI `$schema` localizada no topo do arquivo JSON. Ao abri-lo no VS Code ou em editores modernos, você obtém preenchimento automático, dicas de enumeração e descrições de campos.

Principais opções avançadas de personalização:

- **Ancoragem às bordas da tela**: Use `Left` / `Right` e `Top` / `Bottom` (em pixels lógicos de 96 DPI) em vez de coordenadas fixas `PosX` / `PosY` para que os widgets continuem ancorados com precisão mesmo quando a largura do texto mudar.
- **Imagem de fundo personalizada**: Configure `BackgroundImage` (caminho absoluto ou relativo a `widgets/` ou ao diretório do plugin), `BackgroundImageMode` (`cover` / `contain` / `stretch` / `center`) e `BackgroundImageOpacity`.
- **Árvore declarativa personalizada `Layout`**: Adicione `"Layout": { ... }` no JSON para substituir o layout de desenho sem escrever C++. Consulte a [Especificação de layout declarativo](../dev/declarative-layout.md).
