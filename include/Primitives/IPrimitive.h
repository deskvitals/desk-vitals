#pragma once
#include "Common/Win32Common.h"
#include "Common/JsonValue.h"
#include "RenderContext.h"
#include <objidl.h>
#include <gdiplus.h>
#include <string>

namespace Monitor {

// 图元统一纯虚接口
class IPrimitive {
public:
    virtual ~IPrimitive() = default;

    virtual const std::string& GetType() const = 0;
    virtual const std::string& GetDisplayMode() const = 0;
    virtual bool IsActive(const RenderContext& ctx) const = 0;

    virtual float GetFixedX() const = 0;
    virtual float GetFixedY() const = 0;
    virtual void GetMargins(float& left, float& top, float& right, float& bottom) const = 0;

    virtual void Update(const RenderContext& ctx) = 0;
    virtual Gdiplus::SizeF Measure(Gdiplus::Graphics& g, const RenderContext& ctx, float scale) = 0;
    virtual void Render(Gdiplus::Graphics& g, const Gdiplus::RectF& bounds, const RenderContext& ctx, float scale) = 0;
    virtual void LoadFromJson(const JsonValue& json) = 0;
};

} // namespace Monitor
