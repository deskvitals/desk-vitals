#include "Common/I18n.h"
#include "Common/StringUtil.h"
#include "Widgets/BaseWidget.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {

enum class ClockStyle {
    Digital = 0,
    Analog = 1
};

class ClockWidget : public Monitor::BaseWidget {
public:
    explicit ClockWidget(Monitor::IWidgetHost* host, std::string instanceId = "")
        : BaseWidget(host, std::move(instanceId)) {
        m_layer = 1;
    }

    ~ClockWidget() override {
        StopAnimationLoop();
    }

    bool DrawMenuIcon(Gdiplus::Graphics& g, float sizePx) const override {
        // 与内置组件一致的 Win11 Fluent 细线条风格：钛银灰表圈 + 清蔚蓝指针
        const float stroke = (std::max)(1.0f, sizePx * 0.06f);
        const float cx = sizePx * 0.5f;
        const float cy = sizePx * 0.5f;
        const float r = sizePx * 0.35f;

        Gdiplus::Pen ringPen(Gdiplus::Color(255, 146, 158, 174), stroke);
        g.DrawEllipse(&ringPen, cx - r, cy - r, r * 2.0f, r * 2.0f);

        Gdiplus::Pen handPen(Gdiplus::Color(255, 56, 174, 232), stroke);
        handPen.SetStartCap(Gdiplus::LineCapRound);
        handPen.SetEndCap(Gdiplus::LineCapRound);
        handPen.SetLineJoin(Gdiplus::LineJoinRound);
        const Gdiplus::PointF hands[] = {
            { cx, cy - r * 0.56f },
            { cx, cy },
            { cx + r * 0.46f, cy + r * 0.14f }
        };
        g.DrawLines(&handPen, hands, 3);
        return true;
    }

    void Redraw() override {
        if (ShouldSkipRender()) return;
        if (HasCustomLayout() && RenderCustomLayout()) return;

        SYSTEMTIME st{};
        GetLocalTime(&st);
        m_lastMinute = st.wMinute;
        m_lastSecond = st.wSecond;

        if (m_style == ClockStyle::Analog) {
            RenderAnalog(st);
        } else {
            RenderDigital(st);
        }
    }

protected:
    InitialRect GetInitialRect(int screenW, int screenH) const override {
        const int initW = (m_style == ClockStyle::Analog) ? 118 : (m_showSeconds ? 168 : 134);
        const int initH = (m_style == ClockStyle::Analog) ? 118 : (m_showDate ? 56 : 40);
        return InitialRect{ (std::max)(24, screenW - initW - 36), (std::max)(24, screenH / 5), initW, initH };
    }

    void OnInitialized() override {
        SyncTickerState();
    }

    void OnVisibilityChanged(bool visible) override {
        (void)visible;
        SyncTickerState();
    }

    void OnRefresh() override {
        m_lastMinute = -1;
        m_lastSecond = -1;
        SyncTickerState();
    }

    void OnAnimationFrame(float dtSec) override {
        (void)dtSec;
        if (ShouldSkipRender()) return;
        SYSTEMTIME st{};
        GetLocalTime(&st);
        const bool timeChanged = m_showSeconds
            ? (st.wSecond != m_lastSecond || st.wMinute != m_lastMinute)
            : (st.wMinute != m_lastMinute);
        if (timeChanged) {
            Redraw();
        }
    }

    void OnLoadCustomConfig(const Monitor::JsonConfig& cfg) override {
        const std::string styleStr = cfg.GetString("Style", "digital");
        m_style = (styleStr == "analog") ? ClockStyle::Analog : ClockStyle::Digital;
        m_showSeconds = cfg.GetBool("ShowSeconds", true);
        m_use24Hour = cfg.GetBool("Use24Hour", true);
        m_showDate = cfg.GetBool("ShowDate", true);
    }

    void OnSaveCustomConfig(Monitor::JsonConfig& cfg) const override {
        cfg.SetString("Style", (m_style == ClockStyle::Analog) ? "analog" : "digital");
        cfg.SetBool("ShowSeconds", m_showSeconds);
        cfg.SetBool("Use24Hour", m_use24Hour);
        cfg.SetBool("ShowDate", m_showDate);
    }

