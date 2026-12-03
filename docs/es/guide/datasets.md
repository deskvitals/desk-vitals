# Gestión de conjuntos de datos

DeskMonitor desacopla la **recolección de datos** del **renderizado de widgets**. Sin importar cuántos widgets observen tu máquina local o un servidor remoto, el host mantiene un único canal de recolector compartido y sondea únicamente la unión de las banderas `MetricField` solicitadas por los widgets visibles.

---

## 1. Conjunto de datos local (`windows_local_1`)

Se crea automáticamente en el primer inicio (`datasets/windows_local_1.json`):

- **Métricas compatibles**: CPU (carga/frecuencia/temperatura/potencia), RAM, uso de disco, rendimiento de E/S de disco (`DiskIo`), velocidades y totales de red (`Net`), red por proceso (`ProcessNet`), disco por proceso (`ProcessDisk`), GPU (carga/temperatura/frecuencia/potencia/VRAM) y FPS en juegos en pantalla completa.
- **Intervalos de sondeo**: `0.5s` (`500ms`), `1s` (`1000ms`), `2s` (`2000ms`).
- **Inactividad con sobrecarga cero**: Cuando todos los widgets vinculados a él están ocultos o desvinculados, los hilos de recolección en segundo plano se suspenden automáticamente.

---

## 2. Conjuntos de datos Linux SSH (`linux.ssh`)

Crea múltiples monitores remotos de Linux desde el menú de la bandeja **Datasets -> New -> Linux (SSH)**. Cada conjunto de datos mantiene una única canalización de transmisión SSH persistente para mantener la sobrecarga de negociación y el uso remoto de CPU cerca de cero.

### Campos de configuración

Abre la configuración de un conjunto de datos (`datasets/linux_ssh_<id>.json`) para editarla:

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

- **`Host`**: Dirección IP, nombre de host o un alias de `~/.ssh/config` (al usar un alias, `Username` y `KeyPath` pueden dejarse vacíos).
- **`Port`**: Puerto SSH, predeterminado `22`.
- **`Username`**: Usuario de inicio de sesión, predeterminado `root`.
- **`KeyPath`**: Ruta de la clave privada; déjala vacía para usar los valores predeterminados de `~/.ssh/` o `ssh-agent`.
- **`IntervalMs`**: Intervalo de muestreo en milisegundos: `1000` (1s), `2000` (2s), `5000` (5s) o `10000` (10s).
- **`Enabled`**: Interruptor de habilitar/deshabilitar (también puede cambiarse directamente en el submenú de conjuntos de datos de la bandeja).

> [!NOTE]
> Para evitar solicitudes interactivas de contraseña al operar en segundo plano, el transporte SSH exige `BatchMode=yes`. Configura de antemano la **autenticación basada en claves SSH** o `ssh-agent` y acepta la clave del host (`StrictHostKeyChecking=accept-new`).

### Recorte de comandos bajo demanda y reposo

- Si los widgets vinculados a un conjunto de datos SSH solo muestran CPU/RAM, el script remoto omite comandos más pesados como `ss` o el escaneo de `/proc/[pid]/io` y lee únicamente archivos ligeros de procfs (`/proc/stat`, `/proc/meminfo`).
- Cuando cero widgets visibles están suscritos a un conjunto de datos SSH, el host termina su proceso SSH y lo marca como inactivo en el menú de la bandeja.

---

## 3. Solución de problemas con etiquetas de estado

| Etiqueta de estado | Significado y resolución |
| :--- | :--- |
| **Disabled** | El campo `Enabled` del conjunto de datos está establecido en `false`; vuelve a habilitarlo desde su submenú en la bandeja |
| **Host Not Configured** | El campo `Host` está vacío en una fuente recién agregada; haz clic en **Config**, completa `Host`, guarda y haz clic en **Refresh** |
| **Auth Failed** | Clave rechazada, problema de permisos de archivo o inicio de sesión solo con contraseña (`BatchMode` rechaza solicitudes de contraseña) |
| **Host Key Error** | El servidor se reinstaló o cambió de IP, provocando una discrepancia en `known_hosts`; elimina la entrada anterior |
| **Timeout / Refused** | Verifica las reglas del firewall, el puerto SSH y la accesibilidad de red de local a remoto |
| **Collection Error** | Faltan puntos de acceso `/proc` o diferencias en versiones reducidas de BusyBox `awk`/`ss`; inspecciona `app.log` mediante **Settings -> Logs** |
