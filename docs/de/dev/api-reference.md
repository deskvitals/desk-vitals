# WidgetSdk API-Referenz

Dieses Dokument fasst die wichtigsten SDK-Schnittstellen und Konventionen für die Entwicklung nativer C++-Plugins zusammen (vollständige Definitionen siehe Header-Dateien unter `include/`).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Es wird empfohlen, dass alle Plugins direkt von `BaseWidget` erben.

### Häufige Lebenszyklus- & Rendering-Hooks (zum Überschreiben)

| Methode | Beschreibung |
| :--- | :--- |
| `void Redraw() override` | **Erforderlich**. Im ersten Schritt `ShouldSkipRender()` aufrufen, um den ausgeblendeten Zustand zu überspringen, anschließend per `BeginLayeredFrame()` -> Zeichnen -> `CommitLayeredFrame()` einen transparenten geschichteten Frame oder eine DirectComposition-Oberfläche übertragen |
| `void OnInitialized() override` | Wird ausgelöst, nachdem `Initialize` die Konfiguration geladen und das Fenster erstellt hat |
| `void OnRefresh() override` | Wird ausgelöst, wenn der Benutzer im Menü auf **Aktualisieren** klickt und die JSON-Konfiguration neu eingelesen wurde |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Wird im Host-Hauptthread ausgelöst, sobald eine Datenquelle aktualisiert wurde; das Widget sollte zunächst prüfen, ob `datasetId` relevant ist, bevor neu gezeichnet wird |
| `void OnHostStateChanged() override` | Wird bei Änderungen von Sprache, globalen Einheiten oder dem Hinzufügen/Ändern/Entfernen von Datenquellen ausgelöst |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Liefert Standardposition und -größe des Fensters, wenn weder explizite Koordinaten noch Randanker konfiguriert sind |

### Konfigurationspersistenz & bedarfsgesteuerte Abonnements

| Methode | Beschreibung |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Wird nacheinander nach dem Einlesen der Standard-`config.json` und der Benutzer-JSON aufgerufen, um eigene Felder zu laden |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Wird beim Zurückschreiben über `SaveWidgetConfig()` aufgerufen, um eigene Felder zu speichern |
| `std::string GetConfigSchemaName() const override` | Globaler Fallback-Schema-Dateiname, falls kein Plugin-lokales `schemas/`-Verzeichnis existiert (Standard `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Wird beim Aktivieren, Aktualisieren oder Ändern der Konfiguration von `SyncDatasetSubscriptions()` aufgerufen; meldet benötigte `MetricField`-Bitmasken über `dm.UpdateSubscription(...)` |

### Menüerweiterungen, Symbole & Mehrsprachigkeit

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Injiziert Optionsfelder, Kontrollkästchen, Untermenüs und Callbacks per `MenuBuilder` in das Widget-Kontextmenü und Tray-Untermenü, ohne Win32-Befehls-IDs manuell verwalten zu müssen.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: Gibt `true` zurück und zeichnet ein `sizePx × sizePx`-Vektorsymbol, sodass die oberste Tray-Menüebene ein eigenes Symbol für das Widget anzeigt.
- **`std::wstring Tr(const std::string& key) const`**: Setzt automatisch `<WidgetId>.<key>` zusammen und liest den Übersetzungstext aus der Plugin-eigenen Datei `lang/<code>.json`.

### Zeichenhilfen

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: Synchronisiert automatisch sanfte Größenübergänge und öffnet einen doppelt gepufferten GDI+-Zeichenkontext (inklusive aktivierter ClearType-Textkantenglättung).
- **`DrawWidgetBackground(...)`**: Verarbeitet einheitlich Hintergrundverläufe, abgerundete Rahmen, `OpacityMode`-Transparenz und `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: Verzweigt automatisch entsprechend `WS_CHILD` (Desktop-Hintergrund via DComp) oder `WS_POPUP` (`UpdateLayeredWindow`), um den Frame darzustellen.

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Über `m_host->GetDatasetManager()` erreichbar:

- `std::vector<DatasetDescriptor> ListDatasets() const`: Listet Zusammenfassungen der lokalen und aller Remote-Datenquellen auf (`id`, `type`, `displayName`, `configured`, `connected`, `active`, `intervalMs` usw.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: Fragt Metadaten einer bestimmten Datenquelle ab.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: Liest den aktuellen schreibgeschützten Metrik-Schnappschuss.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: Deklariert die aktuelle Vereinigungsmenge abonnierter Felder; `fieldsMask == 0` hebt die Bindung an diese Quelle auf.
- `void ClearSubscriber(const std::string& subscriberKey)`: Löscht alle Abonnements dieses Widgets über alle Datenquellen hinweg.

---

## 3. `Monitor::DatasetSnapshot` & `MetricField` (`Datasets/DatasetSnapshot.h`)

### Bedarfsgesteuerte `MetricField`-Bitmaske

```cpp
MetricField::None        // 0
MetricField::Cpu         // 1 << 0
MetricField::Ram         // 1 << 1
MetricField::Disk        // 1 << 2
MetricField::Net         // 1 << 3
MetricField::Gpu         // 1 << 4
MetricField::Fps         // 1 << 5
MetricField::ProcessNet  // 1 << 6
MetricField::DiskIo      // 1 << 7
MetricField::ProcessDisk // 1 << 8
MetricField::GpuPower    // 1 << 9 (unabhängig von Gpu; für bedarfsgesteuertes NVML-Umschalten zur Vermeidung dauerhafter Speicherbelegung)
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### Zusammenfassung häufiger `DatasetSnapshot`-Felder

- **Status & Fähigkeiten**: `datasetId`, `configured`, `connected`, `hasData`, `supportedFields` (prüfbar über `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuTempUnavailableReason` (`CpuTempUnavailableReason`: `None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`), `cpuClockMhz`, `cpuPowerWatts`, `cpuPowerUnavailable`.
- **RAM / Datenträger**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `procDiskRequiresRoot`, `diskVolumes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUnavailable`, `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Netzwerk & Prozessverkehr**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Weitere häufig genutzte Hilfsklassen

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): Unterstützt `ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal` (liefert stabile Nummerierungen für gleichnamige Widgets), `NotifyWidgetStateChanged` und `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): Stellt `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` und `CreateRoundedRectanglePath` bereit.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): Stellt `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (reagiert automatisch auf die globalen Kompakt-/Standard-/Bit-Einstellungen) und `FormatTimeSpan` bereit.
