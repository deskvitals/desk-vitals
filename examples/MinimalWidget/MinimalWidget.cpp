#include "Common/AppEnv.h"
#include "Datasets/IDatasetManager.h"
#include "Widgets/BaseWidget.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cwchar>

namespace {

class MinimalWidget : public Monitor::BaseWidget {
public:
    explicit MinimalWidget(Monitor::IWidgetHost* host)
        : BaseWidget(host) {
        m_layer = 1;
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
        Monitor::ICanvas& measureCanvas = m_canvas.GetMeasureCanvas();
        const float uiScale = scale * measureCanvas.GetDpiScale();

        const Monitor::FontSpec font{ L"Segoe UI", 9.0f * scale, Monitor::FontStyle::Bold };

        wchar_t text[48]{};
        if (!snap.hasData) {
            std::swprintf(text, std::size(text), L"CPU -- | RAM --");
        } else {
            std::swprintf(text, std::size(text), L"CPU %.0f%% | RAM %.0f%%", snap.cpuPercent, snap.ramPercent);
        }

        const Monitor::TextFormat fmtMeasure;
        const Monitor::SizeF boundActual = measureCanvas.MeasureText(text, font, fmtMeasure);
        const Monitor::SizeF boundStable = measureCanvas.MeasureText(L"CPU 99% | RAM 99%", font, fmtMeasure);
        const float fontH = measureCanvas.GetFontHeight(font);

        const float padX = 12.0f * uiScale;
        const float padY = 8.0f * uiScale;
        const float contentW = (std::max)(boundActual.width, boundStable.width);
        const float contentH = (std::max)(boundActual.height, fontH);
        const int w = static_cast<int>(std::ceil(contentW + padX * 2.0f));
        const int h = static_cast<int>(std::ceil(contentH + padY * 2.0f));

        int renderW = 0, renderH = 0;
        Monitor::ICanvas* canvas = BeginLayeredFrame(w, h, renderW, renderH);
        if (!canvas) return;

        DrawWidgetBackground(
            *canvas,
            Monitor::RectF{ 0.0f, 0.0f, static_cast<float>(renderW - 1), static_cast<float>(renderH - 1) },
            std::round(7.0f * uiScale),
            Monitor::Color(255, 22, 26, 36),
            Monitor::Color(255, 12, 16, 24),
            Monitor::Color(220, 48, 60, 84));

        Monitor::TextFormat fmtCenter;
        fmtCenter.align = Monitor::TextAlign::Center;
        fmtCenter.vAlign = Monitor::TextAlign::Center;
        canvas->DrawText(
            text,
            Monitor::RectF{ 0.0f, 0.0f, static_cast<float>(renderW), static_cast<float>(renderH) },
            font,
            Monitor::Color(240, 245, 255),
            fmtCenter);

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

DECLARE_WIDGET_PLUGIN(MinimalWidget)
