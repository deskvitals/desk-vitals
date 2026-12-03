# 구성 및 고급 사용자 지정

## 1. 설정 디렉터리 구조

기본적으로 사용자 설정은 Windows 로밍 AppData에 저장됩니다:

```text
%APPDATA%\DeskMonitor\
├── app.json                    # 전역 설정(ConfigVersion, 자동 시작, 언어, 단위 등)
├── backups\                    # 설정 스키마 마이그레이션 전 저장되는 자동 스냅샷
├── datasets\                   # 데이터셋 설정 파일
│   ├── windows_local_1.json
│   └── linux_ssh_*.json
├── widgets\                    # 위젯 인스턴스별 설정 및 사용자 지정 리소스
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   └── Table_1.json
└── log\                        # 런타임 로그(app.log) 및 충돌 보고서(crash.log)
```

> [!TIP]
> 포터블 구성이나 다중 프로필 분리를 원한다면 DeskMonitor를 실행하기 전에 환경 변수 `MONITOR_CONFIG_DIR`을 원하는 디렉터리로 설정하세요. 모든 설정, 데이터셋, 위젯 및 로그 파일이 해당 경로에서 읽고 쓰여집니다.

---

## 2. 전역 단위 체계 (Tray -> Settings -> Units)

DeskMonitor는 두 가지 서식 스타일과 독립적인 초당 비트(bps) 토글을 제공합니다:

- **Compact (기본값)**: 초단축, 최소 공간 차지 서식(예: `1.2M/s`, `850K`).
- **Standard**: 전체 바이트 단위 서식(예: `1.2 MB/s`, `850 KB`).
- **Network Speed in Bits (독립 체크박스)**: **네트워크 속도만** ISP 스타일 비트레이트(`Mbps` / `Kbps`)로 전환하며, 디스크 처리량과 누적 트래픽은 바이트 단위로 유지됩니다.

---

## 3. 다국어 지원

**9개의 완전한 UI 및 Schema 로캘**을 포함하며 트레이 **Settings -> Language**에서 실시간으로 전환할 수 있습니다:

- 중국어 간체 (`zh-CN`)
- 중국어 번체 (`zh-TW`)
- 영어 (`en-US`)
- 일본어 (`ja-JP`)
- 한국어 (`ko-KR`)
- 러시아어 (`ru-RU`)
- 독일어 (`de-DE`)
- 스페인어 (`es-ES`)
- 포르투갈어 (`pt-BR`)

언어를 전환하면 모든 메뉴, 렌더링되는 헤더 및 JSON 설정 파일에 저장된 `$schema` URI가 즉시 업데이트됩니다.

---

## 4. JSON Schema IntelliSense 및 사용자 지정 스타일링

위젯이나 데이터셋에서 **Config**를 열 때마다 DeskMonitor는 JSON 파일 상단에 현지화된 `$schema` URI를 기록합니다. VS Code나 최신 에디터에서 열면 자동 완성, 열거형 힌트 및 필드 설명이 제공됩니다.

주요 고급 사용자 지정 옵션:

- **화면 가장자리 고정(Screen Edge Anchoring)**: 고정 `PosX` / `PosY` 대신 `Left` / `Right` 및 `Top` / `Bottom`(96-DPI 논리 픽셀 단위)을 사용하여 텍스트 너비가 변해도 위젯이 깔끔하게 고정되도록 합니다.
- **사용자 지정 배경 이미지**: `BackgroundImage`(절대 경로 또는 `widgets/`나 플러그인 디렉터리 기준 상대 경로), `BackgroundImageMode`(`cover` / `contain` / `stretch` / `center`) 및 `BackgroundImageOpacity`를 설정합니다.
- **사용자 지정 선언형 `Layout` 트리**: JSON에 `"Layout": { ... }`를 추가하면 C++를 작성하지 않고도 그리기 레이아웃을 재정의할 수 있습니다. [선언형 레이아웃 명세](../dev/declarative-layout.md)를 참조하세요.
