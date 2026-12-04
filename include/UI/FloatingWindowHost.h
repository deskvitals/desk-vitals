#pragma once
#include "Common/Platform.h"
#include "Common/SdkExport.h"
#include "Graphics/LayeredSurface.h"
#include "Platform/IPlatformHost.h"
#include "UI/MenuTree.h"
#include <functional>
#include <memory>
#include <string>

namespace Monitor {

// 通用跨平台半透明浮窗宿主基类与通用外观菜单助手
class WIDGETSDK_API FloatingWindowHost : protected IWidgetWindowHost {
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

    static void AppendAppearanceSubmenus(MenuNode& root, const AppearanceMenuSpec& spec);
    static void UpdateFullScreenAvoidance(
        IPlatformWindow* window,
        int layer,
        bool userVisible,
        const ScreenState& state,
        bool& inOutHiddenByFullScreen,
        LayeredCanvas& canvas,
        const std::function<void()>& onRestoreRedraw,
        const std::function<void()>& onVisibilitySync = nullptr);

    FloatingWindowHost() = default;
    ~FloatingWindowHost() override;

    bool CreateHostWindow(const std::wstring& title, int x, int y, int width, int height, bool topmost = true);
    void DestroyHostWindow();
    NativeWindowHandle GetWindowHandle() const;
    bool IsHostVisible() const;
    void SetHostVisible(bool visible);
    void SetHostLayer(int layer);
    int GetHostLayer() const { return m_layer; }
    RectI GetHostBounds() const;
    void MoveHostScreen(int screenX, int screenY);
    float GetHostDpiScale() const;
    void SetHostDraggable(bool draggable) { m_draggable = draggable; }
    void StartHostTimer(uint32_t timerId, uint32_t intervalMs);
    void StopHostTimer(uint32_t timerId);

    ICanvas* BeginFrame(int width, int height);
    bool EndFrame(const PointI* dstPos = nullptr);

protected:
    bool IsShownAllowed() const override { return m_visible; }
    int GetCurrentLayer() const override { return m_layer; }
    bool IsWidgetClickThrough() const override { return false; }

    CursorShape OnWindowHitTestCursor(PointI) const override { return CursorShape::Default; }
    bool OnWindowShouldDragAt(PointI) const override { return m_draggable; }
    bool OnWindowHandleDoubleClick(PointI) override { return false; }
    void OnWindowPointerMove(PointI) override {}
    void OnWindowPointerLeave() override {}
    void OnWindowPointerDown(PointI, bool) override {}
    void OnWindowPointerUp(PointI, bool) override {}
    void OnWindowCaptureLost() override {}
    void OnWindowPositionChanged(int, int) override {}
    void OnWindowDragEnded(int, int) override {}
    void OnWindowTimer(uint32_t) override {}
    void OnWindowContextMenu(PointI) override {}
    void OnWindowLayerRedrawNeeded() override {}
    void OnWindowDestroying() override {}
    void OnWindowDestroyedUnexpectedly() override {}

private:
    std::unique_ptr<IPlatformWindow> m_window;
    LayeredCanvas m_canvas;
    int m_layer = 0;
    bool m_visible = true;
    bool m_draggable = true;
};

} // namespace Monitor
