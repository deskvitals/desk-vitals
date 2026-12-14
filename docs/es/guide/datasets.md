# Gestión de conjuntos de datos

DeskVitals desacopla la **recolección de datos** del **renderizado de widgets**. Sin importar cuántos widgets observen simultáneamente el equipo local o un mismo servidor remoto, el host mantiene un único canal de recolección compartido y muestrea únicamente la unión de los campos suscritos por todos los widgets visibles.

---

## 1. Conjunto de datos local (`windows_local_1` / `macos_local_1`)

Al iniciar la aplicación por primera vez se incluye de forma nativa el conjunto de datos local (`datasets/windows_local_1.json` en Windows y `datasets/macos_local_1.json` en macOS):

- **Métricas compatibles**: CPU (carga/frecuencia/temperatura/potencia), RAM, capacidad de disco, velocidad de lectura/escritura de disco (`DiskIo`), tráfico de red entrante/saliente y acumulado (`Net`), uso de red por proceso (`ProcessNet`), E/S de disco por proceso (`ProcessDisk`), GPU (uso/temperatura/frecuencia/potencia/VRAM) y FPS de juegos en pantalla completa.
- **Frecuencia de muestreo**: Admite `0.5 s` (`500ms`), `1 s` (`1000ms`) y `2 s` (`2000ms`).
- **Reposo con sobrecarga cero**: Cuando todos los widgets están ocultos o desvinculados del conjunto de datos local, los hilos de recolección en segundo plano pasan automáticamente a suspensión y liberan los módulos pesados de controladores y las páginas de memoria inactivas.

### Estrategia de telemetría de hardware local en Windows

Para equilibrar **memoria residente mínima, alta precisión y cumplimiento con las tiendas**, todos los recolectores locales de Windows aplican un esquema de «cadena de estrategias + carga estrictamente bajo demanda» y registran claramente en el log diario la DLL de controlador activada y el motivo de cualquier degradación:

