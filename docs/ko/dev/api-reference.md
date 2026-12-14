# WidgetSdk API 레퍼런스

이 문서는 네이티브 C++ 플러그인 작성 시 가장 자주 사용하는 SDK 인터페이스와 제약 사항을 정리합니다(전체 정의는 `include/`의 해당 헤더 파일을 참조하세요).

---

## 1. `Monitor::BaseWidget` (`Widgets/BaseWidget.h`)

모든 플러그인은 `BaseWidget`을 직접 상속받는 것을 권장합니다.

### 주요 수명 주기 및 렌더링 훅 (오버라이드)

| 메서드 | 설명 |
| :--- | :--- |
| `void Redraw() override` | **필수 구현**. 시작 부분에서 `ShouldSkipRender()`를 호출해 숨김 상태를 건너뛴 뒤 `BeginLayeredFrame()` -> 그리기 -> `CommitLayeredFrame()` 순으로 투명 레이어드 프레임 또는 DirectComposition 서피스를 커밋합니다 |
| `void OnInitialized() override` | `Initialize`가 설정 로드 및 창 생성을 마친 직후 호출됩니다 |
| `void OnRefresh() override` | 사용자가 메뉴의 「새로 고침」을 클릭하고 JSON 설정을 다시 읽은 후 호출됩니다 |
| `void OnDatasetUpdated(const std::string& datasetId) override` | 임의의 데이터셋이 업데이트될 때 호스트 메인 스레드에서 호출됩니다. 위젯은 자신이 관심 있는 `datasetId`인지 먼저 비교한 뒤 다시 그려야 합니다 |
| `void OnHostStateChanged() override` | 언어, 전역 단위 또는 데이터셋 추가/삭제/변경 후 호출됩니다 |
| `InitialRect GetInitialRect(int screenW, int screenH) const override` | 명시적 좌표나 앵커 설정이 없을 때의 기본 창 위치와 크기를 반환합니다 |

### 설정 영속성 및 온디맨드 구독

| 메서드 | 설명 |
| :--- | :--- |
| `void OnLoadCustomConfig(const JsonConfig& cfg) override` | 기본 `config.json`과 사용자 설정 JSON을 읽은 후 순차적으로 콜백되어 사용자 지정 필드를 읽어 들입니다 |
| `void OnSaveCustomConfig(JsonConfig& cfg) const override` | `SaveWidgetConfig()`가 파일에 기록할 때 콜백되어 사용자 지정 필드를 저장합니다 |
| `std::string GetConfigSchemaName() const override` | 플러그인 로컬 `schemas/`가 없을 때 폴백으로 사용하는 공통 Schema 파일 이름(기본값 `"widget-base.schema.json"`) |
| `void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) override` | 위젯 켜기/새로 고침/설정 변경 시 `SyncDatasetSubscriptions()`에 의해 호출되며, 여기서 `dm.UpdateSubscription(...)`을 통해 현재 필요한 `MetricField` 비트마스크를 보고합니다 |

### 메뉴 확장, 아이콘 및 다국어

- **`void OnBuildCustomSubmenus(MenuBuilder& menu) override`**: Win32 명령 ID를 직접 작성하지 않고도 `MenuBuilder`를 사용해 위젯 우클릭 메뉴와 트레이 하위 메뉴에 라디오 항목, 체크박스, 하위 메뉴 및 콜백을 주입합니다.
- **`bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override`**: `true`를 반환하고 `sizePx × sizePx` 벡터 아이콘을 그리면 트레이 1차 메뉴에 위젯 전용 아이콘이 표시됩니다.
- **`std::wstring Tr(const std::string& key) const`**: `<WidgetId>.<key>`를 자동으로 조합해 플러그인 자체의 `lang/<code>.json`에서 번역 문자열을 조회합니다.

### 그리기 헬퍼 메서드

- **`BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH)`**: 부드러운 크기 전환을 자동 동기화하고 이중 버퍼링된 GDI+ 그리기 컨텍스트(ClearType 텍스트 안티앨리어싱 활성화)를 엽니다.
- **`DrawWidgetBackground(...)`**: 배경 그라데이션, 둥근 테두리, `OpacityMode` 투명도 및 `BackgroundImage`를 일괄 처리합니다.
- **`CommitLayeredFrame(const POINT* pDstPos = nullptr)`**: 현재 `WS_CHILD`(배경화면 레이어 DComp) 또는 `WS_POPUP`(`UpdateLayeredWindow`)에 따라 프레임 커밋 경로를 자동 분기합니다.

