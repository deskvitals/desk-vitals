#include "Common/AppEnv.h"
#include "Datasets/IDatasetManager.h"
#include "Widgets/BaseWidget.h"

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

        const float scale = GetScale() < 0.5f ? 1.0f : GetScale();
        const int w = static_cast<int>(180.0f * scale);
        const int h = static_cast<int>(40.0f * scale);

        int renderW = 0, renderH = 0;
        Gdiplus::Graphics* g = BeginLayeredFrame(w, h, renderW, renderH);
        if (!g) return;

        const BYTE alpha = Monitor::RenderHelper::OpacityToAlpha(GetOpacityMode());
        Monitor::RenderHelper::DrawCardBackground(
            *g, Gdiplus::Rect(0, 0, renderW - 1, renderH - 1),
            static_cast<int>(6 * scale), alpha,
            Gdiplus::Color(255, 20, 24, 34),
            Gdiplus::Color(255, 12, 16, 24),
            Gdiplus::Color(220, 46, 58, 82));

        const Gdiplus::Font* font = Monitor::RenderHelper::GetCachedFont(
            L"Segoe UI", 9.0f * scale, Gdiplus::FontStyleBold);
        Gdiplus::SolidBrush brush(Gdiplus::Color(240, 245, 255));
        wchar_t text[48];
        if (!snap.hasData) {
            swprintf_s(text, L"CPU - | RAM -");
        } else {
            swprintf_s(text, L"CPU %.0f%% | RAM %.0f%%", snap.cpuPercent, snap.ramPercent);
        }
        g->DrawString(text, -1, font, Gdiplus::PointF(12.0f * scale, 10.0f * scale), &brush);

        CommitLayeredFrame();
    }

protected:
    InitialRect GetInitialRect(int screenW, int screenH) const override {
        return InitialRect{ screenW - 220, screenH - 120, 180, 40 };
    }

    void OnSyncDatasetSubscriptions(Monitor::IDatasetManager& dm, const std::string& subscriberKey) override {
        dm.UpdateSubscription(subscriberKey, Monitor::AppEnv::BuiltInLocalDatasetId(),
            Monitor::MetricField::Cpu | Monitor::MetricField::Ram);
    }
};

} // namespace

DECLARE_WIDGET_PLUGIN(MinimalWidget)
