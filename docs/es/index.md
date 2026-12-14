# Documentación de DeskVitals

> Panel ligero y nativo en C++20 multiplataforma (Windows 10/11 y macOS 13+) para monitoreo de hardware, red, disco y servidores remotos en el escritorio, con extensiones de plugins dinámicos y diseños declarativos de primitivas.

**Idioma / Language**: [简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · [日本語](../ja/index.md) · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · Español · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## Aspectos destacados

- **Ligereza nativa y mínima memoria residente**: En Windows se basa en la API Win32 y ventanas en capas GDI+ (con carga bajo demanda de DirectComposition), y en macOS en AppKit + CoreGraphics nativos; emplea EMI nativo para la potencia de CPU (cero residencia de `pdh.dll`) y una política estrictamente mutuamente excluyente entre `NvAPI` y `NVML` en NVIDIA, logrando un consumo predeterminado de memoria física residente sumamente bajo.
- **Telemetría bajo demanda y soporte de hardware multivendedor**: Todos los widgets informan al conjunto de datos qué campos muestran actualmente (máscara de bits `MetricField`), suspendiendo o desconectando automáticamente los recolectores sin suscriptores activos; compatible con GPU NVIDIA / AMD / Intel, FPS de juegos mediante ETW ligero en proceso y estrategia dual para temperatura de CPU en Windows (ACPI sin controladores + PawnIO opcional en la versión de descarga directa).
- **Orquestación híbrida multifuente (`libssh2` integrado)**: Incluye fuentes de datos locales para Windows y macOS, y permite añadir cualquier número de flujos SSH remotos de Linux / macOS mediante `libssh2` integrado en proceso (cero subprocesos externos de `ssh.exe`).
- **Seis widgets integrados y ecosistema independiente de plugins**: Incluye los seis widgets integrados `Status` (Estado), `Traffic` (Tráfico), `Disk` (Disco), `Table` (Resumen), `Booster` (Acelerador de memoria) y `Clock` (Reloj de escritorio) —todos con exportación con un clic a PNG o al portapapeles—, además del kit de desarrollo multiplataforma en C++20 `WidgetSdk`.
- **Multilingüe y Schema listos para usar**: Incluye 9 idiomas integrados (简体中文, 繁體中文, English, 日本語, 한국어, Русский, Deutsch, Español y Português) junto con validación y sugerencias mediante JSON Schema local.

---

## Índice de documentación

### Guía de usuario

- [Inicio rápido](./guide/quick-start.md) — Requisitos del sistema, estructura del menú de bandeja, primer inicio, exportación de capturas y uso diario
- [Widgets integrados](./guide/widgets.md) — Status, Traffic, Disk, Table, Booster y Clock, avisos de sensores no disponibles y comportamiento de capas
- [Gestión de conjuntos de datos](./guide/datasets.md) — Estrategia de telemetría de hardware local (incluyendo temperatura de CPU y PawnIO opcional), conexión remota Linux / macOS SSH y solución de problemas
- [Configuración y personalización](./guide/configuration.md) — Directorio de configuración multiplataforma, registros diarios con retención de 30 días, sistema global de unidades, IntelliSense con JSON Schema y `Layout` personalizado

### Guía para desarrolladores de plugins

- [Arquitectura y resumen del SDK](./dev/architecture.md) — Diseño por capas, descubrimiento de plugins, ciclo de vida y contrato C-ABI
- [Inicio rápido de plugins](./dev/quick-start-plugin.md) — Crea, compila y depura tu primera DLL de plugin con `WidgetPlugin.cmake`
- [Referencia de la API de WidgetSdk](./dev/api-reference.md) — Referencia de `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder` e `I18n`
- [Especificación de diseño declarativo](./dev/declarative-layout.md) — Sintaxis JSON de primitivas sin compilación y enlaces de métricas de `RenderContext`
