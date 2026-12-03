# Widgets integrados

O DeskMonitor traz seis widgets integrados, todos com suporte à criação de múltiplas instâncias para que você posicione vários cartões ao mesmo tempo e os vincule à máquina local ou a diferentes servidores remotos. Por padrão, os widgets exibem o nome da instância (como `Status_1`, `Traffic_1`, `Disk_1`, `Table_1`), ou o seu `"Name"` personalizado caso você os renomeie.

---

## 1. Widget de status (`Status`)

Ideal como barra de status compacta na borda da área de trabalho ou na barra de tarefas, vinculado a um **único conjunto de dados**.

### Três estilos visuais

Alterne os estilos a qualquer momento pelo menu de contexto **Style**:

- **Default (HUD Bar)**: Pílula horizontal adaptável usando trios `[Label] + [Value] + [Subscript Unit]`. Exibe `GPU / FPS / CPU / RAM / Disk I/O / Net` quando há suporte a métricas de GPU dedicada, ou `Name | CPU % | RAM Used/Total | Disk Used/Total | Disk I/O | Net` em fontes Linux SSH ou sem GPU.
- **Tech**: HUD compacto minimalista de linha única, projetado para os cantos da tela ou para a barra de tarefas.
- **Card**: Painel multilinha com barras de progresso horizontais para acompanhar as tendências de carga do sistema.

### Filtragem sob demanda de métricas e subdimensões

No submenu **Display**, você pode ativar ou desativar categorias de forma independente (desativar um grupo inteiro ou todas as subdimensões interrompe automaticamente a coleta em segundo plano):

- **Title / Labels**: Ative ou desative de forma independente o selo de título do widget e os rótulos de métrica em negrito (`GPU`/`CPU`/`RAM`/`DISK`). O título permanece visível quando não está vinculado ou ao relatar um erro.
- **GPU** (HUD padrão + fontes com GPU dedicada): Ative ou desative de forma independente **Load (%)**, **Clock (MHz)**, **Temperature (°C)** e **Power (W)**.
- **FPS**: Coletado sob demanda apenas quando um jogo em tela cheia ou na área de trabalho está em primeiro plano e a opção FPS está ativada.
- **CPU**: O HUD padrão oferece **Load (%)**, **Clock (MHz)**, **Temperature (°C)** e **Power (W)**; Tech/Card e fontes remotas sem sensores expõem um único seletor.
- **RAM / Disk** (formato mutuamente exclusivo): Alterne a visibilidade e escolha entre o formato **Percentage** ou **Used / Total**.
- **Disk I/O** (estilo Card) e **Network** (caixas de seleção independentes de **Upload** / **Download**).

---

## 2. Widget de tráfego (`Traffic`)

Focado no tráfego de rede acumulado na sessão e na largura de banda em tempo real por processo, vinculado a um **único conjunto de dados**. Contadores de múltiplas instâncias e reinicializações de sessão são totalmente isolados por instância.

### Filtragem de seções e troca de visualização

- O submenu **Display** alterna duas seções de forma independente:
  - **Summary**: Mostra duração da sessão, volume total, upload/download acumulados, velocidades em tempo real e barra de proporção envio/recebimento. Clicar no botão de atualizar no canto superior direito zera apenas a linha de base da sessão desta instância.
  - **Processes**: Mostra os 5 processos que mais consomem banda. Desativar **Processes** interrompe automaticamente o rastreamento em segundo plano de `ProcessNet`.
- Clique no cabeçalho da tabela para alternar entre as visões **Process (Live Speed)** e **Total (Session Volume)**, e clique nos cabeçalhos **Down / Up** para ordenar.

---

## 3. Widget de disco (`Disk`)

Focado na taxa de transferência física de leitura/gravação em disco, E/S acumulada na sessão e **Top 5 processos por taxa de leitura/gravação em disco ou total da sessão**, vinculado a um **único conjunto de dados** e totalmente isolado do `Traffic`.

### Filtragem de seções e modos interativos