---

## 2. `Monitor::IDatasetManager` (`Datasets/IDatasetManager.h`)

`m_host->GetDatasetManager()`를 통해 호스트 데이터셋 관리자를 가져옵니다:

- `std::vector<DatasetDescriptor> ListDatasets() const`: 로컬 및 모든 원격 데이터셋 요약(`id`, `type`, `displayName`, `configured`, `connected`, `active`, `intervalMs` 등)을 열거합니다.
- `bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const`: 지정한 데이터셋의 메타 정보를 조회합니다.
- `std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const`: 최신 읽기 전용 지표 스냅샷을 읽어 옵니다.
- `void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask)`: 현재 구독할 필드 합집합을 선언합니다. `fieldsMask == 0`은 해당 소스 바인딩 해제와 동일합니다.
- `void ClearSubscriber(const std::string& subscriberKey)`: 이 위젯이 모든 소스에 보유한 구독을 한 번에 비웁니다.

---

## 3. `Monitor::DatasetSnapshot` 및 `MetricField` (`Datasets/DatasetSnapshot.h`)

### `MetricField` 온디맨드 비트마스크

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
MetricField::GpuPower    // 1 << 9 (Gpu와 독립적이며 메모리 상주를 방지하기 위해 온디맨드 NVML 전환에 사용)
MetricField::Core        // Cpu | Ram | Disk | Net
MetricField::All
```

### `DatasetSnapshot` 주요 필드 요약

- **상태 및 지원 기능**: `datasetId`, `configured`, `connected`, `hasData`, `supportedFields`(`snap.Supports(MetricField::Gpu)`로 확인 가능), `errorMessage`, `timestampTicks`.
- **CPU**: `cpuPercent`, `cpuTemperature`, `cpuTempUnavailableReason`(`CpuTempUnavailableReason`: `None` / `NoSensor` / `NeedPawnIo` / `NeedAdmin` / `DriverUnavailable`), `cpuClockMhz`, `cpuPowerWatts`, `cpuPowerUnavailable`.
- **RAM / 디스크**: `ramPercent`, `ramUsedGb`, `ramTotalGb`, `diskPercent`, `diskUsedGb`, `diskTotalGb`, `diskReadBps`, `diskWriteBps`, `sessionDiskReadBytes`, `sessionDiskWriteBytes`, `procDiskRequiresRoot`, `diskVolumes`, `topDiskProcesses`(`std::vector<ProcessDiskItem>`).
- **GPU / FPS**: `gpuUnavailable`, `gpuUtilization`, `gpuTemperature`, `gpuClockMhz`, `gpuPowerWatts`, `gpuVramUsedMb`, `gpuVramTotalMb`, `isFullScreenForeground`, `isFocusForeground`, `isGameForeground`, `gameProcessName`, `gameFps`, `frametimeMs`.
- **네트워크 및 프로세스 트래픽**: `netDownBps`, `netUpBps`, `sessionTotalInBytes`, `sessionTotalOutBytes`, `topProcesses`(`std::vector<ProcessNetworkItem>`).

---

## 4. 기타 자주 사용하는 유틸리티 클래스

- **`Monitor::IWidgetHost`** (`Widgets/IWidgetHost.h`): `ExecuteHostCommand("telemetry.reset_session")` / `ExecuteHostCommand("telemetry.reset_disk_session")`, `CreateWidgetInstance` / `RemoveWidgetInstance`, `GetWidgetMenuLabelOrdinal`(동명 위젯에 안정적인 번호 부여), `NotifyWidgetStateChanged`, `RequestMemoryTrim`을 지원합니다.
- **`Monitor::RenderHelper`** (`UI/RenderHelper.h`): `GetCachedFont`, `GetCachedImage`, `ClearImageCache`, `ResolveLoadColor`, `SplitCapacityPair`, `FormatCapacityPair`, `DrawCardBackground`, `CreateRoundedRectanglePath`를 제공합니다.
- **`Monitor::StringUtil`** (`Common/StringUtil.h`): `Utf8ToWide` / `WideToUtf8`, `FormatNetSpeed` / `FormatDiskSpeed` / `FormatTrafficVolume`(전역 컴팩트 / 표준 / 비트 단위 속도 설정에 자동 반영), `FormatTimeSpan`을 제공합니다.
