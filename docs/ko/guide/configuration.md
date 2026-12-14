# 구성 및 고급 사용자 지정

## 1. 설정 파일 저장 경로

기본적으로 사용자 데이터는 시스템 사용자 설정 디렉터리에 영구 저장됩니다(Windows는 `%APPDATA%\DeskVitals\`, macOS는 `~/Library/Application Support/DeskVitals/`):

```text
%APPDATA%\DeskVitals\
├── app.json                    # 전역 설정(ConfigVersion, 자동 실행, 언어, 단위 스타일 등)
├── backups\                    # 설정 버전 자동 업그레이드 전 보관되는 스냅샷 백업 디렉터리
├── datasets\                   # 데이터셋 설정 파일 디렉터리
│   ├── windows_local_1.json    # macOS에서는 macos_local_1.json
│   ├── linux_ssh_*.json
│   └── macos_ssh_*.json
├── widgets\                    # 각 위젯 인스턴스 설정 및 사용자 지정 리소스 디렉터리
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   ├── Table_1.json
│   ├── Booster_1.json
│   └── Clock_1.json
└── log\                        # 일별 분할 실행 로그(app-YYYY-MM-DD.log, 30일 자동 보관) 및 충돌 기록(crash.log)
```

> [!TIP]
> 포터블 버전이나 다중 환경 격리가 필요한 경우, 실행 전에 환경 변수 `DESKVITALS_CONFIG_DIR`을 원하는 사용자 지정 디렉터리로 설정하면 `app.json`, `datasets/`, `widgets/`, `log/`를 모두 해당 디렉터리에서 읽고 씁니다.

---

## 2. 전역 단위 규칙 (트레이 -> 설정 -> 단위)

방해받지 않는 가독성과 전문적인 정밀도를 동시에 만족하기 위해 전역 단위는 두 가지 표시 수준과 독립적인 네트워크 속도 스위치를 제공합니다:

- **컴팩트(기본 스타일)**: 간결하고 공간을 적게 차지하는 형식(예: `1.2M/s`, `850K`).
- **표준**: 완전한 표준 바이트 단위(예: `1.2 MB/s`, `850 KB`).
- **비트 단위 네트워크 속도(독립 체크박스)**: 활성화하면 **네트워크 속도만** 통신사 기준의 비트레이트(`Mbps` / `Kbps`)로 전환되며, 디스크 읽기/쓰기 속도와 누적 트래픽 용량은 바이트 단위 형식을 유지합니다.

---

## 3. 다국어 지원

현재 **9개 인터페이스 및 Schema 언어**가 기본 내장되어 있으며 트레이의 **설정 -> 언어**에서 즉시 전환할 수 있습니다:

- 简体中文 (`zh-CN`)
- 繁體中文 (`zh-TW`)
- English (`en-US`)
- 日本語 (`ja-JP`)
- 한국어 (`ko-KR`)
- Русский (`ru-RU`)
- Deutsch (`de-DE`)
- Español (`es-ES`)
- Português (`pt-BR`)

언어를 전환하면 위젯 메뉴, 렌더링 헤더 및 위젯 설정 저장 시 자동 기록되는 `$schema` 경로가 모두 해당 언어로 동기 전환됩니다.

---

## 4. JSON Schema IntelliSense 및 사용자 지정 외관

위젯 우클릭 메뉴에서 **더 보기 -> 설정**을 열면 설정 파일 첫 줄에 해당하는 로컬 `$schema`(예: `schemas/ko-KR.schema.json` 또는 `widget-base.schema.json`)가 자동으로 연결됩니다. VS Code 등 최신 에디터에서 열면 열거형 값 제안, 타입 검사 및 한국어 필드 설명을 바로 받을 수 있습니다.

주요 확장 사용자 지정 기능은 다음과 같습니다:

- **화면 가장자리 고정**: 고정된 `PosX` / `PosY` 대신 `Left` / `Right` 및 `Top` / `Bottom`(96-DPI 논리 픽셀 기준)을 사용할 수 있습니다. 위젯 콘텐츠 너비가 동적으로 넓어지거나 좁아져도 지정된 고정 가장자리가 밀리지 않고 안정적으로 유지됩니다.
- **사용자 지정 배경 이미지**: `BackgroundImage`(절대 경로 또는 `widgets/`, 플러그인 디렉터리 기준 상대 경로), `BackgroundImageMode`(`cover` / `contain` / `stretch` / `center`) 및 `BackgroundImageOpacity`를 구성할 수 있습니다.
- **사용자 지정 `Layout` 프리미티브 트리**: 설정에 `"Layout": { ... }`을 추가하면 순수 JSON만으로 위젯 그리기 레이아웃을 직접 제어할 수 있습니다. 자세한 작성법은 [선언형 레이아웃 명세](../dev/declarative-layout.md)를 참조하세요.
