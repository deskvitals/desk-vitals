# Widgets integrados

O DeskVitals inclui seis widgets nativos, todos com suporte à criação de múltiplas instâncias (podendo ser posicionados simultaneamente em locais diferentes e vinculados à máquina local ou a diferentes servidores remotos). Na bandeja do sistema e no título do widget, exibe-se por padrão o nome do arquivo da instância (como `Status_1`, `Traffic_1`, `Disk_1`, `Table_1`); caso defina um `"Name"` personalizado via clique direito em «Renomear» ou no arquivo de configuração, o nome personalizado tem prioridade.

---

## 1. Widget de status (`Status`)

Ideal como barra de status residente na área de trabalho ou nos cantos da barra de tarefas, vinculado a **um único conjunto de dados**.

### Três estilos visuais

Podem ser alternados no menu de contexto do widget em **Estilo**:

- **Padrão (barra HUD)**: Cápsula horizontal adaptável com layout padronizado em trios `[Rótulo] + [Valor principal] + [Unidade pequena no canto inferior direito]`. Quando a máquina local possui métricas de GPU dedicada, exibe por grupo `GPU / FPS / CPU / RAM / E/S de disco / Rede`; quando vinculado a fontes sem GPU, como Linux SSH, exibe `Nome do widget | CPU % | RAM usada/total | Disco usado/total | E/S de disco | Rede`.
- **Tech**: Cápsula compacta minimalista em linha única, ideal para encostar nas bordas ou posicionar na área da barra de tarefas.
- **Cartão (Card)**: Estilo de painel multilinha com barras de progresso horizontais, ideal para fixar na lateral da área de trabalho e acompanhar tendências de carga a longo prazo.

### Recorte de métricas sob demanda e expansão de subdimensões

Em **Exibição** no menu de contexto, você configura cada categoria de hardware de primeiro nível de forma independente (**os três estilos Padrão / Tech / Cartão compartilham exatamente os mesmos itens configuráveis e preservam automaticamente as marcações ao trocar de estilo**; ocultar um grupo inteiro ou desmarcar todas as subdimensões interrompe automaticamente a coleta em segundo plano correspondente):

- **Título / Rótulos**: Controla separadamente a exibição do selo de nome do widget e dos rótulos de prefixo das métricas (`GPU`/`CPU`/`RAM`/`DISK`, em negrito por padrão); o título é mantido em estado não vinculado ou de erro para facilitar a identificação.
- **FPS**: Compatível com todos os estilos (Padrão, Tech e Cartão); ativa a coleta sob demanda apenas quando detecta um jogo em primeiro plano com FPS marcado, exibindo `-` quando nenhuma taxa de quadros real é capturada (nunca forja 60 FPS).
- **GPU** (fontes locais com GPU dedicada / suporte a GPU): Permite marcar independentemente **Carga (%)**, **Frequência (MHz)**, **Temperatura (°C)** e **Potência (W)**. Em placas NVIDIA, a potência vem desmarcada por padrão para manter a estratégia ultraleve `NvAPI`, alternando mutuamente para `NVML` sob demanda somente quando o usuário marca explicitamente a potência.
- **CPU**: Em fontes de hardware local, expande-se em **Carga (%)**, **Frequência (MHz)**, **Temperatura (°C)** e **Potência (W)**; fontes remotas sem sensores simplificam automaticamente para um único interruptor.
  - **Desativação automática com indicação de motivo para sensores indisponíveis**: Quando não é possível ler o sensor local de temperatura ou potência da CPU, a interface oculta automaticamente o espaço vazio correspondente (evitando exibir um incômodo `-°C`), enquanto a opção correspondente no menu de contexto fica esmaecida/desabilitada e informa exatamente o motivo (na versão direta do site sem o driver PawnIO instalado, exibe `Temperatura (°C) (requer driver PawnIO)` junto com o atalho em um clique `Instalar driver PawnIO...`; quando instalado mas sem elevação, exibe `Requer privilégios de administrador`; na versão da loja ou plataforma sem sensores, exibe `Nenhum sensor disponível`). Assim que o sensor voltar a ficar disponível, a opção é reativada automaticamente.
