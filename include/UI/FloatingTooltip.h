#pragma once
#include "Common/Platform.h"
#include "Common/SdkExport.h"
#include "Graphics/ICanvas.h"
#include <functional>
#include <memory>
#include <string>

namespace Monitor {

class ITooltipWindow;

// 跨平台轻量悬浮提示窗口封装（底层委托给 Platform::CreateTooltipWindow）
class WIDGETSDK_API FloatingTooltip {
public:
    FloatingTooltip();
    ~FloatingTooltip();

    FloatingTooltip(const FloatingTooltip&) = delete;
    FloatingTooltip& operator=(const FloatingTooltip&) = delete;

    void ShowText(NativeWindowHandle owner, const std::wstring& text, float scale = 1.0f, bool reposition = true);
    void ShowCustom(
        NativeWindowHandle owner,
        int tipW,
        int tipH,
        const std::function<void(ICanvas&, int, int)>& painter,
        bool reposition = true);
    void Hide();
    void Destroy();
    bool IsVisible() const;
    NativeWindowHandle GetHandle() const;

private:
    ITooltipWindow* EnsureImpl();
    std::unique_ptr<ITooltipWindow> m_impl;
};

} // namespace Monitor
