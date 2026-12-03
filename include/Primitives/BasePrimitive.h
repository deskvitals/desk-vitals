#pragma once
#include "Common/SdkExport.h"
#include "IPrimitive.h"

namespace Monitor {

// 图元抽象基类：封装通用几何属性、边距、displayMode 场景显隐与颜色解析工具
class WIDGETSDK_API BasePrimitive : public IPrimitive {
public:
    ~BasePrimitive() override = default;

    const std::string& GetDisplayMode() const override { return m_displayMode; }
    bool IsActive(const RenderContext& ctx) const override;

    float GetFixedX() const override { return m_x; }
    float GetFixedY() const override { return m_y; }
    void GetMargins(float& left, float& top, float& right, float& bottom) const override;

    void Update(const RenderContext& ctx) override {}
    void LoadFromJson(const JsonValue& json) override;

    static Gdiplus::Color ParseColor(const std::string& colorStr, Gdiplus::Color defColor);

protected:
    static void ParseEdgeInsets(const JsonValue& json, const char* keyPrefix,
        float& left, float& top, float& right, float& bottom);
    static Gdiplus::Color ApplyAlphaOverride(Gdiplus::Color c, BYTE newAlpha);
    static void FillAndStrokeRect(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius,
        Gdiplus::Color bgColor, Gdiplus::Color borderColor, float borderWidth);
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_width = -1.0f;   // < 0 表示由内容自动测量撑开
    float m_height = -1.0f;
    float m_marginLeft = 0.0f;
    float m_marginTop = 0.0f;
    float m_marginRight = 0.0f;
    float m_marginBottom = 0.0f;
    bool m_visible = true;
    std::string m_displayMode = "always";
};

} // namespace Monitor