- **RAM / Disco** (formato único para evitar duplicação): Permite ativar/desativar a exibição e alternar em seleção única entre **Porcentagem** e **Uso**; o submenu de Disco também reúne os interruptores independentes de **Capacidade** e **Leitura/Gravação**.
- **Rede**: Permite marcar independentemente a velocidade de **Upload** / **Download**; quando apenas uma direção está ativa, o estilo Padrão adota automaticamente o formato padrão em trio alinhado às demais métricas.

---

## 2. Widget de tráfego (`Traffic`)

Focado no tráfego de rede acumulado na sessão e na distribuição de velocidade em tempo real, vinculado a **um único conjunto de dados**. O instante inicial de acumulação e a operação de zeragem de múltiplas instâncias vinculadas à mesma fonte são completamente isolados entre si.

### Recorte de seções e alternância de modo

- O submenu **Exibição** controla duas áreas de forma independente:
  - **Resumo**: Exibe a duração da sessão atual, tráfego total, upload/download acumulados, velocidade em tempo real e barra de proporção envio/recebimento; clicar no botão de atualizar no canto superior direito do cartão redefine apenas a linha de base da sessão da instância atual, sem afetar outras instâncias da mesma fonte.
  - **Processos**: Exibe os detalhes dos Top 5 processos que mais consomem largura de banda de rede. Ao desmarcar **Processos**, o rastreamento de pacotes/portas por processo (`ProcessNet`) em segundo plano é interrompido automaticamente.
- Clicar no cabeçalho da área de processos alterna entre as visualizações **Processos (velocidade em tempo real) / Acumulado (tráfego total da sessão)**, com suporte à ordenação por download/upload.

---

## 3. Widget de disco (`Disk`)

Focado na taxa física de leitura/gravação de disco em tempo real, E/S acumulada na sessão atual e **ranking dos Top 5 processos por velocidade ou acumulado de leitura/gravação em disco**, vinculado a **um único conjunto de dados** e totalmente isolado do widget `Traffic` em coletores, estatísticas de sessão e comandos de redefinição.

### Recorte de seções e modos interativos

- O submenu **Exibição** controla duas áreas de forma independente:
  - **Resumo**: Exibe a duração da sessão atual, taxa de leitura/gravação em tempo real, volume acumulado de leitura/gravação da sessão, barra bicolor de proporção leitura/gravação e total de bytes; clicar no botão de atualizar no canto superior direito redefine apenas o acumulado e a linha de base de processos da sessão de disco atual, sem afetar estatísticas de tráfego de rede.
  - **Processos**: Exibe os 5 processos mais ativos em leitura/gravação de disco (no ambiente local, utiliza os contadores de E/S de kernel não intrusivos `GetProcessIoCounters` alinhados ao throughput físico do disco; no Linux / NAS, coleta via varredura única de `/proc/[pid]/io` por SSH — ao conectar a um NAS com conta não `root`, configure `sudo` sem senha para o usuário atual ou faça login por chave como `root` para ler E/S de serviços do sistema); desmarcar **Processos** interrompe automaticamente a coleta de `ProcessDisk`.
- Clicar em «Processos / Acumulado» no cabeçalho alterna entre as visualizações de **taxa de leitura/gravação em tempo real** e **leitura/gravação acumulada na sessão**, e clicar nos cabeçalhos **Leitura / Gravação** permite ordenar em ordem crescente ou decrescente.

---

## 4. Widget de tabela geral (`Table`)

Painel de comparação lado a lado entre múltiplos hosts, permitindo marcar e vincular simultaneamente **qualquer quantidade de conjuntos de dados locais e Linux SSH**.

- No submenu **Conjuntos de dados** do menu de contexto, marque quantas máquinas quiser incluir na comparação.
- No submenu **Exibição**, escolha as colunas de métricas a mostrar: `CPU`, `RAM`, `Download`, `Upload`, `Disco`, `Leitura`, `Gravação` (a coluna de nome do host permanece sempre visível).
- Clique no cabeçalho de qualquer coluna para ordenar em ordem crescente ou decrescente; quando há apenas uma instância configurada, o título padrão é o nome localizado «Tabela geral», e quando existem instâncias homônimas elas são diferenciadas automaticamente com identificador da instância ou dica da fonte vinculada.

