#pragma once
#include "Common/SdkExport.h"
#include "IPrimitive.h"
#include <cstdint>
#include <string>

namespace Monitor {

// 公共图元基类：统一处理坐标/尺寸/边距、#RRGGBB/#AARRGGBB 解析与可见条件判断
class WIDGETSDK_API BasePrimitive : public IPrimitive {
public:
    bool IsActive(const RenderContext& ctx) const override;
    void Update(const RenderContext& ctx) override {}
    void LoadFromJson(const JsonValue& json) override;
    void GetMargins(float& left, float& top, float& right, float& bottom) const override;
    float GetFixedX() const override { return m_x; }
    float GetFixedY() const override { return m_y; }

protected:
    static void ParseEdgeInsets(const JsonValue& json, const char* keyPrefix,
        float& left, float& top, float& right, float& bottom);
    static Color ParseColor(const std::string& colorStr, Color defColor);
    static Color ApplyAlphaOverride(Color c, uint8_t newAlpha);
    static void FillAndStrokeRect(ICanvas& canvas, const RectF& rect, float radius,
        Color bgColor, Color borderColor, float borderWidth);

    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_width = -1.0f;  // <0 表示由内容或父容器自适应决定
    float m_height = -1.0f; // <0 表示自适应
    float m_marginLeft = 0.0f;
    float m_marginTop = 0.0f;
    float m_marginRight = 0.0f;
    float m_marginBottom = 0.0f;
    bool m_visible = true;
    std::string m_displayMode = "always"; // always | full | minimal | <customMode>
};

} // namespace Monitor
