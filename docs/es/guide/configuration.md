# Configuración y personalización avanzada

## 1. Ubicación de los archivos de configuración

De forma predeterminada, los datos del usuario se almacenan de manera persistente en el directorio de configuración del sistema (`%APPDATA%\DeskVitals\` en Windows y `~/Library/Application Support/DeskVitals/` en macOS):

```text
%APPDATA%\DeskVitals\
├── app.json                    # Configuración global (ConfigVersion, inicio automático, idioma, estilo de unidades, etc.)
├── backups\                    # Copias de seguridad automáticas guardadas antes de actualizar la versión de configuración
├── datasets\                   # Directorio de archivos de configuración de conjuntos de datos
│   ├── windows_local_1.json    # En macOS: macos_local_1.json
│   ├── linux_ssh_*.json
│   └── macos_ssh_*.json
├── widgets\                    # Configuraciones por instancia de widget y recursos personalizados
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   ├── Table_1.json
│   ├── Booster_1.json
│   └── Clock_1.json
└── log\                        # Registros diarios de ejecución (app-YYYY-MM-DD.log, retención automática de 30 días) e informes de fallos (crash.log)
```

> [!TIP]
> Para instalaciones portables o aislamiento de múltiples entornos, define la variable de entorno `DESKVITALS_CONFIG_DIR` apuntando a cualquier directorio personalizado antes de iniciar la aplicación; el programa leerá y escribirá `app.json`, `datasets/`, `widgets/` y `log/` exclusivamente en ese directorio.

---

## 2. Reglas globales de unidades (Bandeja -> Ajustes -> Unidades)

Para combinar una lectura limpia con precisión profesional, las unidades globales ofrecen dos niveles de formato más un interruptor independiente para la velocidad de red:

- **Compacto (estilo predeterminado)**: Formato breve y de mínimo espacio visual (por ejemplo, `1.2M/s`, `850K`).
- **Estándar**: Unidades completas estándar en bytes (por ejemplo, `1.2 MB/s`, `850 KB`).
- **Velocidad de red en bits (casilla independiente)**: Al activarla, cambia únicamente la **velocidad de red** a tasas de bits habituales de operadores (`Mbps` / `Kbps`), mientras que la velocidad de lectura/escritura de disco y el volumen acumulado de tráfico conservan el formato en bytes.

---

## 3. Soporte multiidioma

Actualmente incluye **9 idiomas integrados para la interfaz y los Schema**, intercambiables al instante desde Bandeja **Ajustes -> Idioma**:

- 简体中文 (`zh-CN`)
- 繁體中文 (`zh-TW`)
- English (`en-US`)
- 日本語 (`ja-JP`)
- 한국어 (`ko-KR`)
- Русский (`ru-RU`)
- Deutsch (`de-DE`)
- Español (`es-ES`)
- Português (`pt-BR`)

Al cambiar de idioma, los menús de los widgets, los encabezados renderizados y la ruta `$schema` que se escribe automáticamente al guardar la configuración se actualizan de forma sincronizada al idioma seleccionado.

---

## 4. JSON Schema IntelliSense y apariencia personalizada

Al abrir **Más -> Configuración** desde el menú contextual de un widget, la primera línea del archivo se vincula automáticamente al `$schema` local correspondiente (como `schemas/es-ES.schema.json` o `widget-base.schema.json`). Al abrirlo en editores modernos como VS Code obtendrás sugerencias de valores enumerados, validación de tipos y descripciones localizadas de los campos.

Entre las capacidades habituales de personalización avanzada destacan:

- **Anclaje a los bordes de la pantalla**: Utiliza `Left` / `Right` y `Top` / `Bottom` (en píxeles lógicos de 96 DPI) en lugar de `PosX` / `PosY` fijos. Cuando el contenido del widget se ensanche o estreche dinámicamente, el borde anclado permanecerá firme sin desplazarse.
- **Imagen de fondo personalizada**: Configura `BackgroundImage` (admite ruta absoluta o relativa a `widgets/` o al directorio del plugin), `BackgroundImageMode` (`cover` / `contain` / `stretch` / `center`) y `BackgroundImageOpacity`.
- **Árbol declarativo personalizado `Layout`**: Añade `"Layout": { ... }` en la configuración para controlar el diseño de dibujo del widget mediante JSON puro; consulta los detalles en la [Especificación de diseño declarativo](../dev/declarative-layout.md).
