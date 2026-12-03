# DeskMonitor 문서

> 동적 플러그인 확장과 선언형 JSON 레이아웃을 지원하는 초경량 네이티브 Win32 / C++20 데스크톱 하드웨어, 네트워크 및 원격 서버 모니터.

**언어 / Language**: [简体中文](../index.md) · [繁體中文](../zh-TW/index.md) · [English](../en/index.md) · [日本語](../ja/index.md) · 한국어 · [Deutsch](../de/index.md) · [Español](../es/index.md) · [Português](../pt-BR/index.md) · [Русский](../ru/index.md)

## 주요 특징

- **초경량 네이티브 리소스 점유율**: Win32 API 및 GDI+ 레이어드 창(배경화면 레이어용 온디맨드 DirectComposition 포함) 기반으로 직접 구축되어 유휴 상태의 물리적 메모리 사용량을 약 1–2 MB 수준으로 유지합니다.
- **온디맨드 텔레메트리 수집**: 모든 위젯은 현재 표시 중인 필드(`MetricField` 비트마스크)만 보고합니다. 활성 구독자가 없으면 수집기(collector)와 SSH 스트림이 자동으로 일시 중지되거나 연결이 해제됩니다.
- **다중 소스 하이브리드 오케스트레이션**: 기본 제공 Windows 로컬 텔레메트리 소스를 포함하며 원하는 수만큼 원격 Linux SSH 스트림(`linux.ssh`)을 추가할 수 있습니다.
- **모듈형 플러그인 에코시스템**: 기본 제공 `Status`, `Traffic`, `Disk`, `Table`, `Booster` 위젯과 독립형 `WidgetSdk` C++20 개발 키트를 제공합니다.
- **9개 기본 내장 언어 및 JSON 스키마**: `zh-CN`, `zh-TW`, `en-US`, `ja-JP`, `ko-KR`, `ru-RU`, `de-DE`, `es-ES`, `pt-BR` 로컬라이제이션 팩과 에디터용 `$schema` IntelliSense를 기본 제공합니다.

---

## 문서 목차

### 사용자 가이드

- [빠른 시작](./guide/quick-start.md) — 시스템 요구 사항, 트레이 메뉴 구성, 첫 실행 및 일상 조작
- [기본 제공 위젯](./guide/widgets.md) — Status, Traffic, Disk, Overview Table, Memory Booster, 창 레이어 및 외관 설정
- [데이터셋 관리](./guide/datasets.md) — 로컬 Windows 수집기, 원격 Linux SSH 설정, 폴링 간격 및 문제 해결
- [구성 및 고급 사용자 지정](./guide/configuration.md) — 설정 디렉터리 구조, 전역 단위 체계, JSON Schema IntelliSense 및 사용자 지정 `Layout`

### 플러그인 개발자 가이드

- [아키텍처 및 SDK 개요](./dev/architecture.md) — 계층형 설계, 플러그인 검색, 수명 주기 및 C-ABI 규약
- [플러그인 개발 빠른 시작](./dev/quick-start-plugin.md) — `WidgetPlugin.cmake`를 사용하여 첫 번째 플러그인 DLL 생성, 빌드 및 디버깅
- [WidgetSdk API 레퍼런스](./dev/api-reference.md) — `BaseWidget`, `IWidgetHost`, `IDatasetManager`, `MenuBuilder` 및 `I18n` 레퍼런스
- [선언형 레이아웃 명세](./dev/declarative-layout.md) — 컴파일 없는 JSON 프리미티브 레이아웃 구문 및 `RenderContext` 지표 바인딩
