# Configuración y personalización avanzada

## 1. Estructura del directorio de configuración

De forma predeterminada, las configuraciones de usuario se almacenan en AppData itinerante de Windows:

```text
%APPDATA%\DeskMonitor\
├── app.json                    # Configuración global (ConfigVersion, autoarranque, idioma, unidades, etc.)
├── backups\                    # Instantáneas automáticas guardadas antes de migraciones de esquema de configuración
├── datasets\                   # Archivos de configuración de conjuntos de datos
│   ├── windows_local_1.json
│   └── linux_ssh_*.json
├── widgets\                    # Configuraciones por instancia de widget y recursos personalizados
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   └── Table_1.json
└── log\                        # Registros de ejecución (app.log) e informes de fallos (crash.log)
```

> [!TIP]
> Para configuraciones portables o aislamiento de múltiples perfiles, establece la variable de entorno `MONITOR_CONFIG_DIR` en cualquier directorio antes de iniciar DeskMonitor. Todos los archivos de configuración, conjuntos de datos, widgets y registros se leerán y escribirán desde esa ruta.

---

## 2. Sistema global de unidades (Bandeja -> Settings -> Units)

DeskMonitor ofrece dos estilos de formato además de un interruptor independiente de bits por segundo:

- **Compact (predeterminado)**: Formato ultracorto de bajo consumo visual (por ejemplo, `1.2M/s`, `850K`).
- **Standard**: Formato completo con unidad de bytes (por ejemplo, `1.2 MB/s`, `850 KB`).
- **Velocidad de red en bits (casilla independiente)**: Cambia **únicamente las velocidades de red** a tasas de bits estilo ISP (`Mbps` / `Kbps`), mientras que el rendimiento del disco y el tráfico acumulado permanecen en unidades de bytes.

---

## 3. Soporte multiidioma

Incluye **9 configuraciones regionales completas de interfaz y esquema**, intercambiables en vivo desde la bandeja **Settings -> Language**:

- Chino simplificado (`zh-CN`)
- Chino tradicional (`zh-TW`)
- Inglés (`en-US`)
- Japonés (`ja-JP`)
- Coreano (`ko-KR`)
- Ruso (`ru-RU`)
- Alemán (`de-DE`)
- Español (`es-ES`)
- Portugués (`pt-BR`)

Cambiar de idioma actualiza inmediatamente todos los menús, los encabezados renderizados y las URI de `$schema` guardadas en los archivos de configuración JSON.

---

## 4. JSON Schema IntelliSense y estilo personalizado

Cada vez que abres **Config** en un widget o conjunto de datos, DeskMonitor escribe la URI `$schema` localizada al principio del archivo JSON. Al abrirlo en VS Code o editores modernos se habilita el autocompletado, las sugerencias de enumeraciones y las descripciones de campos.

Opciones clave de personalización avanzada:

- **Anclaje a los bordes de la pantalla**: Usa `Left` / `Right` y `Top` / `Bottom` (en píxeles lógicos de 96 DPI) en lugar de coordenadas fijas `PosX` / `PosY` para que los widgets sigan anclados limpiamente aunque cambie el ancho del texto.
- **Imagen de fondo personalizada**: Configura `BackgroundImage` (ruta absoluta o relativa a `widgets/` o al directorio del plugin), `BackgroundImageMode` (`cover` / `contain` / `stretch` / `center`) y `BackgroundImageOpacity`.
- **Árbol declarativo personalizado `Layout`**: Agrega `"Layout": { ... }` en JSON para sobrescribir el diseño de dibujo sin escribir C++. Consulta la [Especificación de diseño declarativo](../dev/declarative-layout.md).
