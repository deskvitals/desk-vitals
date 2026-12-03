# 데이터셋 관리

DeskMonitor는 **데이터 수집**과 **위젯 렌더링**을 분리합니다. 로컬 머신이나 원격 서버를 관찰하는 위젯이 몇 개이든 호스트는 단일 공유 수집기 채널을 유지하고 표시 중인 위젯이 요청한 `MetricField` 플래그의 합집합만 폴링합니다.

---

## 1. 로컬 데이터셋 (`windows_local_1`)

첫 실행 시 자동으로 생성됩니다(`datasets/windows_local_1.json`):

- **지원 지표**: CPU(사용률/클럭/온도/전력), RAM, 디스크 사용량, 디스크 I/O 처리량(`DiskIo`), 네트워크 속도 및 누적량(`Net`), 프로세스별 네트워크(`ProcessNet`), 프로세스별 디스크(`ProcessDisk`), GPU(사용률/온도/클럭/전력/VRAM), 전체 화면 게임 FPS.
- **폴링 간격**: `0.5s` (`500ms`), `1s` (`1000ms`), `2s` (`2000ms`).
- **제로 오버헤드 유휴 상태**: 바인딩된 모든 위젯이 숨겨지거나 바인딩이 해제되면 백그라운드 수집 스레드가 자동으로 일시 중지됩니다.

---

## 2. Linux SSH 데이터셋 (`linux.ssh`)

트레이 메뉴 **Datasets -> New -> Linux (SSH)**에서 여러 원격 Linux 모니터를 생성할 수 있습니다. 각 데이터셋은 단일 지속형 SSH 스트리밍 파이프라인을 유지하여 핸드셰이크 오버헤드와 원격 CPU 사용량을 거의 0에 가깝게 유지합니다.

### 구성 필드

데이터셋 설정 파일(`datasets/linux_ssh_<id>.json`)을 열어 편집합니다:

```json
{
  "$schema": "file:///.../schemas/en-US/linux-ssh.schema.json",
  "Type": "linux.ssh",
  "Name": "prod-hk-1",
  "Host": "192.168.1.100",
  "Port": 22,
  "Username": "root",
  "KeyPath": "C:\\Users\\yourname\\.ssh\\id_ed25519",
  "IntervalMs": 1000,
  "Enabled": true
}
```

- **`Host`**: IP 주소, 호스트 이름 또는 `~/.ssh/config`의 별칭(별칭 사용 시 `Username`과 `KeyPath`를 비워 둘 수 있음).
- **`Port`**: SSH 포트, 기본값 `22`.
- **`Username`**: 로그인 사용자, 기본값 `root`.
- **`KeyPath`**: 개인 키 경로. 비워 두면 `~/.ssh/` 기본값이나 `ssh-agent`를 사용합니다.
- **`IntervalMs`**: 밀리초 단위 샘플링 간격: `1000` (1초), `2000` (2초), `5000` (5초) 또는 `10000` (10초).
- **`Enabled`**: 활성화/비활성화 토글(트레이 데이터셋 하위 메뉴에서도 직접 전환 가능).

> [!NOTE]
> 백그라운드 작동 중 대화형 암호 프롬프트가 뜨는 것을 방지하기 위해 SSH 전송은 `BatchMode=yes`를 강제합니다. 미리 **SSH 키 기반 인증** 또는 `ssh-agent`를 구성하고 호스트 키를 수락해 두세요(`StrictHostKeyChecking=accept-new`).

### 온디맨드 명령 축소 및 절전

- SSH 데이터셋에 바인딩된 위젯이 CPU/RAM만 표시하는 경우 원격 스크립트는 `ss`나 `/proc/[pid]/io` 스캔과 같은 무거운 명령을 건너뛰고 가벼운 procfs 파일(`/proc/stat`, `/proc/meminfo`)만 읽습니다.
- SSH 데이터셋을 구독하는 표시 중인 위젯이 0개가 되면 호스트는 해당 SSH 프로세스를 종료하고 트레이 메뉴에 유휴 상태로 표시합니다.

---

## 3. 상태 라벨 문제 해결

| 상태 라벨 | 의미 및 해결 방법 |
| :--- | :--- |
| **Disabled** | 데이터셋 `Enabled`가 `false`로 설정되어 있습니다. 트레이 하위 메뉴에서 다시 활성화하세요 |
| **Host Not Configured** | 새로 추가된 소스의 `Host` 필드가 비어 있습니다. **Config**를 클릭해 `Host`를 입력 및 저장한 뒤 **Refresh**를 클릭하세요 |
| **Auth Failed** | 키가 거부되었거나 파일 권한 문제, 또는 암호 전용 로그인입니다(`BatchMode`는 암호 프롬프트를 거부함) |
| **Host Key Error** | 서버 재설치 또는 IP 변경으로 `known_hosts` 불일치가 발생했습니다. 이전 항목을 삭제하세요 |
| **Timeout / Refused** | 방화벽 규칙, SSH 포트 및 로컬-원격 간 네트워크 연결 가능 여부를 확인하세요 |
| **Collection Error** | `/proc` 엔드포인트 누락 또는 경량 BusyBox `awk`/`ss` 차이로 인한 오류입니다. **Settings -> Logs**에서 `app.log`를 확인하세요 |
