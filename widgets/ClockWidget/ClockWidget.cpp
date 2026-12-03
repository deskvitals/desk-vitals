#include "Common/I18n.h"
#include "Common/StringUtil.h"
#include "Widgets/BaseWidget.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {

enum class ClockStyle {
    Digital = 0,
    Analog = 1
};

struct TimeZonePreset {
    const char* id;
    const char* langKey;
};

constexpr TimeZonePreset kTimeZonePresets[] = {
    { "local",                          "TzLocal" },
    { "UTC",                            "TzUtc" },
    { "Pacific Standard Time",          "TzLosAngeles" },
    { "Eastern Standard Time",          "TzNewYork" },
    { "E. South America Standard Time", "TzSaoPaulo" },
    { "GMT Standard Time",              "TzLondon" },
    { "W. Europe Standard Time",        "TzBerlin" },
    { "Russian Standard Time",          "TzMoscow" },
    { "Arabian Standard Time",          "TzDubai" },
    { "India Standard Time",            "TzNewDelhi" },
    { "SE Asia Standard Time",          "TzBangkok" },
    { "China Standard Time",            "TzBeijing" },
    { "Tokyo Standard Time",            "TzTokyo" },
    { "Korea Standard Time",            "TzSeoul" },
    { "AUS Eastern Standard Time",      "TzSydney" },
    { "New Zealand Standard Time",      "TzAuckland" },
};

bool TryParseFixedUtcOffsetMinutes(const std::string& raw, int& outMinutes) {
    if (raw.size() < 3) return false;
    if (_strnicmp(raw.c_str(), "UTC", 3) != 0) return false;
    if (raw.size() == 3) {
        outMinutes = 0;
        return true;
    }
    const char signChar = raw[3];
    if (signChar != '+' && signChar != '-') return false;
    const int sign = (signChar == '-') ? -1 : 1;
    const std::string rest = raw.substr(4);
    if (rest.empty()) return false;

    int hours = 0;
    int mins = 0;
    const size_t colonPos = rest.find(':');
    auto parseDigits = [](const std::string& s, int& outVal) -> bool {
        if (s.empty() || s.size() > 2) return false;
        int v = 0;
        for (char c : s) {
            if (!std::isdigit(static_cast<unsigned char>(c))) return false;
            v = v * 10 + (c - '0');
        }
        outVal = v;
        return true;
    };

    if (colonPos == std::string::npos) {
        if (!parseDigits(rest, hours)) return false;
    } else {
        if (!parseDigits(rest.substr(0, colonPos), hours)) return false;
        if (!parseDigits(rest.substr(colonPos + 1), mins)) return false;
        if (mins >= 60) return false;
    }
    if (hours > 14 || (hours == 14 && mins > 0)) return false;
    outMinutes = sign * (hours * 60 + mins);
    return true;
}

bool TryFindWindowsTimeZone(const std::string& tzId, DYNAMIC_TIME_ZONE_INFORMATION& outDtzi) {
    const std::wstring target = Monitor::StringUtil::Utf8ToWide(tzId);
    if (target.empty()) return false;
    DWORD idx = 0;
    while (true) {
        DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
        const DWORD rc = EnumDynamicTimeZoneInformation(idx++, &dtzi);
        if (rc == ERROR_NO_MORE_ITEMS) break;
        if (rc != ERROR_SUCCESS) continue;
        if (_wcsicmp(dtzi.TimeZoneKeyName, target.c_str()) == 0) {
            outDtzi = dtzi;
            return true;
        }
    }
    return false;
}

