# DeskVitals 문서

> 동적 플러그인 확장과 선언형 프리미티브 레이아웃을 지원하는 초경량 네이티브 C++20 크로스 플랫폼(Windows 10/11 & macOS 13+) 데스크톱 하드웨어, 네트워크, 디스크 및 원격 서버 모니터링 대시보드.

**언어 / Language**: [简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · [日本語](../ja/index.md) · 한국어 · [Deutsch](../de/index.md) · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## 주요 특징

- **네이티브 경량화 및 극저 메모리 상주**: Windows에서는 Win32 API + GDI+ 레이어드 창(필요 시 DirectComposition 로드), macOS에서는 네이티브 AppKit + CoreGraphics를 기반으로 합니다. 네이티브 EMI 기반 CPU 전력 수집(`pdh.dll` 상주 제로) 및 NVIDIA `NvAPI`/`NVML` 엄격 상호 배타 전략을 통해 기본 상주 물리 메모리를 매우 낮게 유지합니다.
- **온디맨드 텔레메트리 및 멀티 벤더 하드웨어 지원**: 모든 위젯은 현재 표시에 필요한 필드(`MetricField` 비트마스크)만 데이터셋에 보고하며, 활성 구독자가 없는 수집기는 자동으로 일시 중지되거나 연결이 해제됩니다. NVIDIA / AMD / Intel 그래픽카드, 인프로세스 경량 ETW 게임 FPS 및 Windows 이중 전략 CPU 온도(무드라이버 ACPI + 공식 직접 배포판 선택적 PawnIO)를 지원합니다.
- **다중 소스 하이브리드 오케스트레이션(내장 `libssh2`)**: Windows / macOS 로컬 데이터셋을 기본 제공하며, 인프로세스 `libssh2`를 통해 원하는 수만큼 원격 Linux / macOS SSH 스트리밍 데이터셋을 추가할 수 있습니다(외부 `ssh.exe` 하위 프로세스 없음).
- **6대 기본 제공 위젯 및 독립 플러그인 에코시스템**: `Status`(상태), `Traffic`(트래픽), `Disk`(디스크), `Table`(개요 테이블), `Booster`(메모리 부스터), `Clock`(데스크톱 시계)의 6대 위젯을 기본 제공하며(모두 원클릭 PNG 내보내기 / 클립보드 복사 지원), 독립형 크로스 플랫폼 C++20 개발 키트 `WidgetSdk`를 제공합니다.
- **기본 내장 다국어 및 JSON Schema**: 简体中文, 繁體中文, English, 日本語, 한국어, Русский, Deutsch, Español, Português 9개 언어와 로컬 JSON Schema 검증 및 자동 완성 힌트를 기본 제공합니다.

---

## 문서 목차

### 사용자 가이드 (User Guide)

- [빠른 시작](./guide/quick-start.md) — 실행 환경 요구 사항, 트레이 메뉴 구조, 첫 실행, 스크린샷 내보내기 및 일상 조작
- [기본 제공 위젯](./guide/widgets.md) — 상태, 트래픽, 디스크, 개요 테이블, 메모리 부스터, 시계 6대 위젯, 센서 비활성화 안내 및 창 레이어 동작
- [데이터셋 관리](./guide/datasets.md) — 로컬 하드웨어 텔레메트리 전략(CPU 온도 및 선택적 PawnIO 포함), Linux / macOS SSH 원격 연동 및 문제 해결
- [구성 및 고급 사용자 지정](./guide/configuration.md) — 크로스 플랫폼 설정 디렉터리, 30일 일별 로그, 전역 단위 체계, JSON Schema IntelliSense 및 사용자 지정 `Layout`

### 플러그인 개발자 가이드 (Plugin Developer Guide)

- [아키텍처 및 SDK 개요](./dev/architecture.md) — 계층형 설계, 플러그인 검색, 수명 주기 및 C-ABI 규약
- [플러그인 개발 빠른 시작](./dev/quick-start-plugin.md) — `WidgetPlugin.cmake`를 사용하여 첫 번째 플러그인 DLL 생성, 빌드 및 디버깅
- [WidgetSdk API 레퍼런스](./dev/api-reference.md) — `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder` 및 `I18n` 레퍼런스
- [선언형 레이아웃 명세](./dev/declarative-layout.md) — 컴파일 없는 JSON 프리미티브 레이아웃 구문 및 `RenderContext` 지표 바인딩
