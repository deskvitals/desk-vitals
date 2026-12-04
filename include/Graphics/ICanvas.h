#pragma once
#include "Common/SdkExport.h"
#include "Graphics/CanvasTypes.h"
#include <cstddef>
#include <string>

namespace Monitor {

// 跨平台轻量 2D 绘制接口（Windows -> GDI+，macOS -> CoreGraphics/CoreText，Linux -> Cairo/Pango）
class WIDGETSDK_API ICanvas {
public:
    virtual ~ICanvas() = default;

    // 渲染状态、裁剪与仿射变换栈
    virtual void Save() = 0;
    virtual void Restore() = 0;
    virtual void SetClipRect(const RectF& rect, bool intersect = true) = 0;
    virtual void SetClipPath(const Path2D& path, bool intersect = true) = 0;
    virtual void Translate(float dx, float dy) = 0;
    virtual void Rotate(float angleDeg) = 0;
    virtual void Scale(float sx, float sy) = 0;

    // 基础几何与路径绘制
    virtual void FillRect(const RectF& rect, Color color) = 0;
    virtual void FillLinearGradientRect(const RectF& rect, const LinearGradient& grad) = 0;
    virtual void StrokeRect(const RectF& rect, const StrokeStyle& stroke) = 0;

    virtual void FillRoundRect(const RectF& rect, float radius, Color color) = 0;
    virtual void FillLinearGradientRoundRect(const RectF& rect, float radius, const LinearGradient& grad) = 0;
    virtual void StrokeRoundRect(const RectF& rect, float radius, const StrokeStyle& stroke) = 0;

    virtual void FillEllipse(const RectF& rect, Color color) = 0;
    virtual void FillLinearGradientEllipse(const RectF& rect, const LinearGradient& grad) = 0;
    virtual void StrokeEllipse(const RectF& rect, const StrokeStyle& stroke) = 0;
    virtual void DrawArc(const RectF& rect, float startDeg, float sweepDeg, const StrokeStyle& stroke) = 0;

    virtual void DrawLine(PointF p0, PointF p1, const StrokeStyle& stroke) = 0;
    virtual void DrawLines(const PointF* pts, size_t count, const StrokeStyle& stroke) = 0;
    virtual void FillPolygon(const PointF* pts, size_t count, Color color) = 0;
    virtual void DrawPolygon(const PointF* pts, size_t count, const StrokeStyle& stroke) = 0;

    virtual void FillPath(const Path2D& path, Color color) = 0;
    virtual void FillLinearGradientPath(const Path2D& path, const LinearGradient& grad) = 0;
    virtual void StrokePath(const Path2D& path, const StrokeStyle& stroke) = 0;

    // DPI、字体度量与文本渲染
    virtual float GetDpiScale() const = 0;
    virtual float GetFontHeight(const FontSpec& font) const = 0;
    virtual float GetFontAscent(const FontSpec& font) const { return GetFontHeight(font) * 0.8f; }
    virtual SizeF MeasureText(const std::wstring& text, const FontSpec& font, const TextFormat& fmt = {}) const = 0;
    virtual void DrawText(const std::wstring& text, const RectF& bounds, const FontSpec& font, Color color, const TextFormat& fmt = {}) = 0;
    virtual void DrawTextAt(const std::wstring& text, PointF pt, const FontSpec& font, Color color, const TextFormat& fmt = {}) = 0;

    // 位图绘制（opacity 范围 0.0..1.0）
    virtual void DrawImage(const ImageAsset* image, const RectF& dstRect, float opacity = 1.0f) = 0;
};

// RAII 状态栈守卫：保证配对 Save/Restore，避免提前 return 遗留裁剪或变换
class CanvasSaveGuard {
public:
    explicit CanvasSaveGuard(ICanvas& canvas) : m_canvas(canvas) {
        m_canvas.Save();
    }
    ~CanvasSaveGuard() {
        m_canvas.Restore();
    }
    CanvasSaveGuard(const CanvasSaveGuard&) = delete;
    CanvasSaveGuard& operator=(const CanvasSaveGuard&) = delete;

private:
    ICanvas& m_canvas;
};

} // namespace Monitor