void ResolveClockSystemTime(const std::string& tzId, SYSTEMTIME& outSt) {
    if (tzId.empty() || _stricmp(tzId.c_str(), "local") == 0) {
        GetLocalTime(&outSt);
        return;
    }

    SYSTEMTIME utc{};
    GetSystemTime(&utc);

    if (_stricmp(tzId.c_str(), "UTC") == 0) {
        outSt = utc;
        return;
    }

    DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
    if (TryFindWindowsTimeZone(tzId, dtzi) && SystemTimeToTzSpecificLocalTimeEx(&dtzi, &utc, &outSt)) {
        return;
    }

    int offsetMinutes = 0;
    if (TryParseFixedUtcOffsetMinutes(tzId, offsetMinutes)) {
        FILETIME ft{};
        if (SystemTimeToFileTime(&utc, &ft)) {
            ULARGE_INTEGER uli{};
            uli.LowPart = ft.dwLowDateTime;
            uli.HighPart = ft.dwHighDateTime;
            const int64_t ticks = static_cast<int64_t>(offsetMinutes) * 60LL * 10000000LL;
            const int64_t adjusted = static_cast<int64_t>(uli.QuadPart) + ticks;
            if (adjusted >= 0) {
                uli.QuadPart = static_cast<ULONGLONG>(adjusted);
                ft.dwLowDateTime = uli.LowPart;
                ft.dwHighDateTime = uli.HighPart;
                if (FileTimeToSystemTime(&ft, &outSt)) {
                    return;
                }
            }
        }
    }

    GetLocalTime(&outSt);
}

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
        ResolveClockSystemTime(m_timeZone, st);
        m_lastDay = st.wDay;
        m_lastHour = st.wHour;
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
        const bool showSubRow = m_showDate || m_showWeekday;
        const int initW = (m_style == ClockStyle::Analog) ? 116 : (m_showSeconds ? 156 : 124);
        const int initH = (m_style == ClockStyle::Analog)
            ? (m_showTitle ? 140 : 114)
            : (36 + (showSubRow ? 18 : 0) + (m_showTitle ? 18 : 0));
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
        m_lastDay = -1;
        m_lastHour = -1;
        m_lastMinute = -1;
        m_lastSecond = -1;
        SyncTickerState();
    }

    void OnAnimationFrame(float dtSec) override {
        (void)dtSec;
        if (ShouldSkipRender()) return;
        SYSTEMTIME st{};
        ResolveClockSystemTime(m_timeZone, st);
        const bool timeChanged = m_showSeconds
            ? (st.wSecond != m_lastSecond || st.wMinute != m_lastMinute || st.wHour != m_lastHour || st.wDay != m_lastDay)
            : (st.wMinute != m_lastMinute || st.wHour != m_lastHour || st.wDay != m_lastDay);
        if (timeChanged) {
            Redraw();
        }
    }

    void OnLoadCustomConfig(const Monitor::JsonConfig& cfg) override {
        const std::string styleStr = cfg.GetString("Style", "digital");
        m_style = (styleStr == "analog") ? ClockStyle::Analog : ClockStyle::Digital;
        m_timeZone = cfg.GetString("TimeZone", "local");
        if (m_timeZone.empty()) m_timeZone = "local";
        m_showSeconds = cfg.GetBool("ShowSeconds", true);
        m_use24Hour = cfg.GetBool("Use24Hour", true);
        m_showDate = cfg.GetBool("ShowDate", true);
        m_showWeekday = cfg.GetBool("ShowWeekday", true);
        m_showTitle = cfg.GetBool("ShowTitle", true);
    }

    void OnSaveCustomConfig(Monitor::JsonConfig& cfg) const override {
        cfg.SetString("Style", (m_style == ClockStyle::Analog) ? "analog" : "digital");
        cfg.SetString("TimeZone", m_timeZone);
        cfg.SetBool("ShowSeconds", m_showSeconds);
        cfg.SetBool("Use24Hour", m_use24Hour);
        cfg.SetBool("ShowDate", m_showDate);
        cfg.SetBool("ShowWeekday", m_showWeekday);
        cfg.SetBool("ShowTitle", m_showTitle);
    }

    bool GetRenamePopupAnchorRect(const RECT& widgetRect, int defaultBoxW, int defaultBoxH, RECT& outRect) const override {
        const int widgetW = static_cast<int>(widgetRect.right - widgetRect.left);
        const int widgetH = static_cast<int>(widgetRect.bottom - widgetRect.top);
        const int popupW = (std::max)(84, (std::min)(defaultBoxW, widgetW - 8));
        const int centerY = (m_showTitle && m_titleCenterY > 0)
            ? m_titleCenterY
            : (std::max)(defaultBoxH / 2, widgetH - defaultBoxH / 2 - 2);
        outRect.left = widgetRect.left + (widgetW - popupW) / 2;
        outRect.top = widgetRect.top + centerY - (defaultBoxH / 2);
        outRect.right = outRect.left + popupW;
        outRect.bottom = outRect.top + defaultBoxH;
        return true;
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

        std::vector<Monitor::MenuNode> displayItems;
        displayItems.push_back(Monitor::MenuNode::Item("clock.seconds", Tr("ShowSeconds"), [this]() {
            m_showSeconds = !m_showSeconds;
            SaveWidgetConfig();
            m_lastSecond = -1;
            Redraw();
        }, m_showSeconds));
        displayItems.push_back(Monitor::MenuNode::Item("clock.weekday", Tr("ShowWeekday"), [this]() {
            m_showWeekday = !m_showWeekday;
            SaveWidgetConfig();
            Redraw();
        }, m_showWeekday));
        displayItems.push_back(Monitor::MenuNode::Item("clock.title", Tr("ShowTitle"), [this]() {
            m_showTitle = !m_showTitle;
            SaveWidgetConfig();
            Redraw();
        }, m_showTitle));
        if (m_style == ClockStyle::Digital) {
            displayItems.push_back(Monitor::MenuNode::Item("clock.24h", Tr("Use24Hour"), [this]() {
                m_use24Hour = !m_use24Hour;
                SaveWidgetConfig();
                Redraw();
            }, m_use24Hour));
            displayItems.push_back(Monitor::MenuNode::Item("clock.date", Tr("ShowDate"), [this]() {
                m_showDate = !m_showDate;
                SaveWidgetConfig();
                Redraw();
            }, m_showDate));
        }
        menu.AddSubmenu("clock.display", Tr("Display"), std::move(displayItems));

        std::vector<Monitor::MenuNode> tzItems;
        bool matchedPreset = false;
        for (size_t i = 0; i < std::size(kTimeZonePresets); ++i) {
            if (i == 1) {
                tzItems.push_back(Monitor::MenuNode::Separator("clock.tz.sep"));
            }
            const std::string tzId = kTimeZonePresets[i].id;
            const bool isSelected = (_stricmp(m_timeZone.c_str(), tzId.c_str()) == 0);
            if (isSelected) matchedPreset = true;
            tzItems.push_back(Monitor::MenuNode::Item(
                "clock.tz." + std::to_string(i),
                Tr(kTimeZonePresets[i].langKey),
                [this, tzId]() { SetTimeZone(tzId); },
                isSelected));
        }
        if (!matchedPreset && !m_timeZone.empty()) {
            tzItems.push_back(Monitor::MenuNode::Separator("clock.tz.custom.sep"));
            const std::string customId = m_timeZone;
            tzItems.push_back(Monitor::MenuNode::Item(
                "clock.tz.custom",
                Monitor::StringUtil::Utf8ToWide(customId),
                [this, customId]() { SetTimeZone(customId); },
                true));
        }
        if (Monitor::MenuNode* tzMenu = menu.AddSubmenu("clock.timezone", Tr("TimeZone"), std::move(tzItems))) {
            tzMenu->SetChildrenRadio();
        }
    }