---

## 5. Widget otimizador de memória (`Booster`)

Esfera flutuante leve e interativa construída sobre o desvio genérico entre toque e arrasto do `BaseWidget` (`SupportsInteractiveClick`) e o gancho de animação de 60 fps (`OnAnimationFrame`).

- Assina sob demanda apenas o uso de memória física local `MetricField::Ram`, alterando dinamicamente a cor do arco de progresso externo conforme a carga.
- Segure qualquer área da esfera para arrastá-la livremente; um clique simples ou **«Otimizar agora»** no menu de contexto dispara a animação do foguete e limpa em segundo plano o conjunto de trabalho ocioso dos processos acessíveis na sessão atual do usuário, exibindo ao final a memória liberada.

- **Recolhimento automático nas bordas e carga por toque longo**: Arrastar para perto da borda esquerda, direita ou superior da tela e soltar faz o widget encaixar automaticamente; em repouso, reduz-se a uma minicápsula exibindo apenas o `%` de memória em tempo real e a faixa de nível; ao passar o mouse, expande-se na esfera completa, e manter pressionado aciona o carregamento pressurizado com efeito de onda de choque dupla.

---

## 6. Widget de relógio (`Clock`)

Relógio de área de trabalho leve com suporte a múltiplos fusos horários e múltiplas instâncias independentes (ideal para posicionar lado a lado e acompanhar o horário de vários países/cidades).

- **Alternância de estilo**: Suporta alternar entre **Relógio digital** e **Mostrador analógico**.
- **Fusos horários globais**: O submenu **Fuso horário** oferece «Seguir o sistema» e 15 cidades/regiões globais frequentes (chamando a API dinâmica de fusos horários do Windows para tratar automaticamente o horário de verão), além de suportar deslocamento fixo `"UTC±H(:MM)"` na configuração.
- **Controle de itens de exibição**: O submenu **Exibição** permite ativar/desativar independentemente **Segundos**, **Dia da semana** (centralizado na metade inferior do mostrador no modo analógico e anexado à sublinha no modo digital), **Título**, **Formato 24 horas** e **Data**.

---

## 7. Aparência comum e comportamento de camadas

Todos os widgets herdam um conjunto unificado de opções de aparência:

| Item de menu | Descrição |
| :--- | :--- |
| **Ativar** | Alterna a exibição da instância atual; ao ocultar, libera o cache de renderização e cancela a assinatura dos campos exclusivos dessa instância |
| **Renomear** | Abre uma pequena janela flutuante de entrada em linha única para personalizar o nome de exibição do widget (Enter confirma, Esc cancela, deixar vazio restaura o nome do arquivo de configuração como `Disk_1`) |
| **Clique através** | Quando ativado, cliques do mouse atravessam diretamente o widget até as janelas abaixo; para operar novamente, desative pelo menu da bandeja do sistema |
| **Posição (Camada)** | **Topo (`0`)**: Fixado acima de janelas comuns e da barra de tarefas (oculta-se automaticamente em tela cheia não-jogo e permanece visível em jogos em tela cheia em primeiro plano para exibir a sobreposição de FPS)<br>**Área de trabalho (`1`)**: Acoplado à camada da área de trabalho (acima dos ícones da área de trabalho, abaixo das janelas comuns)<br>**Papel de parede (`2`)**: Incorporado à camada do papel de parede (abaixo dos ícones da área de trabalho; no Windows via composição DirectComposition, no macOS via `kCGDesktopWindowLevel`) |
| **Opacidade** | Ajuste de transparência do fundo em dez níveis de `0% ~ 100%` |
| **Mais -> Configuração** | Abre diretamente o arquivo JSON de configuração da instância atual; após editar e salvar manualmente, clique em **Atualizar** para recarregar imediatamente |
| **Mais -> Exportar** | Suporta **Exportar como PNG** (cartão arredondado transparente em alta definição) e **Copiar para a área de transferência** (composição fiel com o fundo da área de trabalho, colando diretamente em mensageiros ou documentos sem ficar acinzentado nem com bordas pretas) |