| Categoría de sensor | Estrategia de recolección y cadena de respaldo | Detalles |
| :--- | :--- | :--- |
| **Potencia de CPU** | Windows EMI nativo (`GUID_DEVICE_ENERGY_METER` RAPL) | Cero residencia de `pdh.dll` / `wbemprox.dll`; lee directamente los contadores de energía del hardware |
| **Temperatura de CPU** | **Versión de descarga directa**: Controlador opcional [PawnIO](https://pawnio.eu/) (Intel MSR / AMD Zen SMN) → zonas térmicas ACPI nativas sin controladores<br>**Versión de tienda (Microsoft Store / Steam)**: Solo zonas térmicas ACPI nativas sin controladores | No empaqueta ningún controlador de núcleo `.sys` ni fuerza cuadros UAC; en las compilaciones de tienda, el código y el bytecode de PawnIO se eliminan por completo en tiempo de compilación. Si la placa base carece de sensores disponibles, el menú se atenúa automáticamente en gris indicando el motivo —nunca estima ni falsifica lecturas |
| **Monitoreo de GPU** | NVIDIA (`NvAPI` ligero y `NVML` estrictamente mutuamente excluyentes) → AMD (`ADL2`) → Intel / Genérico (`D3DKMT`) | En GPU NVIDIA solo carga por defecto la ligera `nvapi64.dll` (~2,3 MB); únicamente cuando el usuario marca explícitamente la potencia de GPU y NvAPI no la proporciona, primero descarga `nvapi64.dll` y luego cambia de forma mutuamente excluyente a `nvml.dll`, sin carga doble jamás |
| **FPS en juegos** | ETW ligero en proceso (DXGI / D3D / Vulkan) → NVIDIA FrameView SDK | Se inicia bajo demanda solo cuando se detecta un juego en primer plano y existe suscripción a FPS; muestra `-` cuando no se captura una tasa real —nunca fija 60 FPS artificialmente |
| **Red por proceso** | Eventos de red del núcleo ETW → atribución proporcional en modo usuario según la velocidad total de las tarjetas físicas | Se pone a cero cuando no hay tráfico en las tarjetas físicas para evitar tráfico fantasma; excluye automáticamente adaptadores de túnel virtual como `Wintun` / `WireGuard` / `Tailscale` para evitar doble conteo |

> [!TIP]
> **¿Cómo desbloquear la temperatura real de núcleos de CPU Intel / AMD en la versión de descarga directa de Windows?**
> Debido al aislamiento de seguridad del núcleo en Windows, los procesos normales en modo usuario no pueden leer directamente los registros Intel MSR ni AMD Ryzen SMN, y la gran mayoría de placas base de escritorio y portátiles no exponen la temperatura de los núcleos de CPU mediante zonas térmicas ACPI sin controladores.
> Si utilizas la **versión oficial de descarga directa (instalador / portable)** y ves `Temperatura (°C) (Requiere controlador PawnIO)` en el menú del widget de estado:
> 1. Haz clic directamente debajo en **«Instalar controlador PawnIO...»** o visita [pawnio.eu](https://pawnio.eu/) para instalar el controlador oficial de núcleo restringido, de código abierto y firmado por Microsoft;
> 2. Tras completar la instalación, reinicia DeskVitals (si aparece `Requiere permisos de administrador`, ejecuta DeskVitals como administrador); la aplicación cargará automáticamente los módulos de bytecode LGPL-2.1 firmados oficialmente incluidos (`pawnio/IntelMSR.bin` o `pawnio/AMDFamily17.bin`) y desbloqueará la temperatura real de los núcleos de CPU.

---

## 2. Conjuntos de datos SSH remotos (`linux.ssh` / `macos.ssh`)

Desde el menú de la bandeja **Conjuntos de datos -> Nuevo -> Linux (SSH) / macOS (SSH)** puedes crear tantos orígenes de monitoreo de hosts remotos como necesites. El cliente establece una única canalización de flujo cifrado persistente mediante **`libssh2` integrado en proceso**, con cero subprocesos externos `ssh.exe`, reduciendo drásticamente el coste de negociación, el consumo de memoria y la carga de CPU remota.

### Campos de configuración

Al abrir el archivo de configuración del conjunto de datos (`datasets/linux_ssh_<id>.json` o `datasets/macos_ssh_<id>.json`) puedes editar los siguientes campos:

```json
{
  "$schema": "file:///.../schemas/es-ES/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000
}
```

- **`Host`**: IP de destino, dominio o alias definido en tu `~/.ssh/config` local (al usar un alias, `Username` y `KeyPath` pueden dejarse vacíos y el cliente los resolverá automáticamente).
- **`Port`**: Puerto SSH, predeterminado `22`.
- **`Username`**: Usuario de inicio de sesión SSH, predeterminado `root`.
- **`KeyPath`**: Ruta de la clave privada; si se deja vacía, probará automáticamente las claves predeterminadas en `~/.ssh/` o el `ssh-agent` local.
- **`IntervalMs`**: Periodo de muestreo remoto; admite `1000` (1 s), `2000` (2 s), `5000` (5 s) y `10000` (10 s).

> [!NOTE]
> Para garantizar conexiones silenciosas en segundo plano sin ventanas emergentes, el transporte SSH solo admite **autenticación sin contraseña mediante clave pública SSH** o claves gestionadas por el `ssh-agent` local; no se admite la introducción interactiva de contraseñas. Añade previamente tu clave pública local a `~/.ssh/authorized_keys` en el servidor remoto.

### Recorte de comandos bajo demanda y retroceso ante desconexiones

- Si solo el «Widget de estado» está vinculado a ese conjunto de datos SSH y únicamente tiene activos CPU/RAM, el script de recolección remoto omite comandos de tráfico por proceso como `ss` y lee solo los archivos necesarios (como `/proc/stat` y `/proc/meminfo`).
- Si ningún widget visible está suscrito al conjunto de datos SSH, el host desconecta automáticamente la sesión SSH persistente y muestra «En reposo · Sin vincular» en el menú de la bandeja.
- Cuando el host remoto queda fuera de línea, se reconecta automáticamente con retroceso exponencial (intervalo máximo de 60 segundos) para evitar tormentas de conexiones innecesarias.

---

## 3. Solución de problemas de avisos de estado comunes

| Texto de estado | Significado y resolución |
| :--- | :--- |
| **Host no configurado** | La fuente recién creada aún no tiene rellenado el campo `Host`; haz clic en «Configuración», complétalo, guarda y pulsa «Actualizar» |
| **Error de autenticación** | Clave pública no autorizada, clave privada con frase de paso no cargada en `ssh-agent` o acceso sin contraseña no configurado |
| **Error de verificación de clave** | La reinstalación del servidor o un cambio de IP provocó un conflicto de huella en `known_hosts`; elimina el registro correspondiente del host |
| **Tiempo de espera agotado / Conexión rechazada** | Comprueba el cortafuegos del servidor, el puerto SSH y la conectividad de red entre el equipo local y el destino |
| **Error de recolección** | Faltan entradas estándar en `/proc` o hay diferencias de formato en utilidades reducidas de BusyBox; consulta los detalles en el archivo diario `app-YYYY-MM-DD.log` desde **Ajustes -> Registros** |
