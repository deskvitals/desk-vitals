# Gerenciamento de conjuntos de dados

O DeskVitals desacopla a **coleta de dados** da **renderização dos widgets**. Independentemente de quantos widgets monitorem simultaneamente a máquina local ou o mesmo servidor remoto, o host mantém apenas um canal de coleta compartilhado e realiza a amostragem com base na união dos campos assinados por todos os widgets visíveis.

---

## 1. Conjunto de dados local (`windows_local_1` / `macos_local_1`)

Na primeira execução, o conjunto de dados local é criado automaticamente (`datasets/windows_local_1.json` no Windows e `datasets/macos_local_1.json` no macOS):

- **Métricas suportadas**: CPU (uso/frequência/temperatura/potência), RAM, capacidade de disco, velocidade de leitura/gravação de disco (`DiskIo`), tráfego de rede em tempo real e acumulado (`Net`), uso de rede por processo (`ProcessNet`), E/S de disco por processo (`ProcessDisk`), GPU (uso/temperatura/frequência/potência/VRAM) e FPS em jogos em tela cheia.
- **Frequência de amostragem**: Suporta `0,5 s` (`500ms`), `1 s` (`1000ms`) e `2 s` (`2000ms`).
- **Hibernação com custo zero**: Quando todos os widgets estão ocultos ou desvinculados do conjunto de dados local, a thread de coleta em segundo plano entra automaticamente em suspensão e libera módulos pesados de drivers e páginas frias de memória.

### Estratégia de telemetria de hardware local no Windows

Para conciliar **baixíssima memória residente, alta precisão e conformidade com lojas de aplicativos**, todos os coletores locais no Windows adotam o mecanismo de «cadeia de estratégias + carregamento estritamente sob demanda», registrando claramente nos logs diários as DLLs de driver efetivamente ativadas e os motivos de fallback:

