# WidgetSdk API 레퍼런스

네이티브 플러그인 개발을 위한 주요 C++ 인터페이스와 헬퍼 요약입니다(전체 정의는 `include/`의 헤더를 참조하세요).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

모든 네이티브 플러그인에 권장되는 기본 클래스입니다.

### 수명 주기 및 렌더링 훅

| 메서드 | 설명 |
| :--- | :--- |
| `void Redraw() override` | **필수**. `ShouldSkipRender()`로 가드한 뒤 `BeginLayeredFrame()`과 `CommitLayeredFrame()` 사이에서 그립니다 |
| `void OnInitialized() override` | 설정이 로드되고 Win32/DComp 창이 생성된 직후 한 번 호출됩니다 |
| `void OnRefresh() override` | 사용자가 **Refresh**를 클릭하고 JSON 설정이 다시 로드될 때 호출됩니다 |
| `void OnDatasetUpdated(const std::string& datasetId) override` | 아무 데이터셋이나 새로 고쳐질 때 메인 UI 스레드에서 호출됩니다. `Redraw()`를 호출하기 전에 대상 `datasetId`로 필터링하세요 |
| `void OnHostStateChanged() override` | 전역 언어, 단위 스타일 또는 사용 가능한 데이터셋이 변경될 때 트리거됩니다 |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | 설정 좌표가 없을 때 대체 창 원점과 크기를 제공합니다 |

### 설정 영속성 및 온디맨드 구독

| 메서드 | 설명 |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | 기본 `config.json`과 사용자 설정 JSON을 로드한 후 사용자 지정 키를 읽기 위해 호출됩니다 |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | 사용자 지정 키를 직렬화하기 위해 `SaveWidgetConfig()` 내부에서 호출됩니다 |
| `std::string GetConfigSchemaName() const override` | 플러그인 로컬 `schemas/`가 없을 때 사용되는 대체 전역 스키마 파일 이름(기본값 `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | `SyncDatasetSubscriptions()`에 의해 호출됩니다. `dm.UpdateSubscription(...)`을 통해 필요한 `MetricField` 비트마스크를 보고하세요 |

### 메뉴 확장, 아이콘 및 로컬라이제이션

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Win32 명령 ID를 직접 관리하지 않고도 컨텍스트 메뉴와 트레이 메뉴에 라디오 옵션, 체크박스, 하위 메뉴 및 람다를 주입합니다.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: `true`를 반환하고 `sizePx × sizePx` 벡터 아이콘을 그리면 플러그인 그룹용 사용자 지정 트레이 아이콘이 표시됩니다.
- **`std::wstring Tr(const std::string& key) const`**: 플러그인의 `lang/<code>.json`에서 `<WidgetId>.<key>`를 조회합니다.

### 그리기 헬퍼

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: 부드러운 크기 보간을 처리하고 이중 버퍼링된 GDI+ `Graphics*` 컨텍스트를 엽니다.
- **`DrawWidgetBackground(...)`**: 둥근 카드 그라데이션, 테두리, `OpacityMode` 및 `BackgroundImage`를 렌더링합니다.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: DirectComposition(`WS_CHILD` 배경화면 레이어) 또는 `UpdateLayeredWindow`(`WS_POPUP`) 중 알맞은 대상으로 자동 커밋합니다.

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

`m_host->GetDatasetManager()`를 통해 가져옵니다:

- `std::vector<DatasetDescriptor> ListDatasets() const`: 로컬 및 원격 데이터셋을 열거합니다(`id`, `type`, `displayName`, `builtIn`, `enabled`, `configured`, `connected`, `active`, `intervalMs` 등).
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: 단일 데이터셋의 메타데이터를 조회합니다.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: 최신 불변 지표 스냅샷을 읽습니다.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: 필요한 `MetricField` 플래그를 선언합니다(`fieldsMask == 0`이면 구독 해제).
- `void ClearSubscriber(const std::string& subscriberKey)`: 이 구독자가 보유한 모든 구독을 지웁니다.

---

## 3. `Monitor::DatasetSnapshot` 및 `MetricField` (`Datasets/DatasetSnapshot.h`)

### `MetricField` 비트마스크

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

### 스냅샷 필드 요약

- **상태 및 기능**: `datasetId`, `enabled`, `configured`, `connected`, `hasData`, `supportedFields`(`snap.Supports(MetricField::Gpu)`로 확인), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuClockMhz`, `cpuPowerWatts`.
- **RAM / Disk**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `topDiskProcesses`(`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **네트워크 및 프로세스별 트래픽**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses`(`std::vector<ProcessNetworkItem>`).

---

## 4. 기타 유용한 유틸리티

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): `ExecuteHostCommand("telemetry.reset_session")` / `"telemetry.reset_disk_session"`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal`, `NotifyWidgetStateChanged` 및 `RequestMemoryTrim`을 제공합니다.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground` 및 `CreateRoundedRectanglePath`를 제공합니다.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume`(전역 Compact / Standard / Bits 설정 준수) 및 `FormatTimeSpan`을 제공합니다.