private:
    ClockStyle m_style = ClockStyle::Digital;
    std::string m_timeZone = "local";
    bool m_showSeconds = true;
    bool m_use24Hour = true;
    bool m_showDate = true;
    bool m_showWeekday = true;
    bool m_showTitle = true;
    int m_lastDay = -1;
    int m_lastHour = -1;
    int m_lastMinute = -1;
    int m_lastSecond = -1;
    int m_titleCenterY = 0;

    std::wstring GetWeekdayLabel(WORD dayOfWeek) const {
        return Tr("Day" + std::to_string(dayOfWeek % 7));
    }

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

    void SetTimeZone(const std::string& tzId) {
        if (_stricmp(m_timeZone.c_str(), tzId.c_str()) == 0) return;
        m_timeZone = tzId;
        m_lastDay = -1;
        m_lastHour = -1;
        m_lastMinute = -1;
        m_lastSecond = -1;
        SaveWidgetConfig();
        Redraw();
    }

    void RenderDigital(const SYSTEMTIME& st) {
        const float scale = (GetScale() < 0.5f) ? 1.0f : GetScale();
        Gdiplus::Graphics& gM = m_canvas.GetMeasureGraphics();
        const float uiScale = scale * Monitor::RenderHelper::GetDpiScale(gM);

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
            L"Consolas", 14.5f * scale, Gdiplus::FontStyleBold);
        Gdiplus::StringFormat sfMeasure(Gdiplus::StringFormat::GenericTypographic());
        sfMeasure.SetFormatFlags(Gdiplus::StringFormatFlagsMeasureTrailingSpaces | Gdiplus::StringFormatFlagsNoWrap);

        const wchar_t* sampleTime = m_showSeconds
            ? (m_use24Hour ? L"88:88:88" : L"88:88:88 PM")
            : (m_use24Hour ? L"88:88" : L"88:88 PM");
        Gdiplus::RectF bTime, bSampleTime;
        gM.MeasureString(timeBuf, -1, timeFont, Gdiplus::PointF(0, 0), &sfMeasure, &bTime);
        gM.MeasureString(sampleTime, -1, timeFont, Gdiplus::PointF(0, 0), &sfMeasure, &bSampleTime);
        float maxW = (std::max)(bTime.Width, bSampleTime.Width);
        const float timeH = (std::max)(bTime.Height, timeFont->GetHeight(&gM));

        std::wstring subLine;
        const Gdiplus::Font* dateFont = Monitor::RenderHelper::GetCachedFont(
            L"Microsoft YaHei", 7.8f * scale, Gdiplus::FontStyleRegular);
        float subH = 0.0f;
        if (m_showDate || m_showWeekday) {
            if (m_showDate) {
                wchar_t dateBuf[48]{};
                GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, dateBuf, 48);
                subLine = dateBuf;
            }
            if (m_showWeekday) {
                const std::wstring wk = GetWeekdayLabel(st.wDayOfWeek);
                if (!subLine.empty()) {
                    subLine += L" · " + wk;
                } else {
                    subLine = wk;
                }
            }
            Gdiplus::RectF bSub;
            gM.MeasureString(subLine.c_str(), -1, dateFont, Gdiplus::PointF(0, 0), &sfMeasure, &bSub);
            maxW = (std::max)(maxW, bSub.Width);
            subH = (std::max)(bSub.Height, dateFont->GetHeight(&gM));
        }

        std::wstring titleText;
        const Gdiplus::Font* titleFont = Monitor::RenderHelper::GetCachedFont(
            L"Microsoft YaHei", 7.75f * scale, Gdiplus::FontStyleRegular);
        float titleH = 0.0f;
        if (m_showTitle) {
            titleText = GetMenuLabel();
            Gdiplus::RectF bTitle;
            gM.MeasureString(titleText.c_str(), -1, titleFont, Gdiplus::PointF(0, 0), &sfMeasure, &bTitle);
            maxW = (std::max)(maxW, bTitle.Width);
            titleH = (std::max)(bTitle.Height, titleFont->GetHeight(&gM));
        }

        const bool hasSubLine = !subLine.empty();
        const float padX = 12.0f * uiScale;
        const float padY = 7.0f * uiScale;
        const float subGap = 2.0f * uiScale;
        const float titleGap = hasSubLine ? (2.5f * uiScale) : (3.0f * uiScale);
        float contentH = timeH;
        if (hasSubLine) contentH += subGap + subH;
        if (m_showTitle) contentH += titleGap + titleH;

        const int targetW = static_cast<int>(std::ceil(maxW + padX * 2.0f));
        const int targetH = static_cast<int>(std::ceil(contentH + padY * 2.0f));

        int renderW = 0, renderH = 0;
        Gdiplus::Graphics* g = BeginLayeredFrame(targetW, targetH, renderW, renderH);
        if (!g) return;

        DrawWidgetBackground(
            *g,
            Gdiplus::Rect(0, 0, renderW - 1, renderH - 1),
            static_cast<int>(std::lround(8.0f * uiScale)),
            Gdiplus::Color(255, 22, 26, 38),
            Gdiplus::Color(255, 12, 16, 24),
            Gdiplus::Color(220, 56, 72, 102));

        Gdiplus::StringFormat sfCenter(Gdiplus::StringFormat::GenericTypographic());
        sfCenter.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
        sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        float curY = padY;
        Gdiplus::SolidBrush timeBrush(Gdiplus::Color(245, 241, 245, 249));
        g->DrawString(
            timeBuf, -1, timeFont,
            Gdiplus::RectF(0.0f, curY, static_cast<float>(renderW), timeH),
            &sfCenter, &timeBrush);
        curY += timeH;

        if (hasSubLine) {
            curY += subGap;
            Gdiplus::SolidBrush dateBrush(Gdiplus::Color(215, 41, 182, 246));
            g->DrawString(
                subLine.c_str(), -1, dateFont,
                Gdiplus::RectF(0.0f, curY, static_cast<float>(renderW), subH),
                &sfCenter, &dateBrush);
            curY += subH;
        }

        if (m_showTitle) {
            curY += titleGap;
            m_titleCenterY = static_cast<int>(std::lround(curY + titleH * 0.5f));
            Gdiplus::SolidBrush titleBrush(Gdiplus::Color(195, 165, 176, 198));
            g->DrawString(
                titleText.c_str(), -1, titleFont,
                Gdiplus::RectF(0.0f, curY, static_cast<float>(renderW), titleH),
                &sfCenter, &titleBrush);
        } else {
            m_titleCenterY = 0;
        }

        CommitLayeredFrame();
    }

    void RenderAnalog(const SYSTEMTIME& st) {
        const float scale = (GetScale() < 0.5f) ? 1.0f : GetScale();
        Gdiplus::Graphics& gM = m_canvas.GetMeasureGraphics();
        const float uiScale = scale * Monitor::RenderHelper::GetDpiScale(gM);
        const float dialSide = 114.0f * uiScale;

        std::wstring titleText;
        const Gdiplus::Font* titleFont = Monitor::RenderHelper::GetCachedFont(
            L"Microsoft YaHei", 7.75f * scale, Gdiplus::FontStyleRegular);
        float pillW = 0.0f;
        float pillH = 0.0f;
        const float titleGap = 3.5f * uiScale;
        const float bottomPad = 2.0f * uiScale;
        if (m_showTitle) {
            titleText = GetMenuLabel();
            Gdiplus::StringFormat sfMeasure(Gdiplus::StringFormat::GenericTypographic());
            sfMeasure.SetFormatFlags(Gdiplus::StringFormatFlagsMeasureTrailingSpaces | Gdiplus::StringFormatFlagsNoWrap);
            Gdiplus::RectF bTitle;
            gM.MeasureString(titleText.c_str(), -1, titleFont, Gdiplus::PointF(0, 0), &sfMeasure, &bTitle);
            const float titleH = (std::max)(bTitle.Height, titleFont->GetHeight(&gM));
            pillW = bTitle.Width + 16.0f * uiScale;
            pillH = titleH + 5.0f * uiScale;
        }

        const int targetW = static_cast<int>(std::ceil((std::max)(dialSide, pillW + 6.0f * uiScale)));
        const int targetH = m_showTitle
            ? static_cast<int>(std::ceil(dialSide + titleGap + pillH + bottomPad))
            : static_cast<int>(std::ceil(dialSide));

        int renderW = 0, renderH = 0;
        Gdiplus::Graphics* g = BeginLayeredFrame(targetW, targetH, renderW, renderH);
        if (!g) return;

        const float cx = renderW * 0.5f;
        const float cy = dialSide * 0.5f;
        const float radius = dialSide * 0.45f;
        const BYTE bgAlpha = Monitor::RenderHelper::OpacityToAlpha(GetOpacityMode());
        const BYTE rimAlpha = static_cast<BYTE>((std::max)(80, static_cast<int>(bgAlpha)));

        // 表盘底色（受全局透明度控制，刻度与指针始终清晰可读）
        if (bgAlpha > 0) {
            Gdiplus::LinearGradientBrush dialBrush(
                Gdiplus::PointF(cx, cy - radius),
                Gdiplus::PointF(cx, cy + radius),
                Gdiplus::Color(bgAlpha, 26, 32, 46),
                Gdiplus::Color(bgAlpha, 12, 16, 24));
            g->FillEllipse(&dialBrush, cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

            Gdiplus::Pen rimPen(Gdiplus::Color(rimAlpha, 72, 92, 128), (std::max)(1.2f, 1.4f * uiScale));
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
                (major ? 1.8f : 1.1f) * uiScale);
            tickPen.SetStartCap(Gdiplus::LineCapRound);
            tickPen.SetEndCap(Gdiplus::LineCapRound);
            g->DrawLine(
                &tickPen,
                cx + std::cos(ang) * rInner, cy + std::sin(ang) * rInner,
                cx + std::cos(ang) * rOuter, cy + std::sin(ang) * rOuter);
        }

        // 表盘下半部分中间位置嵌入星期几指示（位于指针下方层）
        if (m_showWeekday) {
            const std::wstring wkText = GetWeekdayLabel(st.wDayOfWeek);
            const Gdiplus::Font* wkFont = Monitor::RenderHelper::GetCachedFont(
                L"Microsoft YaHei", 7.0f * scale, Gdiplus::FontStyleBold);
            Gdiplus::StringFormat sfWk(Gdiplus::StringFormat::GenericTypographic());
            sfWk.SetFormatFlags(Gdiplus::StringFormatFlagsMeasureTrailingSpaces | Gdiplus::StringFormatFlagsNoWrap);
            Gdiplus::RectF bWk;
            g->MeasureString(wkText.c_str(), -1, wkFont, Gdiplus::PointF(0, 0), &sfWk, &bWk);
            const float wkH = (std::max)(bWk.Height, wkFont->GetHeight(g));
            const float badgeW = bWk.Width + 9.0f * uiScale;
            const float badgeH = wkH + 3.0f * uiScale;
            const float badgeX = cx - badgeW * 0.5f;
            const float badgeY = cy + radius * 0.44f - badgeH * 0.5f;

            if (bgAlpha > 0) {
                const INT bX = static_cast<INT>(std::lround(badgeX));
                const INT bY = static_cast<INT>(std::lround(badgeY));
                const INT bW = (std::max)(2, static_cast<INT>(std::lround(badgeW)));
                const INT bH = (std::max)(2, static_cast<INT>(std::lround(badgeH)));
                Gdiplus::GraphicsPath wkPath;
                Monitor::RenderHelper::BuildRoundedRectanglePath(
                    wkPath, Gdiplus::Rect(bX, bY, bW - 1, bH - 1), (std::max)(2, bH / 3));
                const BYTE plateAlpha = static_cast<BYTE>((std::min)(185, static_cast<int>(bgAlpha)));
                Gdiplus::SolidBrush wkBg(Gdiplus::Color(plateAlpha, 16, 22, 34));
                g->FillPath(&wkBg, &wkPath);
                Gdiplus::Pen wkBorder(Gdiplus::Color(static_cast<BYTE>((std::min)(110, static_cast<int>(rimAlpha))), 86, 110, 148), 1.0f);
                g->DrawPath(&wkBorder, &wkPath);
            }

            sfWk.SetAlignment(Gdiplus::StringAlignmentCenter);
            sfWk.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            Gdiplus::SolidBrush wkBrush(Gdiplus::Color(235, 138, 206, 248));
            g->DrawString(
                wkText.c_str(), -1, wkFont,
                Gdiplus::RectF(badgeX, badgeY, badgeW, badgeH),
                &sfWk, &wkBrush);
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
        drawHand(hourVal * 30.0f, 0.50f, 0.10f, 2.8f * uiScale, Gdiplus::Color(245, 241, 245, 249));
        drawHand(minVal * 6.0f, 0.72f, 0.12f, 2.0f * uiScale, Gdiplus::Color(245, 203, 213, 225));

        // 可选秒针
        if (m_showSeconds) {
            drawHand(static_cast<float>(st.wSecond) * 6.0f, 0.80f, 0.18f, 1.3f * uiScale, Gdiplus::Color(245, 41, 182, 246));
        }

        // 中心轴点
        const float capR = 3.0f * uiScale;
        Gdiplus::SolidBrush capBrush(Gdiplus::Color(255, 41, 182, 246));
        g->FillEllipse(&capBrush, cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);

        // 表盘下方标题标签
        if (m_showTitle) {
            const float pillX = (static_cast<float>(renderW) - pillW) * 0.5f;
            const float pillY = dialSide + titleGap;
            m_titleCenterY = static_cast<int>(std::lround(pillY + pillH * 0.5f));
            if (bgAlpha > 0) {
                const INT pX = static_cast<INT>(std::lround(pillX));
                const INT pY = static_cast<INT>(std::lround(pillY));
                const INT pW = (std::max)(2, static_cast<INT>(std::lround(pillW)));
                const INT pH = (std::max)(2, static_cast<INT>(std::lround(pillH)));
                Monitor::RenderHelper::DrawCardBackground(
                    *g, Gdiplus::Rect(pX, pY, pW - 1, pH - 1),
                    (std::max)(2, pH / 2), bgAlpha,
                    Gdiplus::Color(255, 22, 26, 38),
                    Gdiplus::Color(255, 12, 16, 24),
                    Gdiplus::Color(rimAlpha, 72, 92, 128),
                    1.0f);
            }
            Gdiplus::StringFormat sfCenter(Gdiplus::StringFormat::GenericTypographic());
            sfCenter.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
            sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
            sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            Gdiplus::SolidBrush titleBrush(Gdiplus::Color(225, 208, 218, 236));
            g->DrawString(
                titleText.c_str(), -1, titleFont,
                Gdiplus::RectF(pillX, pillY, pillW, pillH),
                &sfCenter, &titleBrush);
        } else {
            m_titleCenterY = 0;
        }

        CommitLayeredFrame();
    }
};

} // namespace

DECLARE_MULTI_WIDGET_PLUGIN(ClockWidget)
