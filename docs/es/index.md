# Documentación de DeskMonitor

> Monitor de escritorio nativo Win32 / C++20 ligero para hardware, red y servidores remotos, con extensiones de plugins dinámicos y diseños declarativos en JSON.

**Idioma / Language**: [简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · [日本語](../ja/index.md) · [한국어](../ko/index.md) · [Deutsch](../de/index.md) · Español · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## Aspectos destacados

- **Huella nativa ultraligera**: Construido directamente sobre la API Win32 y ventanas en capas GDI+ (con DirectComposition bajo demanda para la capa de fondo de pantalla), manteniendo el uso de memoria física en reposo alrededor de 1–2 MB.
- **Telemetría bajo demanda**: Cada widget reporta únicamente los campos que muestra actualmente (máscara de bits `MetricField`). Los recolectores y flujos SSH se suspenden o desconectan automáticamente cuando no existen suscriptores activos.
- **Orquestación híbrida multifuente**: Incluye la fuente de telemetría local de Windows integrada y admite agregar cualquier cantidad de flujos SSH remotos de Linux (`linux.ssh`).
- **Ecosistema de plugins modular**: Incluye los widgets integrados `Status`, `Traffic`, `Disk`, `Table` y `Booster`, además de un kit de desarrollo C++20 independiente (`WidgetSdk`).
- **9 idiomas integrados y esquemas JSON**: Incluye paquetes de localización en `zh-CN`, `zh-TW`, `en-US`, `ja-JP`, `ko-KR`, `ru-RU`, `de-DE`, `es-ES` y `pt-BR`, además de IntelliSense `$schema` para editores.

---

## Índice de documentación

### Guía de usuario

- [Inicio rápido](./guide/quick-start.md) — Requisitos del sistema, menú de la bandeja, primer inicio y controles diarios
- [Widgets integrados](./guide/widgets.md) — Status, Traffic, Disk, Tabla general, Memory Booster, capas de ventana y apariencia
- [Gestión de conjuntos de datos](./guide/datasets.md) — Recolector local de Windows, configuración remota de Linux SSH, intervalos de sondeo y solución de problemas
- [Configuración y personalización](./guide/configuration.md) — Estructura del directorio de configuración, unidades globales, JSON Schema IntelliSense y `Layout` personalizado

### Guía para desarrolladores de plugins

- [Arquitectura y resumen del SDK](./dev/architecture.md) — Diseño por capas, descubrimiento de plugins, ciclo de vida y contrato C-ABI
- [Inicio rápido de plugins](./dev/quick-start-plugin.md) — Crea, compila y depura tu primera DLL de plugin con `WidgetPlugin.cmake`
- [Referencia de la API de WidgetSdk](./dev/api-reference.md) — Referencia de `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder` e `I18n`
- [Especificación de diseño declarativo](./dev/declarative-layout.md) — Sintaxis JSON de primitivas sin código y enlaces de métricas de `RenderContext`