    void OnBuildCustomSubmenus(Monitor::MenuBuilder& menu) override {
        std::vector<Monitor::MenuNode> styleItems;
        styleItems.push_back(Monitor::MenuNode::Item(
            "clock.style.digital", Tr("StyleDigital"),
            [this]() { SetStyle(ClockStyle::Digital); },
            m_style == ClockStyle::Digital));
        styleItems.push_back(Monitor::MenuNode::Item(
            "clock.style.analog", Tr("StyleAnalog"),
            [this]() { SetStyle(ClockStyle::Analog); },
            m_style == ClockStyle::Analog));

        if (Monitor::MenuNode* styleMenu = menu.AddSubmenu("clock.style", Tr("Style"), std::move(styleItems))) {
            styleMenu->SetChildrenRadio();
        }

        menu.AddItem("clock.seconds", Tr("ShowSeconds"), [this]() {
            m_showSeconds = !m_showSeconds;
            SaveWidgetConfig();
            m_lastSecond = -1;
            Redraw();
        }, m_showSeconds);

        if (m_style == ClockStyle::Digital) {
            menu.AddItem("clock.24h", Tr("Use24Hour"), [this]() {
                m_use24Hour = !m_use24Hour;
                SaveWidgetConfig();
                Redraw();
            }, m_use24Hour);

            menu.AddItem("clock.date", Tr("ShowDate"), [this]() {
                m_showDate = !m_showDate;
                SaveWidgetConfig();
                Redraw();
            }, m_showDate);
        }
    }

private:
    ClockStyle m_style = ClockStyle::Digital;
    bool m_showSeconds = true;
    bool m_use24Hour = true;
    bool m_showDate = true;
    int m_lastMinute = -1;
    int m_lastSecond = -1;

    void SyncTickerState() {
        if (IsWindowShownAllowed()) {
            // 200ms 轻量检查秒/分跳变，仅实际跨秒或跨分钟时才触发重绘
            StartAnimationLoop(200);
        } else {
            StopAnimationLoop();
        }
    }

    void SetStyle(ClockStyle style) {
        if (m_style == style) return;
        m_style = style;
        SaveWidgetConfig();
        Redraw();
    }

    void RenderDigital(const SYSTEMTIME& st) {
        const float scale = (GetScale() < 0.5f) ? 1.0f : GetScale();
        const int baseW = m_showSeconds
            ? (m_use24Hour ? 156 : 182)
            : (m_use24Hour ? 116 : 144);
        const int baseH = m_showDate ? 58 : 40;
        const int targetW = static_cast<int>(std::lround(baseW * scale));
        const int targetH = static_cast<int>(std::lround(baseH * scale));

        int renderW = 0, renderH = 0;
        Gdiplus::Graphics* g = BeginLayeredFrame(targetW, targetH, renderW, renderH);
        if (!g) return;

        DrawWidgetBackground(
            *g,
            Gdiplus::Rect(0, 0, renderW - 1, renderH - 1),
            static_cast<int>(std::lround(8.0f * scale)),
            Gdiplus::Color(255, 22, 26, 38),
            Gdiplus::Color(255, 12, 16, 24),
            Gdiplus::Color(220, 56, 72, 102));

        int displayHour = st.wHour;
        const wchar_t* ampm = L"";
        if (!m_use24Hour) {
            ampm = (st.wHour >= 12) ? L" PM" : L" AM";
            displayHour = st.wHour % 12;
            if (displayHour == 0) displayHour = 12;
        }

        wchar_t timeBuf[32]{};
        if (m_showSeconds) {
            swprintf_s(timeBuf, L"%02d:%02d:%02d%s", displayHour, st.wMinute, st.wSecond, ampm);
        } else {
            swprintf_s(timeBuf, L"%02d:%02d%s", displayHour, st.wMinute, ampm);
        }

        const Gdiplus::Font* timeFont = Monitor::RenderHelper::GetCachedFont(
            L"Consolas", (m_showDate ? 15.0f : 14.5f) * scale, Gdiplus::FontStyleBold);
        Gdiplus::SolidBrush timeBrush(Gdiplus::Color(245, 241, 245, 249));
        Gdiplus::StringFormat sfCenter;
        sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
        sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        const float padY = m_showDate ? (6.0f * scale) : 0.0f;
        const float timeH = m_showDate ? (30.0f * scale) : static_cast<float>(renderH);
        g->DrawString(
            timeBuf, -1, timeFont,
            Gdiplus::RectF(0.0f, padY, static_cast<float>(renderW), timeH),
            &sfCenter, &timeBrush);

        if (m_showDate) {
            wchar_t dateBuf[48]{};
            GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, dateBuf, 48);
            const Gdiplus::Font* dateFont = Monitor::RenderHelper::GetCachedFont(
                L"Segoe UI", 8.2f * scale, Gdiplus::FontStyleRegular);
            Gdiplus::SolidBrush dateBrush(Gdiplus::Color(210, 41, 182, 246));
            g->DrawString(
                dateBuf, -1, dateFont,
                Gdiplus::RectF(0.0f, 33.0f * scale, static_cast<float>(renderW), 18.0f * scale),
                &sfCenter, &dateBrush);
        }

