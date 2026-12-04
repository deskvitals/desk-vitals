#pragma once
#include "Common/JsonValue.h"
#include "Common/SdkExport.h"
#include "Graphics/ICanvas.h"
#include "RenderContext.h"
#include <string>

namespace Monitor {

// 跨平台纯虚 UI 渲染图元接口（基于 ICanvas 抽象绘制）
class WIDGETSDK_API IPrimitive {
public:
    virtual ~IPrimitive() = default;

    virtual const std::string& GetType() const = 0;
    virtual bool IsActive(const RenderContext& ctx) const = 0;
    virtual void Update(const RenderContext& ctx) = 0;
    virtual SizeF Measure(ICanvas& canvas, const RenderContext& ctx, float scale) = 0;
    virtual void Render(ICanvas& canvas, const RectF& bounds, const RenderContext& ctx, float scale) = 0;
    virtual void LoadFromJson(const JsonValue& json) = 0;

    virtual void GetMargins(float& left, float& top, float& right, float& bottom) const = 0;
    virtual float GetFixedX() const = 0;
    virtual float GetFixedY() const = 0;
};

} // namespace Monitor
