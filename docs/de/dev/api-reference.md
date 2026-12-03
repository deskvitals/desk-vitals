# WidgetSdk API-Referenz

Zusammenfassung der wichtigsten C++-Schnittstellen und Hilfsklassen für die native Plugin-Entwicklung (vollständige Definitionen siehe Header in `include/`).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

Empfohlene Basisklasse für alle nativen Plugins.

### Lebenszyklus- & Rendering-Hooks

| Methode | Beschreibung |
| :--- | :--- |
| `void Redraw() override` | **Erforderlich**. Mit `ShouldSkipRender()` absichern, anschließend zwischen `BeginLayeredFrame()` und `CommitLayeredFrame()` zeichnen |
| `void OnInitialized() override` | Wird einmalig aufgerufen, sobald die Konfiguration geladen und das Win32-/DComp-Fenster erstellt wurde |
| `void OnRefresh() override` | Wird aufgerufen, wenn der Benutzer auf **Refresh** klickt und die JSON-Konfiguration neu geladen wird |
| `void OnDatasetUpdated(const std::string& datasetId) override` | Wird im Haupt-UI-Thread aufgerufen, wenn eine Datenquelle aktualisiert wird; vor dem Aufruf von `Redraw()` nach der Ziel-`datasetId` filtern |
| `void OnHostStateChanged() override` | Wird ausgelöst, wenn sich globale Sprache, Einheitenstil oder verfügbare Datenquellen ändern |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | Liefert Fallback-Fensterposition und -größe, wenn keine Konfigurationskoordinaten vorliegen |

### Konfigurationspersistenz & bedarfsgesteuerte Abonnements

| Methode | Beschreibung |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | Wird nach dem Laden von Standard-`config.json` und Benutzerkonfigurations-JSON aufgerufen, um benutzerdefinierte Schlüssel einzulesen |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | Wird innerhalb von `SaveWidgetConfig()` aufgerufen, um benutzerdefinierte Schlüssel zu serialisieren |
| `std::string GetConfigSchemaName() const override` | Fallback-Dateiname für das globale Schema, wenn kein Plugin-lokales `schemas/` vorhanden ist (Standard `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | Wird von `SyncDatasetSubscriptions()` aufgerufen; melden Sie benötigte `MetricField`-Bitmasken über `dm.UpdateSubscription(...)` |

### Menüerweiterungen, Symbole & Lokalisierung

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Fügt Optionsfelder, Kontrollkästchen, Untermenüs und Lambdas in Kontext- und Tray-Menüs ein, ohne Win32-Befehls-IDs verwalten zu müssen.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: Geben Sie `true` zurück und zeichnen Sie ein `sizePx × sizePx`-Vektorsymbol, um ein eigenes Tray-Symbol für Ihre Plugin-Gruppe anzuzeigen.
- **`std::wstring Tr(const std::string& key) const`**: Löst `<WidgetId>.<key>` aus der Datei `lang/<code>.json` des Plugins auf.

### Zeichenhilfen

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: Übernimmt sanfte Größeninterpolation und öffnet einen doppelt gepufferten GDI+-`Graphics*`-Kontext.
- **`DrawWidgetBackground(...)`**: Rendert abgerundete Kartenverläufe, Rahmen, `OpacityMode` und `BackgroundImage`.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: Überträgt automatisch entweder an DirectComposition (`WS_CHILD`-Hintergrundbildebene) oder an `UpdateLayeredWindow` (`WS_POPUP`).

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

Verfügbar über `m_host->GetDatasetManager()`:

- `std::vector<DatasetDescriptor> ListDatasets() const`: Zählt lokale und Remote-Datenquellen auf (`id`, `type`, `displayName`, `builtIn`, `enabled`, `configured`, `connected`, `active`, `intervalMs` usw.).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: Fragt Metadaten für eine einzelne Datenquelle ab.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: Liest den neuesten unveränderlichen Metrik-Schnappschuss.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: Deklariert benötigte `MetricField`-Flags (`fieldsMask == 0` meldet ab).
- `void ClearSubscriber(const std::string& subscriberKey)`: Löscht alle Abonnements dieses Abonnenten.

---

## 3. `Monitor::DatasetSnapshot` & `MetricField` (`Datasets/DatasetSnapshot.h`)

### `MetricField`-Bitmaske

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
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### Zusammenfassung der Schnappschuss-Felder

- **Status & Fähigkeiten**: `datasetId`, `enabled`, `configured`, `connected`, `hasData`, `supportedFields` (prüfen mit `snap.Supports(MetricField::Gpu)`), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuClockMhz`, `cpuPowerWatts`.
- **RAM / Disk**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `topDiskProcesses` (`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **Netzwerk & Verkehr pro Prozess**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses` (`std::vector<ProcessNetworkItem>`).

---

## 4. Weitere nützliche Hilfsklassen

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): Bietet `ExecuteHostCommand("telemetry.reset_session")` / `"telemetry.reset_disk_session"`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal`, `NotifyWidgetStateChanged` und `RequestMemoryTrim`.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): Stellt `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` und `CreateRoundedRectanglePath` bereit.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): Stellt `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume` (beachtet globale Compact-/Standard-/Bits-Einstellungen) und `FormatTimeSpan` bereit.
