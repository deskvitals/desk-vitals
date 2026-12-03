# Architektur & SDK-Übersicht

DeskMonitor verwendet eine entkoppelte Architektur aus **„Mikro-Host + gemeinsamem WidgetSdk + dynamischer Plugin-DLL“**, sodass Desktop-Widgets von Drittanbietern unabhängig gebaut, ausgeliefert und aktualisiert werden können, ohne die Host-Anwendung neu kompilieren zu müssen.

---

## 1. Modulschichten

| Modul | Artefakt | Zuständigkeiten |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + öffentliches `include/` & `lib/` | Exportiert Widget-Basisklassen (`BaseWidget`), Fenster-Host (`FloatingWindowHost`), GDI+/DComp-Renderer (`LayeredCanvas`/`RenderHelper`), deklarative JSON-Primitive (`Primitives`), Menübaum (`MenuTree`/`MenuBuilder`), Lokalisierung (`I18n`) und Datenquellen-Verträge (`IDatasetManager`/`DatasetSnapshot`) |
| **DeskMonitor Host** | `DeskMonitor.exe` | Einzelinstanz-Verwaltung, Tray-Controller, Plugin-Erkennung (`WidgetLoader`), Telemetrie-Orchestrierung (`TelemetryEngine`/`DatasetManager`) und Vollbilderkennung (`ScreenDetector`) |
| **Widget Plugin** | `widgets/<Id>/<Entry>.dll` | Eigenständige C++20-DLL zur Implementierung benutzerdefinierter Darstellung, Untermenüs und bedarfsgesteuerter Datenquellen-Abonnements |

---

## 2. Konvention für Plugin-Verzeichnisse

Beim Start scannt `WidgetLoader` den Ordner `widgets/<WidgetId>/` neben `DeskMonitor.exe`. Jeder Plugin-Ordner benötigt mindestens `widget.json` und die Einstiegs-DLL:

```text
widgets/
└── MyWidget/
    ├── widget.json              # Erforderlich: Plugin-Manifest (id / entry / multiple usw.)
    ├── MyWidget.dll             # Erforderlich: kompilierte Plugin-DLL
    ├── config.json              # Optional: Standard-Werkskonfiguration
    ├── lang/                    # Optional: Widget-spezifische Übersetzungen (<code>.json)
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # Optional: JSON-Schemas für Widget-Konfiguration
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### Manifest-Felder in `widget.json`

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

- `id`: Eindeutige Plugin-ID, dient gleichzeitig als Übersetzungs-Namespace (`I18n::T("<WidgetId>", key)`) und Präfix für Benutzerkonfigurationsdateien.
- `entry`: Dateiname der Plugin-DLL.
- `enabled`: Steuert, ob der Host dieses Plugin lädt.
- `multiple`:
  - `false` (Einzelinstanz): Konfiguration gespeichert unter `%APPDATA%\DeskMonitor\widgets\<WidgetId>.json`; Export über `DECLARE_WIDGET_PLUGIN`.
  - `true` (Mehrfachinstanz): Unterstützt das Erstellen/Löschen von Instanzen über das Tray-Menü; Konfiguration gespeichert unter `widgets\<WidgetId>_<InstanceId>.json`; Export über `DECLARE_MULTI_WIDGET_PLUGIN`.

---

## 3. C-ABI-Vertrag (`WIDGET_API_VERSION = 105`)

Plugins exportieren C-ABI-Einstiegspunkte über Makros aus `IWidgetHost.h`, um Binärkompatibilitätsprüfungen und einen sicheren Abbau zu gewährleisten:

- `uint32_t GetWidgetApiVersion()`: Aktuell `105`. Wird vor der Instanziierung von `WidgetLoader` geprüft.
- `IWidget* CreateWidget(IWidgetHost* host)`: Erstellt ein Einzelinstanz-Widget.
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`: Erstellt ein Mehrfachinstanz-Widget mit der vom Host zugewiesenen `instanceId` (z. B. `"1"`, `"2"`).
- `void DestroyWidget(IWidget* widget)`: Zerstört das Widget, während eine Modulreferenz-Fixierung (`GetModuleHandleExW`) vorzeitiges Entladen verhindert.

---

## 4. Widget-Lebenszyklus

1. **Konstruktion**: Speichern Sie nur `host` und `instanceId`; erstellen Sie im Konstruktor keine Win32-Fenster und rufen Sie keine virtuellen Methoden auf.
2. **Zweiphasiges `Initialize(const WidgetMetadata& meta)`**:
   - `BaseWidget` lädt die Standard-`config.json`, überlagert sie mit der Benutzerkonfiguration, bestimmt sichere Startkoordinaten, erstellt das geschichtete/DComp-Fenster, ruft `OnInitialized()` auf, ruft `SyncDatasetSubscriptions()` auf und zeichnet das erste `Redraw()`.
3. **Laufzeit**:
   - Der Host verteilt `OnDatasetUpdated(const std::string& datasetId)` im UI-Thread, sobald abonnierte Datenquellen aktualisiert werden.
   - `OnHostStateChanged()` wird ausgelöst, wenn sich Sprache, globale Einheiten oder Datenquellen ändern.
   - Die Auswahl von **Refresh** lädt die JSON-Konfiguration neu und ruft `OnRefresh()` auf.
4. **Abbau**: Meldet alle Datenquellen-Felder ab, zerstört das Fenster und gibt GDI+/DComp-Oberflächen sauber frei.
