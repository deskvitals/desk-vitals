# Inicio rápido

## Requisitos del sistema

- **SO**: Windows 10 (versión 1703 o posterior, x64) o Windows 11 (x64).
- **Dependencia de SSH remoto**: Cliente OpenSSH integrado en Windows 10 1809+ (`C:\Windows\System32\OpenSSH\ssh.exe`) o cualquier `ssh.exe` disponible en `PATH`.
- **Monitoreo de FPS en juegos (opcional)**: Carga dinámicamente NVIDIA FrameView SDK (`FvSDK_x64.dll`) bajo demanda solo cuando se detecta un juego en pantalla completa y la visualización de FPS está activada.

## Primer inicio y menú de la bandeja

Tras iniciar `DeskMonitor.exe`, no aparece ninguna ventana principal intrusiva. La aplicación permanece discretamente en la bandeja del sistema y carga los widgets de escritorio habilitados.

Haz clic derecho en el icono de la bandeja para acceder a tres secciones del menú de arriba a abajo:

1. **Grupos de widgets (por tipo de plugin)**
   - Lista los tipos de widgets disponibles directamente en el nivel superior (como **Status**, **Traffic**, **Disk**, **Table**, **Booster**).
   - Las instancias de widgets visibles muestran un punto verde de estado a la izquierda; dentro de cada submenú multiinstancia puedes administrar instancias, alternar visibilidad, vincular conjuntos de datos o hacer clic en **New** para crear otra instancia.
   - Hacer **doble clic en el icono de la bandeja** restaura la visibilidad de todos los widgets cargados a la vez.
2. **Gestión de conjuntos de datos (Datasets)**
   - Muestra indicadores de estado en vivo para los conjuntos de datos locales y remotos de Linux SSH (punto verde = activo y conectado, punto gris = inactivo/desconectado, icono hueco deshabilitado = deshabilitado, sin punto = host aún no configurado).
   - Permite alternar **Enable**, abrir configuraciones JSON, cambiar intervalos de sondeo, actualizar manualmente o agregar **New -> Linux (SSH)**.
3. **Ajustes globales (Settings / Licensing / Exit)**
   - **Auto-start**: Se inicia automáticamente al iniciar sesión en Windows mediante `HKCU\...\Run`.
   - **Restart**: Reinicia limpiamente el host y todos los plugins cargados.
   - **Language**: Cambia en tiempo real el idioma de la interfaz y de los archivos `$schema` generados entre 9 configuraciones regionales.
   - **Units**: Cambia el formato global de velocidad/tráfico (Compact / Standard / velocidad en bits).
   - **Logs**: Abre el directorio de registros (`app.log` / `crash.log`).

## Interacciones comunes

- **Arrastrar para mover**: Cuando **Click-Through** está desactivado, arrastra el cuerpo de cualquier widget para colocarlo en cualquier lugar del escritorio, los bordes de la pantalla o la barra de tareas (cuando está configurado en **Topmost**).
- **Evasión automática en pantalla completa**: Cuando un widget está en la capa **Topmost** (`Layer = 0`) y se ejecuta una aplicación o juego en pantalla completa en el mismo monitor, se oculta automáticamente y pausa el renderizado, restaurándose al salir de pantalla completa.
- **Actualización por widget**: Cada menú contextual de widget incluye **Refresh** justo encima de **More** para que las ediciones externas en la configuración JSON surtan efecto de inmediato.
