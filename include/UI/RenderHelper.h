#pragma once
#include "Common/SdkExport.h"
#include "Common/Win32Common.h"
#include <objidl.h>
#include <gdiplus.h>
#include <functional>
#include <memory>
#include <string>

namespace Monitor {

// GDI+ 渲染子系统生命周期守卫（支持嵌套引用计数，最外层退出前自动清空全局字体缓存）
class WIDGETSDK_API GdiplusScope {
public:
    GdiplusScope();
    ~GdiplusScope();
    GdiplusScope(const GdiplusScope&) = delete;
    GdiplusScope& operator=(const GdiplusScope&) = delete;
};

// 持久化分层画布：按窗口尺寸缓存 PARGB DIBSection，测量上下文由 UI 线程全局共享以消除每实例重复 GDI 资源
class WIDGETSDK_API LayeredCanvas {
public:
    LayeredCanvas() = default;
    ~LayeredCanvas();

    LayeredCanvas(const LayeredCanvas&) = delete;
    LayeredCanvas& operator=(const LayeredCanvas&) = delete;

    Gdiplus::Graphics& GetMeasureGraphics();
    Gdiplus::Graphics* BeginFrame(int width, int height);
    bool Commit(HWND hWnd, const POINT* pDstPos = nullptr);
    void Release();

private:
    void ReleaseSurface();
    bool CommitToDCompChild(HWND hWnd, POINT screenPtDst);
    void ReleaseDComp();

    int m_width = 0;
    int m_height = 0;
    int m_allocWidth = 0;
    int m_allocHeight = 0;
    HDC m_hdcMem = nullptr;
    HBITMAP m_hDib = nullptr;
    HGDIOBJ m_hOldBmp = nullptr;
    void* m_pBits = nullptr;
    void* m_dcomp = nullptr;
    std::unique_ptr<Gdiplus::Bitmap> m_bmp;
    std::unique_ptr<Gdiplus::Graphics> m_graphics;
};

class WIDGETSDK_API RenderHelper {
public:
    struct BackgroundImageSpec {
        Gdiplus::Bitmap* image = nullptr;
        std::string mode = "cover"; // cover | contain | stretch | center
        float opacity = 1.0f;       // 0.0 .. 1.0
    };

    static BYTE OpacityToAlpha(int opacityPercent);
    static float GetDpiScale(Gdiplus::Graphics& g);
    // UI 线程共享只读 1x1 测量画布与通用排版格式（在 GdiplusScope 析构前统一释放）
    static Gdiplus::Graphics& GetSharedMeasureGraphics();
    static const Gdiplus::StringFormat* GetTypographicLeftFormat();
    static const Gdiplus::StringFormat* GetTypographicRightFormat();
    static void BuildRoundedRectanglePath(Gdiplus::GraphicsPath& outPath, const Gdiplus::Rect& rect, int radius);
    static std::unique_ptr<Gdiplus::GraphicsPath> CreateRoundedRectanglePath(const Gdiplus::Rect& rect, int radius);
    static void DrawImageFitted(
        Gdiplus::Graphics& g,
        Gdiplus::Bitmap* img,
        const Gdiplus::RectF& bounds,
        const std::string& mode,
        float opacity);
    static void DrawCardBackground(
        Gdiplus::Graphics& g,
        const Gdiplus::Rect& rect,
        int radius,
        BYTE alpha,
        Gdiplus::Color topColor,
        Gdiplus::Color bottomColor,
        Gdiplus::Color borderColor,
        float borderWidth = 1.0f);
    static void DrawCardBackground(
        Gdiplus::Graphics& g,
        const Gdiplus::Rect& rect,
        int radius,
        BYTE alpha,
        Gdiplus::Color topColor,
        Gdiplus::Color bottomColor,
        Gdiplus::Color borderColor,
        float borderWidth,
        const BackgroundImageSpec* bgImage);
    // 按解析后绝对路径缓存内存态 PARGB 位图（无磁盘文件锁，失败负缓存，Refresh 时可清理重载）
    static Gdiplus::Bitmap* GetCachedImage(const std::wstring& resolvedPath);
    // 按 (key, DPI) 缓存 32bpp PARGB 菜单状态圆点或组件矢量图标位图（供 Win32 HMENU MIIM_BITMAP 使用）
    static HBITMAP GetCachedMenuDotBitmap(uint32_t argb);
    static HBITMAP GetCachedMenuIconBitmap(
        const std::string& cacheKey,
        const std::function<bool(Gdiplus::Graphics& g, float sizePx)>& drawFn);
    static HBITMAP FindCachedMenuIconBitmap(const std::string& cacheKey);
    static void ClearImageCache();
    // 按 (family, pt, style) 缓存只读字体，并在 GdiplusScope 析构前自动释放
    static const Gdiplus::Font* GetCachedFont(const wchar_t* family, float sizePt, Gdiplus::FontStyle style);
    static void ClearFontCache();
    static void ReleaseSharedResources();
    static void SaveBitmapToPng(Gdiplus::Bitmap* bmp, const wchar_t* path);
    // 在标题图标旁/角标位置绘制统一在线状态圆点（含暗色描边隔离环与在线微光）
    static void DrawStatusBadgeDot(
        Gdiplus::Graphics& g,
        float x,
        float y,
        float size,
        bool connected,
        bool hasError,
        Gdiplus::Color glowColor = Gdiplus::Color(60, 0, 230, 118));
    // 高负载阈值配色（<70% 正常色，70%~85% 预警橙，>=85% 高危红）与紧凑容量格式化（如 7.2/8G、1.8/4T）
    static Gdiplus::Color ResolveLoadColor(double pct, Gdiplus::Color normalColor, bool connected);
    static void SplitCapacityPair(double usedGb, double totalGb, double fallbackPct, std::wstring& outVal, std::wstring& outUnit);
    static std::wstring FormatCapacityPair(double usedGb, double totalGb, double fallbackPct);
};

} // namespace Monitor
