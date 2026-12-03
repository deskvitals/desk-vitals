# 선언형 레이아웃 명세

최종 사용자와 플러그인 개발자 모두 C++ 그리기 코드를 작성하거나 다시 컴파일하지 않고 JSON의 `"Layout": { ... }`을 사용하여 위젯 외관을 완전히 재정의할 수 있습니다.

위젯 설정에 유효한 `"Layout"` 객체가 있고 플러그인이 다음을 호출하면:

```cpp
if (HasCustomLayout() && RenderCustomLayout()) return;
```

렌더링 엔진이 자동으로 프리미티브 트리를 측정, 배치 및 페인팅하면서 `RenderContext`에서 실시간 텔레메트리 값을 바인딩합니다.

---

## 1. 공통 프리미티브 속성

| 필드 | 타입 | 기본값 | 설명 |
| :--- | :--- | :--- | :--- |
| `type` | `string` | 필수 | `"container"` / `"text"` / `"bar"` / `"line"` / `"divider"` |
| `x`, `y` | `number` | `0` | 상대 오프셋 |
| `width`, `height` | `number` | `-1` (auto) | 명시적 치수(`ScaleFactor` 및 모니터 DPI에 따라 스케일링됨) |
| `margin` | `number \| [L,T,R,B]` | `0` | 바깥쪽 여백(`marginLeft` / `marginTop` / `marginRight` / `marginBottom`도 지원) |
| `visible` | `boolean` | `true` | 프리미티브 표시 여부 전환 |
| `displayMode` | `string` | `"always"` | 장면 표시 필터: `"always"`, `"desktop"`, `"focus"`, `"fullscreen"` 또는 `"gaming"` |

색상 문자열은 6자리 `#RRGGBB` 또는 8자리 `#AARRGGBB` 16진수 형식을 지원합니다.

---

## 2. 프리미티브 유형

### `container`

자식 프리미티브를 그룹화하고 흐름 방향을 제어하며 카드 배경을 그립니다:

| 필드 | 타입 | 기본값 | 설명 |
| :--- | :--- | :--- | :--- |
| `layout` | `string` | `"vertical"` | `"vertical"`, `"horizontal"` 또는 절대(`x`/`y`) 배치 |
| `spacing` | `number` | `6.0` | 자식 요소 간 간격 |
| `padding` | `number \| [L,T,R,B]` | `0` | 안쪽 여백(`paddingLeft` / `paddingTop` / `paddingRight` / `paddingBottom`도 지원) |
| `bgColor` | `string` | 투명 | 배경 채우기 색상 |
| `borderColor` | `string` | 투명 | 테두리 선 색상 |
| `borderWidth` | `number` | `1.0` | 테두리 두께 |
| `borderRadius` | `number` | `6.0` | 모서리 반경 |
| `applyWidgetOpacity` | `boolean` | `false` | 전역 위젯 `OpacityMode`와 곱셈 적용 |
| `backgroundImage` | `string` | `""` | 배경 이미지 경로 |
| `imageMode` | `string` | `"cover"` | `"cover"` / `"contain"` / `"stretch"` / `"center"` |
| `imageOpacity` | `number` | `1.0` | 이미지 불투명도(`0.0 ~ 1.0`) |
| `children` | `array` | `[]` | 자식 프리미티브 배열 |

### `text`

| 필드 | 타입 | 기본값 | 설명 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 바인딩된 `RenderContext` 지표 키(비어 있으면 정적 `text` 렌더링) |
| `text` | `string` | `""` | 정적 문자열 |
| `fallbackText` | `string` | `"-"` | 지표가 없거나 사용할 수 없을 때 표시할 자리 표시자 |
| `fontFamily` | `string` | `"Segoe UI"` | 글꼴 패밀리 이름 |
| `fontSize` | `number` | `9.5` | pt 단위 기본 글꼴 크기 |
| `bold` | `boolean` | `false` | 굵은 스타일 토글 |
| `fontColor` / `color` | `string` | 흰색 | 텍스트 색상 |
| `align` | `string` | `"left"` | `"left"` / `"center"` / `"right"` |
| `unit` | `string` | 자동 | 지표 단위 접미사 재정의 |
| `unitScale` | `number` | `0.78` | `fontSize` 대비 단위 글꼴 비율 |
| `unitColor` | `string` | 연한 기본색 | 단위 텍스트 색상 |
| `unitGap` | `number` | `3.0` | 값과 단위 사이 간격 |
| `unitPosition` | `string` | `"bottom"` | 단위 수직 정렬 |

