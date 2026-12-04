# プラグイン開発クイックスタート

[desk-monitor](https://github.com/halo-apps/desk-monitor) をクローン（または Releases からスタンドアロンの `WidgetSdk` アーカイブをダウンロード）するだけで、**ホストやランタイムの内部ソースコードを一切必要とせずに** すぐ使える C++20 プラグイン開発キットを入手できます：

```text
desk-monitor/
├── include/          # 公開 C++20 ヘッダー（BaseWidget / Primitives / UI / Datasets / Common）
├── lib/WidgetSdk.lib # MSVC x64 Release インポートライブラリ（実行時はホストの WidgetSdk.dll にリンク）
├── cmake/WidgetPlugin.cmake
├── examples/         # オープンソースのウィジェットプラグイン例（MinimalWidget）
└── widgets/          # コミュニティ共創ウィジェット用ディレクトリ
```

---

## 1. プラグインファイルの準備

スターターテンプレートとして `examples/MinimalWidget/` を使用できます：

### `CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.20)
project(MinimalWidgetPlugin LANGUAGES CXX)

# desk-monitor ルートの cmake/ を指定（または -DWIDGET_SDK_DIR=... を渡す）
list(APPEND CMAKE_MODULE_PATH "<path-to-desk-monitor>/cmake")
include(WidgetPlugin)

widget_add_plugin(MinimalWidget MinimalWidgetPlugin
    SOURCES MinimalWidget.cpp
)
```

`widget_add_plugin(WIDGET_ID TARGET_NAME ...)` は以下を自動的に構成します：
- C++20（`cxx_std_20`）、UTF-8（`/utf-8`）、およびホストと一致する `/MD` 動的 CRT
- `WidgetSdk.lib`、`user32`、`gdi32`、`gdiplus` へのリンク
- `widgets/<WIDGET_ID>/` への出力と、`widget.json`、`config.json`、`lang/`、`schemas/` の自動配置

### `widget.json`

```json
{
  "id": "MinimalWidget",
  "name": "Minimal Widget",
  "version": "1.0.0",
  "author": "Your Name",
  "entry": "MinimalWidgetPlugin.dll",
  "enabled": true,
  "multiple": false,
  "description": "Minimal desktop widget plugin example"
}
```

---

## 2. C++ でのウィジェット実装

`Monitor::BaseWidget` を継承することで、ドラッグ移動、最前面/デスクトップ/壁紙レイヤーの切り替え、フルスクリーン回避、不透明度と DPI スケーリング、JSON 永続化、コンテキストメニューを自動的に利用できます：

```cpp
#include "Common/AppEnv.h"
#include "Datasets/IDatasetManager.h"
#include "Widgets/BaseWidget.h"

namespace {

class MyWidget : public Monitor::BaseWidget {
public:
    explicit MyWidget(Monitor::IWidgetHost* host)
        : BaseWidget(host) {
        m_layer = 1; // デフォルトでデスクトップレイヤーに配置
    }

    void OnDatasetUpdated(const std::string& datasetId) override {
        if (datasetId != Monitor::AppEnv::BuiltInLocalDatasetId() || ShouldSkipRender()) return;
        Redraw();
    }

    void Redraw() override {
        if (ShouldSkipRender()) return;
        if (HasCustomLayout() && RenderCustomLayout()) return;

        Monitor::DatasetSnapshot snap;
        if (m_host) {
            if (auto* dm = m_host->GetDatasetManager()) {
                if (auto ptr = dm->GetSnapshot(Monitor::AppEnv::BuiltInLocalDatasetId())) {
                    snap = *ptr;
                }
            }
        }

        const float scale = (GetScale() < 0.5f) ? 1.0f : GetScale();
        Gdiplus::Graphics& gM = m_canvas.GetMeasureGraphics();
        const float uiScale = scale * Monitor::RenderHelper::GetDpiScale(gM);

        const Gdiplus::Font* font = Monitor::RenderHelper::GetCachedFont(
            L"Segoe UI", 9.0f * scale, Gdiplus::FontStyleBold);

        wchar_t text[48]{};
        if (!snap.hasData) {
            swprintf_s(text, L"CPU -- | RAM --");
        } else {
            swprintf_s(text, L"CPU %.0f%% | RAM %.0f%%", snap.cpuPercent, snap.ramPercent);
        }

        Gdiplus::StringFormat sfMeasure(Gdiplus::StringFormat::GenericTypographic());
        sfMeasure.SetFormatFlags(Gdiplus::StringFormatFlagsMeasureTrailingSpaces | Gdiplus::StringFormatFlagsNoWrap);
        Gdiplus::RectF boundActual, boundStable;
        gM.MeasureString(text, -1, font, Gdiplus::PointF(0, 0), &sfMeasure, &boundActual);
        gM.MeasureString(L"CPU 99% | RAM 99%", -1, font, Gdiplus::PointF(0, 0), &sfMeasure, &boundStable);

        const float padX = 12.0f * uiScale;
        const float padY = 8.0f * uiScale;
        const float contentW = (std::max)(boundActual.Width, boundStable.Width);
        const float contentH = (std::max)(boundActual.Height, font->GetHeight(&gM));
        const int w = static_cast<int>(std::ceil(contentW + padX * 2.0f));
        const int h = static_cast<int>(std::ceil(contentH + padY * 2.0f));

        int renderW = 0, renderH = 0;
        Gdiplus::Graphics* g = BeginLayeredFrame(w, h, renderW, renderH);
        if (!g) return;

        DrawWidgetBackground(
            *g, Gdiplus::Rect(0, 0, renderW - 1, renderH - 1),
            static_cast<int>(std::lround(7.0f * uiScale)),
            Gdiplus::Color(255, 22, 26, 36),
            Gdiplus::Color(255, 12, 16, 24),
            Gdiplus::Color(220, 48, 60, 84));

        Gdiplus::SolidBrush brush(Gdiplus::Color(240, 245, 255));
        Gdiplus::StringFormat sfCenter(Gdiplus::StringFormat::GenericTypographic());
        sfCenter.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
        sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        g->DrawString(
            text, -1, font,
            Gdiplus::RectF(0.0f, 0.0f, static_cast<float>(renderW), static_cast<float>(renderH)),
            &sfCenter, &brush);

        CommitLayeredFrame();
    }

protected:
    InitialRect GetInitialRect(int screenW, int screenH) const override {
        return InitialRect{ (std::max)(24, screenW - 220), (std::max)(24, screenH - 120), 176, 36 };
    }

    void OnSyncDatasetSubscriptions(Monitor::IDatasetManager& dm, const std::string& subscriberKey) override {
        dm.UpdateSubscription(subscriberKey, Monitor::AppEnv::BuiltInLocalDatasetId(),
            Monitor::MetricField::Cpu | Monitor::MetricField::Ram);
    }
};

} // namespace

DECLARE_WIDGET_PLUGIN(MyWidget)
```

> [!IMPORTANT]
> **プラグイン内に `"windows_local_1"` のようなプラットフォーム固有 ID をハードコードしないでください**。将来のプラットフォーム（Linux / macOS）への移植性を保つため、常に `Monitor::AppEnv::BuiltInLocalDatasetId()` を使用してください。プラグインでデータセット選択機能を提供する場合は、`dm.ListDatasets()` でデータセットを列挙し（`desc.builtIn == true` がホストのローカル組み込みソースを示します）、選択された ID をウィジェット設定に保存してください。

---

## 3. ビルドとデプロイ

1. **Release x64 DLL のビルド**（ホストの `DeskMonitor.exe` / `WidgetSdk.dll` の ABI に合わせる）：
   ```powershell
   cmake -B build -A x64
   cmake --build build --config Release
   ```
2. **デプロイ**：生成された `build/Release/widgets/Minimal/`（または `Clock/`）フォルダを `DeskMonitor.exe` と同じ階層の `widgets/` ディレクトリにコピーし、アプリを再起動します。
3. **ローカライズ（`lang/*.json`）**：ホストは `widget.json` で定義された `"id"` をプラグイン翻訳のプレフィックスとして自動付与するため、プラグインの言語ファイル内では外側の `"WidgetId"` ラッパーを付けずフラットなキー構成（例：`{ "Menu": "時計", "Style": "スタイル" }`）にしてください。
4. **ローカライズ済み設定 IntelliSense（`schemas/*.schema.json`）**：プラグインフォルダ配下に `schemas/<lang>.schema.json` を追加し、`allOf` 内で `../../../schemas/<lang>/widget-base.schema.json` を参照することで、ユーザーは設定編集時にローカライズされた `$schema` の自動補完と説明を自動的に利用できます。
