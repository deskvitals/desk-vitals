# 아키텍처 및 SDK 개요

DeskMonitor는 호스트 애플리케이션을 다시 빌드하지 않고도 서드파티 데스크톱 위젯을 독립적으로 빌드, 배포 및 업데이트할 수 있도록 분리된 **"마이크로 호스트 + 공유 WidgetSdk + 동적 플러그인 DLL"** 아키텍처를 사용합니다.

---

## 1. 모듈 계층

| 모듈 | 아티팩트 | 역할 |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + 공개 `include/` 및 `lib/` | 위젯 기본 클래스(`BaseWidget`), 창 호스트(`FloatingWindowHost`), GDI+/DComp 렌더러(`LayeredCanvas`/`RenderHelper`), 선언형 JSON 프리미티브(`Primitives`), 메뉴 트리(`MenuTree`/`MenuBuilder`), 로컬라이제이션(`I18n`) 및 데이터셋 규약(`IDatasetManager`/`DatasetSnapshot`)을 내보냄 |
| **DeskMonitor Host** | `DeskMonitor.exe` | 단일 인스턴스 관리, 트레이 컨트롤러, 플러그인 검색(`WidgetLoader`), 텔레메트리 오케스트레이션(`TelemetryEngine`/`DatasetManager`) 및 전체 화면 감지(`ScreenDetector`) |
| **Widget Plugin** | `widgets/<Id>/<Entry>.dll` | 사용자 지정 렌더링, 하위 메뉴 및 온디맨드 데이터셋 구독을 구현하는 독립형 C++20 DLL |

---

## 2. 플러그인 디렉터리 규칙

시작 시 `WidgetLoader`는 `DeskMonitor.exe` 옆의 `widgets/<WidgetId>/`를 스캔합니다. 각 플러그인 폴더에는 최소한 `widget.json`과 진입 DLL이 필요합니다:

```text
widgets/
└── MyWidget/
    ├── widget.json              # 필수: 플러그인 매니페스트(id / entry / multiple 등)
    ├── MyWidget.dll             # 필수: 컴파일된 플러그인 DLL
    ├── config.json              # 선택: 초기 기본 설정
    ├── lang/                    # 선택: 위젯별 번역(<code>.json)
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # 선택: 위젯 설정 JSON 스키마
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### `widget.json` 매니페스트 필드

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

- `id`: 고유 플러그인 ID이며, 번역 네임스페이스(`I18n::T("<WidgetId>", key)`) 및 사용자 설정 파일 이름 접두사로도 사용됩니다.
- `entry`: 플러그인 DLL 파일 이름.
- `enabled`: 호스트가 이 플러그인을 로드할지 여부를 제어합니다.
- `multiple`:
  - `false` (단일 인스턴스): 설정이 `%APPDATA%\DeskMonitor\widgets\<WidgetId>.json`에 저장되며 `DECLARE_WIDGET_PLUGIN`을 통해 내보냅니다.
  - `true` (다중 인스턴스): 트레이 메뉴에서 인스턴스 생성/삭제를 지원하며 설정이 `widgets\<WidgetId>_<InstanceId>.json`에 저장되고 `DECLARE_MULTI_WIDGET_PLUGIN`을 통해 내보냅니다.

---

## 3. C-ABI 규약 (`WIDGET_API_VERSION = 105`)

플러그인은 바이너리 호환성 검사와 안전한 해제를 보장하기 위해 `IWidgetHost.h` 매크로를 통해 C-ABI 진입점을 내보냅니다:

- `uint32_t GetWidgetApiVersion()`: 현재 `105`입니다. 인스턴스화 전에 `WidgetLoader`가 확인합니다.
- `IWidget* CreateWidget(IWidgetHost* host)`: 단일 인스턴스 위젯을 생성합니다.
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`: 호스트가 할당한 `instanceId`(예: `"1"`, `"2"`)로 다중 인스턴스 위젯을 생성합니다.
- `void DestroyWidget(IWidget* widget)`: 모듈 참조 고정(`GetModuleHandleExW`)으로 조기 언로드를 방지하면서 위젯을 소멸시킵니다.

---

## 4. 위젯 수명 주기

1. **생성(Construction)**: `host`와 `instanceId`만 저장합니다. 생성자에서 Win32 창을 만들거나 가상 메서드를 호출하지 마세요.
2. **2단계 `Initialize(const WidgetMetadata& meta)`**:
   - `BaseWidget`이 기본 `config.json`을 로드하고, 사용자 설정을 덮어쓰고, 안전한 초기 좌표를 결정한 뒤, 레이어드/DComp 창을 생성하고, `OnInitialized()`를 호출하며, `SyncDatasetSubscriptions()`를 실행한 후 첫 번째 `Redraw()`를 그립니다.
3. **런타임(Runtime)**:
   - 구독한 데이터셋이 업데이트되면 호스트가 UI 스레드에서 `OnDatasetUpdated(const std::string& datasetId)`를 디스패치합니다.
   - 언어, 전역 단위 또는 데이터셋이 변경되면 `OnHostStateChanged()`가 호출됩니다.
   - **Refresh**를 선택하면 JSON 설정을 다시 로드하고 `OnRefresh()`를 호출합니다.
4. **해제(Teardown)**: 모든 데이터셋 필드 구독을 해제하고, 창을 파괴하며, GDI+/DComp 서피스를 깔끔하게 해제합니다.