        CommitLayeredFrame();
    }

    void RenderAnalog(const SYSTEMTIME& st) {
        const float scale = (GetScale() < 0.5f) ? 1.0f : GetScale();
        const int side = static_cast<int>(std::lround(118.0f * scale));

        int renderW = 0, renderH = 0;
        Gdiplus::Graphics* g = BeginLayeredFrame(side, side, renderW, renderH);
        if (!g) return;

        const float minSide = static_cast<float>((std::min)(renderW, renderH));
        const float cx = renderW * 0.5f;
        const float cy = renderH * 0.5f;
        const float radius = minSide * 0.45f;
        const BYTE bgAlpha = Monitor::RenderHelper::OpacityToAlpha(GetOpacityMode());

        // 表盘底色（受全局透明度控制，刻度与指针始终清晰可读）
        if (bgAlpha > 0) {
            Gdiplus::LinearGradientBrush dialBrush(
                Gdiplus::PointF(cx, cy - radius),
                Gdiplus::PointF(cx, cy + radius),
                Gdiplus::Color(bgAlpha, 26, 32, 46),
                Gdiplus::Color(bgAlpha, 12, 16, 24));
            g->FillEllipse(&dialBrush, cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

            const BYTE rimAlpha = static_cast<BYTE>((std::max)(80, static_cast<int>(bgAlpha)));
            Gdiplus::Pen rimPen(Gdiplus::Color(rimAlpha, 72, 92, 128), (std::max)(1.2f, 1.4f * scale));
            g->DrawEllipse(&rimPen, cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
        }

        // 12 整点刻度
        constexpr float kPi = 3.14159265358979323846f;
        for (int i = 0; i < 12; ++i) {
            const bool major = (i % 3 == 0);
            const float ang = (static_cast<float>(i) * 30.0f - 90.0f) * (kPi / 180.0f);
            const float rOuter = radius * 0.88f;
            const float rInner = radius * (major ? 0.72f : 0.80f);
            Gdiplus::Pen tickPen(
                major ? Gdiplus::Color(235, 226, 232, 240) : Gdiplus::Color(160, 148, 163, 184),
                (major ? 1.8f : 1.1f) * scale);
            tickPen.SetStartCap(Gdiplus::LineCapRound);
            tickPen.SetEndCap(Gdiplus::LineCapRound);
            g->DrawLine(
                &tickPen,
                cx + std::cos(ang) * rInner, cy + std::sin(ang) * rInner,
                cx + std::cos(ang) * rOuter, cy + std::sin(ang) * rOuter);
        }

        const float sec = m_showSeconds ? static_cast<float>(st.wSecond) : 0.0f;
        const float minVal = static_cast<float>(st.wMinute) + sec / 60.0f;
        const float hourVal = static_cast<float>(st.wHour % 12) + minVal / 60.0f;

        auto drawHand = [&](float degFromTop, float lenRatio, float tailRatio, float widthPx, Gdiplus::Color color) {
            const float rad = (degFromTop - 90.0f) * (kPi / 180.0f);
            const float dx = std::cos(rad);
            const float dy = std::sin(rad);
            Gdiplus::Pen pen(color, widthPx);
            pen.SetStartCap(Gdiplus::LineCapRound);
            pen.SetEndCap(Gdiplus::LineCapRound);
            g->DrawLine(
                &pen,
                cx - dx * (radius * tailRatio), cy - dy * (radius * tailRatio),
                cx + dx * (radius * lenRatio), cy + dy * (radius * lenRatio));
        };

        // 时针、分针
        drawHand(hourVal * 30.0f, 0.50f, 0.10f, 2.8f * scale, Gdiplus::Color(245, 241, 245, 249));
        drawHand(minVal * 6.0f, 0.72f, 0.12f, 2.0f * scale, Gdiplus::Color(245, 203, 213, 225));

        // 可选秒针
        if (m_showSeconds) {
            drawHand(static_cast<float>(st.wSecond) * 6.0f, 0.80f, 0.18f, 1.3f * scale, Gdiplus::Color(245, 41, 182, 246));
        }

        // 中心轴点
        const float capR = 3.0f * scale;
        Gdiplus::SolidBrush capBrush(Gdiplus::Color(255, 41, 182, 246));
        g->FillEllipse(&capBrush, cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);

        CommitLayeredFrame();
    }
};

} // namespace

DECLARE_MULTI_WIDGET_PLUGIN(ClockWidget)
