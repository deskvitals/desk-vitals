#pragma once
#include "Common/SdkExport.h"
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace Monitor {

struct Color {
    uint32_t argb = 0xFF000000u;

    constexpr Color() = default;
    constexpr explicit Color(uint32_t argbValue) : argb(argbValue) {}
    constexpr Color(uint8_t a, uint8_t r, uint8_t g, uint8_t b)
        : argb((static_cast<uint32_t>(a) << 24) |
               (static_cast<uint32_t>(r) << 16) |
               (static_cast<uint32_t>(g) << 8) |
               static_cast<uint32_t>(b)) {}
    constexpr Color(uint8_t r, uint8_t g, uint8_t b)
        : Color(255, r, g, b) {}

    static constexpr Color FromArgb(uint8_t a, uint8_t r, uint8_t g, uint8_t b) {
        return Color(a, r, g, b);
    }

    constexpr uint8_t GetA() const { return static_cast<uint8_t>((argb >> 24) & 0xFFu); }
    constexpr uint8_t GetR() const { return static_cast<uint8_t>((argb >> 16) & 0xFFu); }
    constexpr uint8_t GetG() const { return static_cast<uint8_t>((argb >> 8) & 0xFFu); }
    constexpr uint8_t GetB() const { return static_cast<uint8_t>(argb & 0xFFu); }
    constexpr uint32_t GetValue() const { return argb; }

    Color WithAlpha(uint8_t a) const { return Color(a, GetR(), GetG(), GetB()); }
    Color ScaleAlpha(float alphaScale) const {
        const float scaled = static_cast<float>(GetA()) * std::clamp(alphaScale, 0.0f, 1.0f);
        const uint8_t a = static_cast<uint8_t>(std::clamp(scaled, 0.0f, 255.0f));
        return Color(a, GetR(), GetG(), GetB());
    }

    bool operator==(const Color& o) const { return argb == o.argb; }
    bool operator!=(const Color& o) const { return argb != o.argb; }
};

struct PointI {
    int x = 0;
    int y = 0;
};

struct PointF {
    float x = 0.0f;
    float y = 0.0f;
};

struct SizeF {
    float width = 0.0f;
    float height = 0.0f;
};

struct RectI {
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;

    constexpr int Left() const { return x; }
    constexpr int Top() const { return y; }
    constexpr int Right() const { return x + width; }
    constexpr int Bottom() const { return y + height; }
    bool Contains(int px, int py) const {
        return px >= x && px < Right() && py >= y && py < Bottom();
    }
};

struct RectF {
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;

    constexpr float Left() const { return x; }
    constexpr float Top() const { return y; }
    constexpr float Right() const { return x + width; }
    constexpr float Bottom() const { return y + height; }
    bool Contains(float px, float py) const {
        return px >= x && px <= Right() && py >= y && py <= Bottom();
    }
    bool Contains(const PointF& pt) const { return Contains(pt.x, pt.y); }
};

enum class FontStyle : uint32_t {
    Regular    = 0,
    Bold       = 1 << 0,
    Italic     = 1 << 1,
    BoldItalic = Bold | Italic,
};

struct FontSpec {
    std::wstring family = L"Segoe UI";
    float sizePt = 9.0f;
    FontStyle style = FontStyle::Regular;

    bool operator==(const FontSpec& o) const {
        return sizePt == o.sizePt && style == o.style && family == o.family;
    }
};

enum class TextAlign : uint8_t {
    Near   = 0, // Left / Top
    Center = 1,
    Far    = 2, // Right / Bottom
};

struct TextFormat {
    TextAlign align = TextAlign::Near;
    TextAlign vAlign = TextAlign::Near;
    bool noWrap = true;
    bool measureTrailingSpaces = true;
    bool ellipsis = false;
};

enum class LineCap : uint8_t {
    Flat  = 0,
    Round = 1,
};

enum class LineJoin : uint8_t {
    Miter = 0,
    Round = 1,
};

struct StrokeStyle {
    Color color;
    float width = 1.0f;
    LineCap startCap = LineCap::Flat;
    LineCap endCap = LineCap::Flat;
    LineJoin join = LineJoin::Miter;

    StrokeStyle() = default;
    StrokeStyle(Color c, float w = 1.0f, LineCap cap = LineCap::Flat, LineJoin lj = LineJoin::Miter)
        : color(c), width(w), startCap(cap), endCap(cap), join(lj) {}
    StrokeStyle(Color c, float w, LineCap sc, LineCap ec, LineJoin lj)
        : color(c), width(w), startCap(sc), endCap(ec), join(lj) {}
};

struct LinearGradient {
    PointF p0;
    PointF p1;
    Color c0;
    Color c1;

    static LinearGradient Vertical(const RectF& r, Color top, Color bottom) {
        return { { r.x, r.y }, { r.x, r.Bottom() }, top, bottom };
    }
    static LinearGradient Horizontal(const RectF& r, Color left, Color right) {
        return { { r.x, r.y }, { r.Right(), r.y }, left, right };
    }
};

enum class PathCmdKind : uint8_t {
    MoveTo = 0,
    LineTo,
    BezierTo,
    Arc,
    Curve,
    Close,
};

struct PathCommand {
    PathCmdKind kind = PathCmdKind::MoveTo;
    float a = 0.0f, b = 0.0f, c = 0.0f, d = 0.0f, e = 0.0f, f = 0.0f;
    std::vector<PointF> points;
    float tension = 0.5f;
};

// 纯值语义矢量路径容器：不绑定具体图形后端，交由 GDI+ / CoreGraphics / Cairo 重放
class WIDGETSDK_API Path2D {
public:
    void Clear() { m_cmds.clear(); }
    bool Empty() const { return m_cmds.empty(); }
    const std::vector<PathCommand>& Commands() const { return m_cmds; }

    void MoveTo(float x, float y) {
        PathCommand cmd;
        cmd.kind = PathCmdKind::MoveTo;
        cmd.a = x; cmd.b = y;
        m_cmds.push_back(cmd);
    }

    void LineTo(float x, float y) {
        PathCommand cmd;
        cmd.kind = PathCmdKind::LineTo;
        cmd.a = x; cmd.b = y;
        m_cmds.push_back(cmd);
    }

    void AddLine(float x0, float y0, float x1, float y1) {
        MoveTo(x0, y0);
        LineTo(x1, y1);
    }

    void BezierTo(float c1x, float c1y, float c2x, float c2y, float x, float y) {
        PathCommand cmd;
        cmd.kind = PathCmdKind::BezierTo;
        cmd.a = c1x; cmd.b = c1y;
        cmd.c = c2x; cmd.d = c2y;
        cmd.e = x;   cmd.f = y;
        m_cmds.push_back(cmd);
    }

    void AddArc(float x, float y, float w, float h, float startDeg, float sweepDeg) {
        PathCommand cmd;
        cmd.kind = PathCmdKind::Arc;
        cmd.a = x; cmd.b = y; cmd.c = w; cmd.d = h;
        cmd.e = startDeg; cmd.f = sweepDeg;
        m_cmds.push_back(cmd);
    }

    void AddCurve(const PointF* pts, size_t count, float tension = 0.5f) {
        if (!pts || count < 2) return;
        PathCommand cmd;
        cmd.kind = PathCmdKind::Curve;
        cmd.points.assign(pts, pts + count);
        cmd.tension = tension;
        m_cmds.push_back(std::move(cmd));
    }

    void AddPolygon(const PointF* pts, size_t count) {
        if (!pts || count < 2) return;
        MoveTo(pts[0].x, pts[0].y);
        for (size_t i = 1; i < count; ++i) {
            LineTo(pts[i].x, pts[i].y);
        }
        CloseFigure();
    }

    void AddRoundRect(const RectF& r, float rTL, float rTR, float rBR, float rBL) {
        const float maxR = (std::min)(r.width, r.height) * 0.5f;
        rTL = std::clamp(rTL, 0.0f, maxR);
        rTR = std::clamp(rTR, 0.0f, maxR);
        rBR = std::clamp(rBR, 0.0f, maxR);
        rBL = std::clamp(rBL, 0.0f, maxR);
        if (rTL > 0.5f) AddArc(r.x, r.y, rTL * 2.0f, rTL * 2.0f, 180.0f, 90.0f);
        else MoveTo(r.x, r.y);
        if (rTR > 0.5f) AddArc(r.Right() - rTR * 2.0f, r.y, rTR * 2.0f, rTR * 2.0f, 270.0f, 90.0f);
        else LineTo(r.Right(), r.y);
        if (rBR > 0.5f) AddArc(r.Right() - rBR * 2.0f, r.Bottom() - rBR * 2.0f, rBR * 2.0f, rBR * 2.0f, 0.0f, 90.0f);
        else LineTo(r.Right(), r.Bottom());
        if (rBL > 0.5f) AddArc(r.x, r.Bottom() - rBL * 2.0f, rBL * 2.0f, rBL * 2.0f, 90.0f, 90.0f);
        else LineTo(r.x, r.Bottom());
        CloseFigure();
    }

    void AddRoundRect(const RectF& r, float radius) {
        AddRoundRect(r, radius, radius, radius, radius);
    }

    void AddEllipse(const RectF& r) {
        AddArc(r.x, r.y, r.width, r.height, 0.0f, 360.0f);
        CloseFigure();
    }

    void CloseFigure() {
        PathCommand cmd;
        cmd.kind = PathCmdKind::Close;
        m_cmds.push_back(cmd);
    }

private:
    std::vector<PathCommand> m_cmds;
};

// 跨平台只读图片资产抽象（由 RenderHelper 按路径缓存并自动管理后端纹理/位图句柄）
class WIDGETSDK_API ImageAsset {
public:
    virtual ~ImageAsset() = default;
    virtual int GetWidth() const = 0;
    virtual int GetHeight() const = 0;
    virtual void* GetNativeHandle() const = 0;
};

} // namespace Monitor
