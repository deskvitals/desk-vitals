#pragma once
#include "Common/SdkExport.h"
#include "Common/Win32Common.h"
#include "UI/RenderHelper.h"
#include <functional>
#include <string>

namespace Monitor {

// 通用 GDI+ 深色圆角悬浮提示窗（无焦点、鼠标穿透、自动边缘折返，彻底摆脱 comctl32 v5/v6 差异）
class WIDGETSDK_API FloatingTooltip {
public:
    FloatingTooltip() = default;
    ~FloatingTooltip();

    FloatingTooltip(const FloatingTooltip&) = delete;
    FloatingTooltip& operator=(const FloatingTooltip&) = delete;

    // 简洁纯文本提示（如按钮操作提示）
    void ShowText(HWND owner, const std::wstring& text, float scale = 1.0f, bool reposition = true);

    // 自定义富内容绘制提示（如多行多色指标详情浮层）
    void ShowCustom(
        HWND owner,
        int width,
        int height,
        const std::function<void(Gdiplus::Graphics&, int, int)>& painter,
        bool reposition = true);

    void Hide();
    void Destroy();
    bool IsVisible() const;
    HWND GetHwnd() const { return m_hWnd; }

private:
    bool EnsureWindow(HWND owner);
    void PositionAndShow(int tipW, int tipH, float dpiScale, bool reposition);
    static LRESULT CALLBACK StaticWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

    HWND m_hWnd = nullptr;
    HWND m_owner = nullptr;
    LayeredCanvas m_canvas;
};

} // namespace Monitor