### `bar` (진행률 / 이중 비율 막대)

| 필드 | 타입 | 기본값 | 설명 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 기본 지표 키 |
| `bindSecondary` | `string` | `""` | 선택적 보조 지표 키(업로드/다운로드 비율 막대용) |
| `max` | `number` | `100.0` | 전체 눈금 최댓값 |
| `autoRange` | `boolean` | `false` | 범위 자동 정규화 |
| `fillColor` / `secondaryColor` / `bgColor` | `string` | — | 기본 채우기 / 보조 채우기 / 트랙 배경 |
| `borderRadius` | `number` | `3.0` | 모서리 반경 |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` 또는 `"vertical"` |

### `line` (스파크라인 / 이력 그래프)

| 필드 | 타입 | 기본값 | 설명 |
| :--- | :--- | :--- | :--- |
| `bind` | `string` | `""` | 지표 키(프레임 업데이트마다 이력 포인트를 자동으로 추가) |
| `historySize` | `integer` | `60` | 최대 이력 샘플 수(최소 `2`) |
| `min` / `max` | `number` | `0.0` / `100.0` | 고정 Y축 범위 |
| `autoRange` | `boolean` | `true` | 표시되는 최소/최대값에 맞춰 Y축 자동 스케일링 |
| `lineWidth` | `number` | `1.6` | 선 두께 |
| `lineColor` / `fillColor` / `bgColor` | `string` | — | 선 색상 / 영역 채우기 / 배경 |
| `borderRadius` | `number` | `4.0` | 모서리 반경 |

### `divider`

| 필드 | 타입 | 기본값 | 설명 |
| :--- | :--- | :--- | :--- |
| `orientation` | `string` | `"horizontal"` | `"horizontal"` 또는 `"vertical"` |
| `thickness` | `number` | `1.0` | 선 두께 |
| `spacing` | `number` | `5.0` | 구분선 주변 여백 |
| `color` | `string` | 옅은 회색 | 구분선 색상 |

---

## 3. 기본 제공 `RenderContext` 키

### `Status` 위젯

- `host.name` (텍스트)
- `fps`
- `gpu.util`, `gpu.clock`, `gpu.temp`, `gpu.power`
- `cpu.util`, `cpu.clock`, `cpu.temp`, `cpu.power`
- `ram.util`, `disk.util`
- `disk.read`, `disk.write`
- `net.up`, `net.down`

### `Traffic` 위젯

- `session.duration`, `session.total`, `session.up`, `session.down`
- `net.up`, `net.down`
- `ratio.up`, `ratio.down`

### `Disk` 위젯

- `host.name` (텍스트)
- `session.duration`, `session.total`, `session.read`, `session.write`
- `disk.read`, `disk.write`, `disk.util`
- `ratio.read`, `ratio.write`

---

## 4. 구성 예시 (미니 CPU / RAM / 스파크라인)

```json
{
  "Layout": {
    "type": "container",
    "layout": "vertical",
    "spacing": 6,
    "padding": [10, 8, 10, 8],
    "bgColor": "#CC121620",
    "borderColor": "#40526B90",
    "borderRadius": 8,
    "applyWidgetOpacity": true,
    "children": [
      {
        "type": "container",
        "layout": "horizontal",
        "spacing": 12,
        "children": [
          { "type": "text", "text": "CPU", "fontSize": 8.5, "fontColor": "#94A3B8" },
          { "type": "text", "bind": "cpu.util", "fontSize": 9.5, "bold": true, "fontColor": "#F8FAFC" },
          { "type": "divider", "orientation": "vertical" },
          { "type": "text", "text": "RAM", "fontSize": 8.5, "fontColor": "#94A3B8" },
          { "type": "text", "bind": "ram.util", "fontSize": 9.5, "bold": true, "fontColor": "#F8FAFC" }
        ]
      },
      {
        "type": "line",
        "bind": "cpu.util",
        "width": 160,
        "height": 28,
        "historySize": 40,
        "lineColor": "#38BDF8",
        "fillColor": "#3338BDF8"
      }
    ]
  }
}
```