| Categoria de sensor | Estratégia de coleta e cadeia de fallback | Observações |
| :--- | :--- | :--- |
| **Potência da CPU** | EMI nativo do Windows (`GUID_DEVICE_ENERGY_METER` RAPL) | Zero residência de `pdh.dll` / `wbemprox.dll`, leitura direta dos contadores de energia de hardware |
| **Temperatura da CPU** | **Versão direta do site oficial**: driver [PawnIO](https://pawnio.eu/) opcional (Intel MSR / AMD Zen SMN) → zona térmica ACPI nativa sem driver<br>**Versões de loja (Microsoft Store / Steam)**: apenas zona térmica ACPI nativa sem driver | Não empacota nenhum driver de kernel `.sys` nem força pop-ups de UAC; nas versões de loja o código e o bytecode do PawnIO são totalmente removidos em tempo de compilação. Quando a placa-mãe não possui sensor disponível, o menu fica esmaecido automaticamente com o motivo, sem nunca estimar ou forjar leituras |
| **Monitoramento de GPU** | NVIDIA (`NvAPI` leve e `NVML` estritamente mutuamente exclusivos) → AMD (`ADL2`) → Intel / Genérico (`D3DKMT`) | Em placas NVIDIA, carrega por padrão apenas a leve `nvapi64.dll` (~2,3 MB); somente quando o usuário marca explicitamente potência de GPU e o NvAPI não a fornece é que descarrega `nvapi64.dll` primeiro e alterna mutuamente para `nvml.dll`, nunca carregando ambos ao mesmo tempo |
| **FPS em jogos** | ETW leve em processo (DXGI / D3D / Vulkan) → NVIDIA FrameView SDK | Iniciado sob demanda apenas quando há jogo em primeiro plano com FPS assinado; exibe `-` quando não captura taxa de quadros real, nunca fixa 60 FPS artificialmente |
| **Rede por processo** | Eventos de rede de kernel ETW → atribuição proporcional no espaço de usuário pela velocidade total da placa física | Zera quando a placa física não tem tráfego para evitar tráfego fantasma; exclui automaticamente interfaces virtuais de túnel como `Wintun` / `WireGuard` / `Tailscale` para evitar duplicação |

> [!TIP]
> **Como desbloquear a temperatura dos núcleos de CPU Intel / AMD na versão direta do site oficial para Windows?**
> Devido às restrições de isolamento de segurança de kernel do Windows, processos comuns em espaço de usuário não conseguem ler diretamente os registradores Intel MSR ou AMD Ryzen SMN, e a grande maioria das placas-mãe de desktop/notebook não expõe a temperatura dos núcleos da CPU via zonas térmicas ACPI sem driver.
> Se você usa a **versão direta do site oficial (instalador / portátil)** e vê no menu do widget de status `Temperatura (°C) (requer driver PawnIO)`:
> 1. Clique diretamente em **«Instalar driver PawnIO...»** logo abaixo no menu ou acesse [pawnio.eu](https://pawnio.eu/) para instalar o driver de kernel restrito oficial, de código aberto e assinado pela Microsoft;
> 2. Após concluir a instalação, reinicie o DeskVitals (se aparecer `Requer privilégios de administrador`, execute o DeskVitals como administrador); o programa carregará automaticamente o módulo oficial de bytecode assinado sob licença LGPL-2.1 integrado (`pawnio/IntelMSR.bin` ou `pawnio/AMDFamily17.bin`) e desbloqueará a temperatura real dos núcleos da CPU.

---

## 2. Conjuntos de dados SSH remotos (`linux.ssh` / `macos.ssh`)

No menu da bandeja **Conjuntos de dados -> Novo -> Linux (SSH) / macOS (SSH)**, você pode criar quantas fontes remotas de monitoramento desejar. O cliente estabelece um único pipeline criptografado de streaming persistente usando o **`libssh2` integrado no processo**, sem subprocessos externos `ssh.exe`, reduzindo drasticamente o custo de handshake, o uso de memória e a carga de CPU no servidor remoto.

### Campos de configuração

Abra o arquivo de configuração do conjunto de dados (`datasets/linux_ssh_<id>.json` ou `datasets/macos_ssh_<id>.json`) para editar os campos abaixo:

```json
{
  "$schema": "file:///.../schemas/pt-BR/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000
}
```

- **`Host`**: IP de destino, domínio ou alias de Host definido no `~/.ssh/config` local (ao usar alias, `Username` e `KeyPath` podem ficar vazios e serão resolvidos automaticamente pelo cliente).
- **`Port`**: Porta SSH, padrão `22`.
- **`Username`**: Usuário de login SSH, padrão `root`.
- **`KeyPath`**: Caminho da chave privada; se deixado vazio, tenta automaticamente as chaves padrão de `~/.ssh/` ou o `ssh-agent` local.
- **`IntervalMs`**: Ciclo de amostragem remota; suporta `1000` (1 s), `2000` (2 s), `5000` (5 s) e `10000` (10 s).

> [!NOTE]
> Para garantir conexões silenciosas em segundo plano sem janelas interativas, o transporte SSH suporta apenas **autenticação sem senha por chave pública SSH** ou chaves gerenciadas pelo `ssh-agent` local, não suportando digitação interativa de senha. Adicione previamente sua chave pública local ao arquivo `~/.ssh/authorized_keys` do host de destino.

### Recorte de comandos sob demanda e backoff em desconexão

- Se apenas um widget de status estiver vinculado ao conjunto de dados SSH e exibir somente CPU/RAM, o script de coleta remoto não executará sondagens de tráfego por processo como `ss`, lendo apenas arquivos essenciais (como `/proc/stat` e `/proc/meminfo`).
- Quando nenhum widget visível estiver inscrito no conjunto de dados SSH, o host encerrará automaticamente a sessão SSH persistente e exibirá «Ocioso · Não vinculado» no menu da bandeja.
- Quando o host remoto estiver offline, a reconexão utiliza backoff exponencial automático (intervalo máximo de 60 segundos), evitando tempestades desnecessárias de conexão.

---

## 3. Solução de problemas de status comuns

| Texto de status | Significado e solução |
| :--- | :--- |
| **Host não configurado** | A fonte recém-criada ainda não tem o campo `Host` preenchido; clique em «Configuração», preencha, salve e clique em «Atualizar» |
| **Falha na autenticação** | A chave pública não está autorizada, a chave privada protegida por senha não foi carregada no `ssh-agent` ou o login sem senha não foi configurado |
| **Falha na verificação da chave** | A reinstalação do servidor de destino ou alteração de IP gerou conflito de impressão digital em `known_hosts`; remova o registro antigo do host |
| **Tempo limite / Conexão recusada** | Verifique o firewall do servidor, a porta SSH e a conectividade de rede entre esta máquina e o destino |
| **Erro na coleta** | Ausência de `/proc` padrão no host remoto ou diferenças no formato de saída de utilitários BusyBox enxutos; verifique detalhes em `app-YYYY-MM-DD.log` do dia via **Configurações -> Logs** |
