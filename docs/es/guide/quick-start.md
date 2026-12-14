# Inicio rápido

## Requisitos del sistema

- **Windows**: Windows 10 (versión 1703 o posterior, x64) o Windows 11 (x64); compilado con línea base SSE2, por lo que también es compatible con CPU antiguas sin instrucciones AVX y entornos virtualizados NAS / Docker.
- **macOS**: macOS 13 Ventura o posterior (binario nativo Universal para Apple Silicon + Intel).
- **Monitoreo SSH remoto**: El cliente integra un canal cifrado **`libssh2`** en proceso, **sin depender de `ssh.exe` del sistema ni de subprocesos externos**, leyendo automáticamente `~/.ssh/config` (en entornos sin sandbox) o los archivos de clave privada configurados y `ssh-agent`.
- **Captura de tasa de fotogramas (FPS de juegos en Windows, opcional)**: Prioriza la captura ligera en proceso mediante **ETW (DXGI / D3D / Vulkan)**, recurriendo automáticamente a NVIDIA FrameView SDK como respaldo si está presente en el sistema; se activa bajo demanda únicamente cuando se detecta un juego en primer plano y el widget tiene suscrito `FPS`, con cero procesos adicionales ni carga de memoria en el trabajo diario de oficina.
- **Temperatura de núcleos de CPU en Windows (opcional)**: Todos los canales de distribución usan por defecto las zonas térmicas ACPI nativas de Windows sin controladores; si la placa base no expone zonas térmicas ACPI, los usuarios de la versión oficial de descarga directa pueden instalar por su cuenta el controlador firmado por Microsoft [PawnIO](https://pawnio.eu/) para desbloquear automáticamente la temperatura real de núcleos de CPU Intel / AMD (ver [Gestión de conjuntos de datos](./datasets.md)).

## Primer inicio y menú de la bandeja

Tras iniciar `DeskVitals.exe` (`DeskVitals.app` en macOS), no aparece ninguna ventana principal intrusiva: la aplicación permanece discretamente en la bandeja del sistema / barra de menús y carga los widgets de escritorio habilitados.

Haz clic derecho en el icono de la bandeja para ver tres secciones de arriba a abajo:

1. **Lista de widgets (agrupada por tipo de plugin)**
   - Muestra directamente en el primer nivel todos los tipos de widgets disponibles (por ejemplo, **Status**, **Traffic**, **Disk**, **Table**, **Booster**, **Clock**).
   - Dentro del submenú de widgets multiinstancia puedes administrar las instancias existentes, alternar directamente su visibilidad, vincular conjuntos de datos o hacer clic en **Nuevo** para añadir una instancia.
   - Hacer **doble clic en el icono de la bandeja** (Windows) restaura al instante la visibilidad de todos los widgets cargados.
2. **Gestión de conjuntos de datos (Conjuntos de datos)**
   - Muestra los puntos de estado en vivo de todos los conjuntos de datos locales y remotos Linux / macOS SSH (verde = conectado y recolectando con suscripción activa, gris = en reposo/desconectado, sin punto = aún no se ha configurado el Host).
   - Permite abrir directamente el archivo de configuración, cambiar el intervalo de muestreo, actualizar manualmente o crear **Nuevo -> Linux (SSH) / macOS (SSH)**.
3. **Ajustes globales del sistema (Ajustes / Salir)**
   - **Inicio automático**: Inicia automáticamente con la sesión del usuario actual (la versión directa escribe en el Registro / LaunchAgent; la versión de Microsoft Store utiliza de forma nativa MSIX `StartupTask`).
   - **Reiniciar**: Reinicia suavemente el host y todos los plugins.
   - **Idioma**: Cambia en tiempo real el idioma de la interfaz global, de todos los plugins y de los JSON Schema.
   - **Unidades**: Cambia globalmente el formato de visualización de velocidades y tráfico (Compacto / Estándar / Velocidad de red en bits).
   - **Registros**: Abre rápidamente la carpeta de registros para consultar los logs diarios (`app-YYYY-MM-DD.log`, conservando automáticamente los últimos 30 días).

## Interacciones comunes

- **Arrastrar para mover**: Con «Clic transparente» desactivado, mantén pulsado el botón izquierdo sobre cualquier zona vacía o el cuerpo del widget para arrastrarlo libremente a cualquier punto del escritorio (incluidos los bordes de la pantalla o sobre la barra de tareas).
- **Evasión en pantalla completa y superposición de FPS en juegos**: Cuando un widget está en la capa **Superior** (`Layer = 0`) y en el mismo monitor se ejecuta una aplicación a pantalla completa que no sea un juego (vídeo a pantalla completa, presentaciones, etc.), el widget se oculta silenciosamente; cuando entra un **juego a pantalla completa** en primer plano, los widgets en capa superior permanecen visibles para mostrar FPS y métricas de hardware en tiempo real.
- **Configuración y exportación de captura en un clic**: En el submenú **Más** del menú contextual de cada widget encontrarás **Configuración** (acceso directo al JSON de la instancia actual) y **Exportar -> Exportar como PNG / Copiar al portapapeles** (tarjeta transparente WYSIWYG y composición con el fondo del escritorio), además de **Actualizar** al final para recargar la configuración en caliente.