- O submenu **Display** alterna duas seções de forma independente:
  - **Summary**: Mostra duração da sessão, taxa de leitura/gravação em tempo real, totais acumulados de leitura/gravação, barra dupla de proporção e total de bytes. Clicar em atualizar no canto superior direito zera apenas a linha de base da sessão deste cartão de disco.
  - **Processes**: Lista os 5 processos mais ativos em disco (usa `GetProcessIoCounters` alinhado ao throughput físico de disco no Windows; lê `/proc/[pid]/io` via SSH no Linux / NAS — contas NAS sem root podem precisar de `sudo` sem senha ou autenticação por chave root para inspecionar E/S de daemons do sistema). Desativar **Processes** interrompe automaticamente a coleta de `ProcessDisk`.
- Clique no cabeçalho esquerdo para alternar entre as visões **Process / Total**, e clique nos cabeçalhos **Read / Write** para ordenar em ordem crescente ou decrescente.

---

## 4. Tabela geral (`Table`)

Painel multihost lado a lado capaz de vincular **qualquer quantidade de conjuntos de dados locais e Linux SSH** simultaneamente.

- Selecione múltiplos conjuntos de dados para monitorar no menu de contexto **Datasets**.
- Exiba ou oculte colunas em **Display**: `CPU`, `RAM`, `Down`, `Up`, `Disk`, `Read`, `Write` (a coluna do nome do host permanece sempre visível).
- Clique no cabeçalho de qualquer coluna de métrica para ordenar em ordem crescente ou decrescente.

---

## 5. Otimizador de memória (`Booster`)

Esfera flutuante interativa de memória construída com diferenciação entre clique e arrasto do `BaseWidget` (`SupportsInteractiveClick`) e um gancho de animação a 60 fps (`OnAnimationFrame`).

- Assina apenas o `MetricField::Ram` local, atualizando dinamicamente a cor do arco de progresso externo conforme a pressão de memória.
- Arraste qualquer ponto da esfera para movê-la; dê um clique simples ou escolha **Boost Now** para disparar a animação do foguete e reduzir conjuntos de trabalho ociosos dos processos acessíveis na sessão do usuário.

- **Acoplamento nas bordas e carga por pressão**: Arraste a esfera para perto da borda esquerda, direita ou superior para acoplar automaticamente; em repouso, ela se recolhe em uma minicápsula com o `%` de RAM e barra de carga, expande ao passar o cursor e suporta manter pressionado para lançamento com onda de choque dupla.

---

## 6. Widget de relógio (`Clock`)

Relógio de mesa leve com suporte a múltiplas instâncias para comparar fusos horários lado a lado.

- **Alternância de estilo**: Alterne entre **Digital** e **Mostrador analógico**.
- **Fusos horários globais**: O submenu **Fuso horário** oferece **Seguir o sistema** e 15 cidades populares com horário de verão automático, além de deslocamentos fixos `"UTC±H(:MM)"` via JSON.
- **Controles de exibição**: Ative ou desative separadamente **Segundos**, **Dia da semana**, **Título**, **Formato 24 horas** e **Data**.

---

## 7. Aparência comum e camadas de janela

Todos os widgets compartilham um conjunto consistente de controles de aparência:

| Item de menu | Descrição |
| :--- | :--- |
| **Enable** | Exibe ou oculta esta instância de widget (ocultar libera os buffers de renderização e limpa assinaturas exclusivas) |
| **Rename** | Abre um pop-up de renomeação na linha (`Enter` confirma, `Esc` cancela, vazio restaura o nome padrão da instância como `Disk_1`) |
| **Click-Through** | Permite que cliques do mouse atravessem o widget até as janelas abaixo; desative novamente pelo menu da bandeja do sistema |
| **Position (Layer)** | **Topmost (`0`)**: Acima das janelas comuns e da barra de tarefas (oculta-se automaticamente em tela cheia)<br>**Desktop (`1`)**: Anexado à camada da área de trabalho (acima dos ícones, abaixo das janelas comuns)<br>**Wallpaper (`2`)**: Incorporado abaixo dos ícones da área de trabalho via DirectComposition |
| **Opacity** | Predefinições de opacidade de fundo de `0% ~ 100%` |
| **Scale** | Escala de interface `100%`, `125%`, `150%` sincronizada com o DPI do monitor |
| **Config / Refresh** | Abre o arquivo de configuração JSON desta instância; clique em **Refresh** para recarregar as alterações imediatamente |
