# Gerenciamento de conjuntos de dados

O DeskMonitor desacopla a **coleta de dados** da **renderização dos widgets**. Independentemente de quantos widgets observem sua máquina local ou um servidor remoto, o host mantém um único canal coletor compartilhado e consulta apenas a união das flags `MetricField` solicitadas pelos widgets visíveis.

---

## 1. Conjunto de dados local (`windows_local_1`)

Criado automaticamente na primeira execução (`datasets/windows_local_1.json`):

- **Métricas suportadas**: CPU (carga/clock/temperatura/potência), RAM, uso de disco, taxa de transferência de E/S de disco (`DiskIo`), velocidades e totais de rede (`Net`), rede por processo (`ProcessNet`), disco por processo (`ProcessDisk`), GPU (carga/temperatura/clock/potência/VRAM) e FPS em jogos em tela cheia.
- **Intervalos de coleta**: `0.5s` (`500ms`), `1s` (`1000ms`), `2s` (`2000ms`).
- **Ociosidade com sobrecarga zero**: Quando todos os widgets vinculados a ele estão ocultos ou desvinculados, as threads de coleta em segundo plano são suspensas automaticamente.

---

## 2. Conjuntos de dados Linux SSH (`linux.ssh`)

Crie múltiplos monitores remotos de Linux pelo menu da bandeja **Datasets -> New -> Linux (SSH)**. Cada conjunto de dados mantém um único pipeline de streaming SSH persistente para manter o custo de handshake e o uso remoto de CPU próximos de zero.

### Campos de configuração

Abra a configuração de um conjunto de dados (`datasets/linux_ssh_<id>.json`) para editar:

```json
{
  "$schema": "file:///.../schemas/en-US/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000,
  "Enabled": true
}
```

- **`Host`**: Endereço IP, hostname ou um alias de `~/.ssh/config` (ao usar um alias, `Username` e `KeyPath` podem ficar vazios).
- **`Port`**: Porta SSH, padrão `22`.
- **`Username`**: Usuário de login, padrão `root`.
- **`KeyPath`**: Caminho da chave privada; deixe vazio para usar os padrões de `~/.ssh/` ou o `ssh-agent`.
- **`IntervalMs`**: Intervalo de amostragem em milissegundos: `1000` (1s), `2000` (2s), `5000` (5s) ou `10000` (10s).
- **`Enabled`**: Alternador de ativação/desativação (também pode ser alterado diretamente no submenu de conjuntos de dados da bandeja).

> [!NOTE]
> Para evitar solicitações interativas de senha em operação em segundo plano, o transporte SSH impõe `BatchMode=yes`. Configure antes a **autenticação por chave SSH** ou o `ssh-agent` e aceite a chave do host (`StrictHostKeyChecking=accept-new`).

### Recorte de comandos sob demanda e suspensão

- Se os widgets vinculados a um conjunto de dados SSH exibirem apenas CPU/RAM, o script remoto ignora comandos mais pesados como `ss` ou a varredura de `/proc/[pid]/io` e lê apenas arquivos leves do procfs (`/proc/stat`, `/proc/meminfo`).
- Quando nenhum widget visível estiver inscrito em um conjunto de dados SSH, o host encerra o processo SSH correspondente e o marca como ocioso no menu da bandeja.

---

## 3. Solução de problemas com rótulos de status

| Rótulo de status | Significado e solução |
| :--- | :--- |
| **Disabled** | `Enabled` do conjunto de dados está definido como `false`; reative pelo submenu na bandeja |
| **Host Not Configured** | O campo `Host` está vazio em uma fonte recém-adicionada; clique em **Config**, preencha `Host`, salve e clique em **Refresh** |
| **Auth Failed** | Chave rejeitada, problema de permissões de arquivo ou login somente com senha (`BatchMode` rejeita prompts de senha) |
| **Host Key Error** | O servidor foi reinstalado ou mudou de IP, causando divergência em `known_hosts`; remova a entrada antiga |
| **Timeout / Refused** | Verifique regras de firewall, porta SSH e conectividade de rede entre o equipamento local e o remoto |
| **Collection Error** | Endpoints `/proc` ausentes ou diferenças em versões enxutas de `awk`/`ss` do BusyBox; inspecione `app.log` em **Settings -> Logs** |
