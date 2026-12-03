#pragma once
#include "Common/SdkExport.h"
#include "Common/Win32Common.h"
#include "UI/MenuTree.h"
#include "UI/RenderHelper.h"
#include <functional>

namespace Monitor {

struct ScreenState;

// 桌面浮层窗口通用基础设施：统一封装桌面层保活/防 Win+D 拦截、层级与穿透切换、全屏避让及标准外观菜单
class WIDGETSDK_API FloatingWindowHost {
public:
    struct AppearanceMenuSpec {
        int layer = 0;
        int opacityMode = 20;
        std::function<void(int)> setLayer;
        std::function<void(int)> setOpacity;
        int layerTopOffset = -1;
        int layerDesktopOffset = -1;
        int layerWallpaperOffset = -1;
        int opacityBaseOffset = -1;
    };

    // 处理桌面层窗口保活与系统广播消息；返回 true 表示已拦截处理并填入 outResult
    static bool HandleDesktopLayerMessage(
        HWND hWnd,
        UINT uMsg,
        WPARAM wParam,
        LPARAM lParam,
        int layer,
        bool shownAllowed,
        const std::function<void()>& onRedraw,
        LRESULT& outResult);

    static void ApplyWindowLayer(HWND hWnd, int layer, bool visible);
    static void ApplyClickThrough(HWND hWnd, bool enable);

    // 置顶层全屏专注自动避让与恢复（负责释放/重建 LayeredCanvas 与通知状态变更）
    static void UpdateFullScreenAvoidance(
        HWND hWnd,
        int layer,
        bool visible,
        const ScreenState& state,
        bool& inOutAutoHidden,
        LayeredCanvas& canvas,
        const std::function<void()>& onShowRedraw,
        const std::function<void()>& onBeforeHide = nullptr,
        const std::function<void()>& onStateChanged = nullptr);

    // 向父菜单节点追加标准「位置 / 透明」子菜单
    static void AppendAppearanceSubmenus(MenuNode& parent, const AppearanceMenuSpec& spec);
};

} // namespace Monitor
