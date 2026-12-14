# Início rápido

## Requisitos do sistema

- **Windows**: Windows 10 (1703 ou superior, x64) ou Windows 11 (x64), compilado com linha de base SSE2, totalmente compatível também com CPUs mais antigas sem instruções AVX e ambientes virtualizados de NAS / Docker.
- **macOS**: macOS 13 Ventura ou superior (binário nativo Universal para Apple Silicon + Intel).
- **Monitoramento remoto via SSH**: Canal criptografado **`libssh2`** integrado ao próprio processo, **sem depender do `ssh.exe` do sistema nem de subprocessos externos**, lendo automaticamente `~/.ssh/config` (em ambientes fora de sandbox) ou o arquivo de chave privada configurado e o `ssh-agent`.
- **Captura de taxa de quadros (FPS em jogos no Windows, opcional)**: Prioriza a captura leve em processo via **ETW (DXGI / D3D / Vulkan)**, usando o NVIDIA FrameView SDK automaticamente como alternativa de fallback quando disponível no sistema. Só é ativada sob demanda quando um jogo em primeiro plano é detectado e a assinatura `FPS` está ativada no widget, gerando zero processos extras e zero impacto de memória no uso diário de escritório.
- **Temperatura dos núcleos da CPU no Windows (opcional)**: Todos os canais de distribuição usam por padrão as zonas térmicas ACPI nativas sem driver do Windows; se a placa-mãe não expor zonas térmicas ACPI, usuários da versão direta do site oficial podem instalar o driver assinado pela Microsoft [PawnIO](https://pawnio.eu/) para desbloquear automaticamente a temperatura real dos núcleos de CPUs Intel / AMD (consulte [Gerenciamento de conjuntos de dados](./datasets.md)).

## Primeira execução e menu da bandeja

Após iniciar `DeskVitals.exe` (no macOS, `DeskVitals.app`), o programa não abre nenhuma janela principal desnecessária; ele permanece diretamente na bandeja do sistema / barra de menus e carrega os widgets de área de trabalho ativados.

Clique com o botão direito no ícone da bandeja para ver três seções do menu, de cima para baixo:

1. **Lista de widgets (agrupada por tipo de plugin)**
   - Exibe diretamente no nível principal os tipos de widgets disponíveis (como **Status**, **Traffic**, **Disk**, **Table**, **Booster** e **Clock**).
   - No submenu de widgets multi-instância, você pode gerenciar instâncias existentes, alternar a exibição, vincular conjuntos de dados ou clicar em **Novo (New)** para criar uma nova instância.
   - **Clicar duas vezes no ícone da bandeja** (Windows) restaura instantaneamente a exibição de todos os widgets carregados.
2. **Gerenciamento de conjuntos de dados (Datasets)**
   - Mostra pontos indicadores de status em tempo real para todos os conjuntos de dados locais e Linux / macOS SSH (verde = conectado e em coleta ativa por assinatura, cinza = ocioso/offline, sem ponto = Host ainda não configurado).
   - Permite abrir diretamente o arquivo de configuração, alternar a frequência de coleta, atualizar manualmente ou clicar em **Novo -> Linux (SSH) / macOS (SSH)** para criar um conjunto de dados.
3. **Configurações globais do sistema (Configurações / Sair)**
   - **Inicialização automática**: Configura o início automático ao fazer login com o usuário atual (a versão direta grava no Registro/LaunchAgent; a versão da Microsoft Store usa nativamente a `StartupTask` do MSIX).
   - **Reiniciar**: Reinicia suavemente o host e todos os plugins.
   - **Idioma**: Alterna em tempo real o idioma da interface global, de todos os plugins e do JSON Schema.
   - **Unidades**: Alterna globalmente o formato de exibição de velocidade e tráfego (Compacto / Padrão / Velocidade de rede em bits).
   - **Logs**: Abre rapidamente o diretório de logs para visualizar os registros diários (`app-YYYY-MM-DD.log`, com retenção automática dos últimos 30 dias).

## Interações comuns

- **Arrastar posição do widget**: Quando o modo «Clique através» (Click-Through) estiver desativado, segure o botão esquerdo do mouse em uma área livre ou no corpo do widget para arrastá-lo livremente para qualquer ponto da área de trabalho (inclusive bordas da tela ou sobre a barra de tarefas).
- **Ocultação em tela cheia e sobreposição de FPS em jogos**: Quando o widget está na camada **Topo** (`Layer = 0`) e um aplicativo em tela cheia que não seja jogo (como vídeo em tela cheia ou apresentação PPT) roda no mesmo monitor, o widget se oculta silenciosamente; ao entrar em um **jogo em tela cheia** em primeiro plano, os widgets do topo permanecem visíveis para exibir FPS e sobreposição de hardware em tempo real.
- **Configuração e exportação de captura em um clique**: O submenu **Mais** do menu de contexto de cada widget oferece **Configuração** (acesso direto ao JSON da instância atual) e **Exportar -> Exportar como PNG / Copiar para a área de transferência** (cartão transparente fiel ao visual e composição com o fundo da área de trabalho), além da opção **Atualizar** na parte inferior para recarregar a configuração instantaneamente.
