#pragma once
#include "Common/SdkExport.h"
#include "Graphics/LayeredSurface.h"
#include "Platform/IWidgetPlatform.h"
#include "UI/MenuTree.h"
#include <functional>

namespace Monitor {

struct ScreenState;

// 通用外观子菜单与同屏全屏避让辅助（供 BaseWidget 与扩展挂件复用）
namespace WidgetAppearance {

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

WIDGETSDK_API void AppendAppearanceSubmenus(MenuNode& root, const AppearanceMenuSpec& spec);

WIDGETSDK_API void UpdateFullScreenAvoidance(
    IPlatformWindow* window,
    int layer,
    bool userVisible,
    const ScreenState& state,
    bool& inOutHiddenByFullScreen,
    LayeredCanvas& canvas,
    const std::function<void()>& onRestoreRedraw,
    const std::function<void()>& onVisibilitySync);

} // namespace WidgetAppearance

} // namespace Monitor
