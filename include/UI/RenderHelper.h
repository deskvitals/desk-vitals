#pragma once
#include "Common/SdkExport.h"
#include "Graphics/ICanvas.h"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace Monitor {

struct BackgroundImageSpec {
    std::wstring resolvedPath;
    std::string mode = "cover"; // cover | contain | stretch | center
    float opacity = 1.0f;
};

struct InlineTextRun {
    std::wstring text;
    FontSpec font;
    Color color;
    bool alignBaseline = false; // true: 按主字体 GetFontAscent 基线对齐（适用于下标单位）
    float gapBefore = 0.0f;
    float yOffset = 0.0f;
};

class WIDGETSDK_API RenderHelper {
public:
    static uint8_t OpacityToAlpha(int opacityMode);

    static Color ResolveLoadColor(double pct, Color normalColor, bool connected = true);
    static Color ResolveDividerColor(uint8_t cardAlpha, Color tint = Color(255, 225, 232, 245));

    static void DrawImageFitted(
        ICanvas& canvas,
        const ImageAsset* img,
        const RectF& dstRect,
        const std::string& mode = "cover",
        float opacity = 1.0f);

    static void DrawCardBackground(
        ICanvas& canvas,
        const RectF& rect,
        float radius,
        uint8_t alpha,
        const BackgroundImageSpec* bgImage = nullptr);

    static void DrawCardBackground(
        ICanvas& canvas,
        const RectF& rect,
        float radius,
        uint8_t alpha,
        Color topColor,
        Color bottomColor,
        Color borderColor,
        float borderWidth = 1.0f,
        const BackgroundImageSpec* bgImage = nullptr);

    static void DrawStatusBadgeDot(
        ICanvas& canvas,
        float cx,
        float cy,
        float diameter,
        bool connected,
        bool hasError,
        Color haloColor = Color(60, 0, 230, 118));

    static std::shared_ptr<const ImageAsset> GetCachedImageAsset(const std::wstring& resolvedPath);
    static void ClearImageCache();

    static void SplitCapacityPair(double usedGb, double totalGb, double fallbackPct, std::wstring& outVal, std::wstring& outUnit);
    static std::wstring FormatCapacityPair(double usedGb, double totalGb, double fallbackPct);

    static SizeF MeasureInlineRuns(ICanvas& canvas, const std::vector<InlineTextRun>& runs, const FontSpec& primaryFont);
    static void DrawInlineRuns(ICanvas& canvas, const std::vector<InlineTextRun>& runs, PointF origin, const FontSpec& primaryFont);
};

} // namespace Monitor
