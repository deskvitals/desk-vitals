# Arquitectura y resumen del SDK

DeskMonitor emplea una arquitectura desacoplada de **"Micro-Host + WidgetSdk compartido + DLL de plugin dinámico"** para que los widgets de escritorio de terceros puedan compilarse, distribuirse y actualizarse de forma independiente sin recompilar la aplicación anfitriona.

---

## 1. Capas de módulos

| Módulo | Artefacto | Responsabilidades |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + `include/` y `lib/` públicos | Exporta clases base de widgets (`BaseWidget`), host de ventana (`FloatingWindowHost`), renderizadores GDI+/DComp (`LayeredCanvas`/`RenderHelper`), primitivas declarativas JSON (`Primitives`), árbol de menús (`MenuTree`/`MenuBuilder`), localización (`I18n`) y contratos de conjuntos de datos (`IDatasetManager`/`DatasetSnapshot`) |
| **DeskMonitor Host** | `DeskMonitor.exe` | Gestión de instancia única, controlador de bandeja, descubrimiento de plugins (`WidgetLoader`), orquestación de telemetría (`TelemetryEngine`/`DatasetManager`) y detección de pantalla completa (`ScreenDetector`) |
| **Widget Plugin** | `widgets/<Id>/<Entry>.dll` | DLL independiente en C++20 que implementa renderizado personalizado, submenús y suscripciones a conjuntos de datos bajo demanda |

---

## 2. Convención del directorio de plugins

Al iniciarse, `WidgetLoader` escanea `widgets/<WidgetId>/` junto a `DeskMonitor.exe`. Cada carpeta de plugin requiere al menos `widget.json` y la DLL de entrada:

```text
widgets/
└── MyWidget/
    ├── widget.json              # Obligatorio: manifiesto del plugin (id / entry / multiple, etc.)
    ├── MyWidget.dll             # Obligatorio: DLL compilada del plugin
    ├── config.json              # Opcional: configuración predeterminada de fábrica
    ├── lang/                    # Opcional: traducciones por widget (<code>.json)
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # Opcional: esquemas JSON de configuración del widget
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### Campos del manifiesto `widget.json`

```json
{
  "id": "MyWidget",
  "name": "My Custom Widget",
  "version": "1.0.0",
  "author": "Your Name",
  "entry": "MyWidget.dll",
  "enabled": true,
  "multiple": false,
  "description": "Short plugin description"
}
```

- `id`: ID único del plugin, usado también como espacio de nombres de traducción (`I18n::T("<WidgetId>", key)`) y prefijo del archivo de configuración del usuario.
- `entry`: Nombre del archivo DLL del plugin.
- `enabled`: Controla si el host carga este plugin.
- `multiple`:
  - `false` (instancia única): Configuración almacenada en `%APPDATA%\DeskMonitor\widgets\<WidgetId>.json`; se exporta mediante `DECLARE_WIDGET_PLUGIN`.
  - `true` (multiinstancia): Admite crear y eliminar instancias desde el menú de la bandeja; configuración almacenada en `widgets\<WidgetId>_<InstanceId>.json`; se exporta mediante `DECLARE_MULTI_WIDGET_PLUGIN`.

---

## 3. Contrato C-ABI (`WIDGET_API_VERSION = 105`)

Los plugins exportan puntos de entrada C-ABI mediante las macros de `IWidgetHost.h` para garantizar comprobaciones de compatibilidad binaria y una destrucción segura:

- `uint32_t GetWidgetApiVersion()`: Actualmente `105`. Verificado por `WidgetLoader` antes de la instanciación.
- `IWidget* CreateWidget(IWidgetHost* host)`: Crea un widget de instancia única.
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`: Crea un widget multiinstancia con el `instanceId` asignado por el host (por ejemplo, `"1"`, `"2"`).
- `void DestroyWidget(IWidget* widget)`: Destruye el widget mientras el anclaje de referencia del módulo (`GetModuleHandleExW`) evita descargas prematuras.

---

## 4. Ciclo de vida del widget

1. **Construcción**: Almacena únicamente `host` e `instanceId`; no crees ventanas Win32 ni invoques métodos virtuales en el constructor.
2. **`Initialize(const WidgetMetadata& meta)` en dos fases**:
   - `BaseWidget` carga el archivo `config.json` predeterminado, superpone la configuración del usuario, resuelve coordenadas iniciales seguras, crea la ventana en capas/DComp, invoca `OnInitialized()`, llama a `SyncDatasetSubscriptions()` y pinta el primer `Redraw()`.
3. **Tiempo de ejecución**:
   - El host despacha `OnDatasetUpdated(const std::string& datasetId)` en el hilo de interfaz cuando se actualizan los conjuntos de datos suscritos.
   - `OnHostStateChanged()` se dispara cuando cambian el idioma, las unidades globales o los conjuntos de datos.
   - Al seleccionar **Refresh**, se recarga la configuración JSON y se llama a `OnRefresh()`.
4. **Destrucción**: Cancela la suscripción a todos los campos de conjuntos de datos, destruye la ventana y libera limpiamente las superficies GDI+/DComp.
