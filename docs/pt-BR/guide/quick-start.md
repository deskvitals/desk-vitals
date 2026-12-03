# Início rápido

## Requisitos do sistema

- **SO**: Windows 10 (versão 1703 ou superior, x64) ou Windows 11 (x64).
- **Dependência de SSH remoto**: Cliente OpenSSH integrado ao Windows 10 1809+ (`C:\Windows\System32\OpenSSH\ssh.exe`) ou qualquer `ssh.exe` disponível no `PATH`.
- **Monitoramento de FPS em jogos (opcional)**: Carrega dinamicamente o NVIDIA FrameView SDK (`FvSDK_x64.dll`) sob demanda apenas quando um jogo em tela cheia é detectado e a exibição de FPS está ativada.

## Primeira execução e menu da bandeja

Após iniciar `DeskMonitor.exe`, nenhuma janela principal poluída é aberta. O aplicativo permanece discretamente na bandeja do sistema e carrega os widgets de área de trabalho ativados.

Clique com o botão direito no ícone da bandeja para acessar três seções do menu, de cima para baixo:

1. **Grupos de widgets (por tipo de plugin)**
   - Lista os tipos de widgets disponíveis diretamente no nível principal (como **Status**, **Traffic**, **Disk**, **Table**, **Booster**).
   - Instâncias de widgets visíveis exibem um ponto verde de status à esquerda; dentro de cada submenu multi-instância você pode gerenciar instâncias, alternar visibilidade, vincular conjuntos de dados ou clicar em **New** para criar outra instância.
   - **Clicar duas vezes no ícone da bandeja** restaura a visibilidade de todos os widgets carregados de uma só vez.
2. **Gerenciamento de conjuntos de dados (Datasets)**
   - Mostra indicadores de status ao vivo para os conjuntos de dados locais e remotos de Linux SSH (ponto verde = ativo e conectado, ponto cinza = ocioso/offline, ícone vazado desabilitado = desabilitado, sem ponto = host ainda não configurado).
   - Permite alternar **Enable**, abrir configurações JSON, alterar intervalos de coleta, atualizar manualmente ou adicionar **New -> Linux (SSH)**.
3. **Configurações globais (Settings / Licensing / Exit)**
   - **Auto-start**: Inicia automaticamente ao entrar no Windows via `HKCU\...\Run`.
   - **Restart**: Reinicia de forma limpa o host e todos os plugins carregados.
   - **Language**: Alterna em tempo real o idioma da interface e dos arquivos `$schema` gerados entre 9 idiomas.
   - **Units**: Alterna o formato global de velocidade/tráfego (Compact / Standard / velocidade em bits).
   - **Logs**: Abre o diretório de logs (`app.log` / `crash.log`).

## Interações comuns

- **Arrastar para mover**: Quando **Click-Through** está desativado, arraste o corpo de qualquer widget para posicioná-lo em qualquer lugar da área de trabalho, nas bordas da tela ou na barra de tarefas (quando definido como **Topmost**).
- **Ocultação automática em tela cheia**: Quando um widget está na camada **Topmost** (`Layer = 0`) e um aplicativo ou jogo em tela cheia está em execução no mesmo monitor, ele se oculta automaticamente e pausa a renderização, voltando a aparecer ao sair da tela cheia.
- **Atualização por widget**: Todo menu de contexto de widget inclui **Refresh** logo acima de **More** para que edições externas no arquivo JSON entrem em vigor imediatamente.
