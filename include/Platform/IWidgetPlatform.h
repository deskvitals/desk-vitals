#pragma once
#include "Common/Platform.h"
#include "Common/SdkExport.h"
#include "Graphics/CanvasTypes.h"
#include "Graphics/LayeredSurface.h"
#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace Monitor {

class ICanvas;
struct MenuNode;
struct ScreenState;

enum class CursorShape : uint8_t {
    Default = 0,
    Hand    = 1,
    IBeam   = 2,
};

struct ZonedTime {
    int year = 1970;
    int month = 1;
    int day = 1;
    int dayOfWeek = 0;
    int hour = 0;
    int minute = 0;
    int second = 0;
};

struct MonitorBounds {
    RectI monitorRect;
    RectI workArea;
    float dpiScale = 1.0f;
};

// 平台窗口回调宿主（由 BaseWidget 实现，解耦具体 OS 消息循环）
class WIDGETSDK_API IWidgetWindowHost {
public:
    virtual ~IWidgetWindowHost() = default;

    virtual bool IsShownAllowed() const = 0;
    virtual int GetCurrentLayer() const = 0;
    virtual bool IsWidgetClickThrough() const = 0;

    virtual CursorShape OnWindowHitTestCursor(PointI clientPt) const = 0;
    virtual bool OnWindowShouldDragAt(PointI clientPt) const = 0;
    virtual bool OnWindowHandleDoubleClick(PointI clientPt) = 0;
    virtual void OnWindowPointerMove(PointI clientPt) = 0;
    virtual void OnWindowPointerLeave() = 0;
    virtual void OnWindowPointerDown(PointI clientPt, bool isRight) = 0;
    virtual void OnWindowPointerUp(PointI clientPt, bool isRight) = 0;
    virtual void OnWindowCaptureLost() = 0;
    virtual void OnWindowPositionChanged(int screenX, int screenY) = 0;
    virtual void OnWindowDragEnded(int screenX, int screenY) = 0;
    virtual void OnWindowTimer(uint32_t timerId) = 0;
    virtual void OnWindowContextMenu(PointI screenPt) = 0;
    virtual void OnWindowLayerRedrawNeeded() = 0;
    virtual void OnWindowDestroying() = 0;
    virtual void OnWindowDestroyedUnexpectedly() = 0;
};

// 跨平台桌面挂件窗口契约（Windows -> Layered/DComp HWND，macOS -> NSWindow）
class WIDGETSDK_API IPlatformWindow {
public:
    virtual ~IPlatformWindow() = default;

    virtual bool Create(const std::wstring& title, int x, int y, int width, int height, int layer, bool clickThrough) = 0;
    virtual void Destroy() = 0;
    virtual bool IsValid() const = 0;
    virtual NativeWindowHandle GetHandle() const = 0;

    virtual void Show(bool visible) = 0;
    virtual bool IsVisible() const = 0;
    virtual RectI GetBounds() const = 0;
    virtual void MoveScreen(int screenX, int screenY) = 0;
    virtual void Resize(int width, int height) = 0;
    virtual void SetBoundsScreen(int screenX, int screenY, int width, int height) = 0;
    virtual void SetTitle(const std::wstring& title) = 0;

    virtual void ApplyLayer(int layer, bool visible) = 0;
    virtual void ApplyClickThrough(bool enable) = 0;
    virtual void CheckLayerHealth(int layer, bool visible) = 0;
    virtual void EnsureTopmostAboveTaskbar() = 0;
    virtual bool GetMonitorBounds(MonitorBounds& outBounds) const = 0;

    virtual void StartTimer(uint32_t timerId, uint32_t intervalMs) = 0;
    virtual void StopTimer(uint32_t timerId) = 0;
    virtual void SetCapture() = 0;
    virtual void ReleaseCapture() = 0;
    virtual PointI GetCursorScreenPos() const = 0;
    virtual PointI GetCursorClientPos() const = 0;
    virtual int GetDragThreshold() const = 0;
    virtual float GetWindowDpiScale() const = 0;

    virtual bool ShowContextMenu(const MenuNode& root, int screenX, int screenY) = 0;
};

// 跨平台独立悬浮提示窗接口
class WIDGETSDK_API ITooltipWindow {
public:
    virtual ~ITooltipWindow() = default;

    virtual void ShowCustom(
        NativeWindowHandle owner,
        int width,
        int height,
        const std::function<void(ICanvas&, int, int)>& painter,
        bool reposition = true) = 0;
    virtual void Hide() = 0;
    virtual void Destroy() = 0;
    virtual bool IsVisible() const = 0;
    virtual NativeWindowHandle GetHandle() const = 0;
};

namespace Platform {

WIDGETSDK_API void InitGraphicsRuntime();
WIDGETSDK_API void ShutdownGraphicsRuntime();

WIDGETSDK_API std::unique_ptr<ILayeredSurface> CreateLayeredSurface();
WIDGETSDK_API std::unique_ptr<IPlatformWindow> CreateWidgetWindow(IWidgetWindowHost* host);
WIDGETSDK_API std::unique_ptr<ITooltipWindow> CreateTooltipWindow();

WIDGETSDK_API ICanvas& GetSharedMeasureCanvas();
WIDGETSDK_API std::unique_ptr<ImageAsset> LoadImageAssetFromFile(const std::wstring& resolvedPath);
WIDGETSDK_API bool SaveRgbaToPng(const std::wstring& path, int width, int height, const uint8_t* bgraPixels);
WIDGETSDK_API bool CopyRgbaToClipboard(int width, int height, const uint8_t* bgraPixels);
WIDGETSDK_API bool CaptureWindowScreenBgra(NativeWindowHandle handle, int expectedWidth, int expectedHeight, std::vector<uint8_t>& outBgra);
WIDGETSDK_API bool PromptSavePngPath(NativeWindowHandle owner, const std::wstring& defaultFileName, std::wstring& outPath);

WIDGETSDK_API RectI GetPrimaryScreenBounds();
WIDGETSDK_API bool IsRectOnAnyMonitor(const RectI& rect);

WIDGETSDK_API void MaintainDesktopLayers();
WIDGETSDK_API void SetDesktopForegroundCallback(void(*cb)());

WIDGETSDK_API bool PromptInlineRename(
    NativeWindowHandle owner,
    const RectI& anchorScreenRect,
    const std::wstring& initialText,
    const std::function<void(const std::wstring&)>& onAccept);
WIDGETSDK_API void CloseInlineRenameForOwner(NativeWindowHandle owner);

WIDGETSDK_API ScreenState DetectScreenState(bool(*isNonGameAppFn)(const std::string&));
WIDGETSDK_API bool ShouldHideWidgetForFullScreen(NativeWindowHandle widgetHandle, const ScreenState& state);

WIDGETSDK_API bool OpenPathInShell(const std::wstring& path);
WIDGETSDK_API void TrimProcessWorkingSet();

WIDGETSDK_API bool PostToMainThread(std::function<void()> task);
WIDGETSDK_API uint64_t ScheduleOneShotTask(uint32_t delayMs, std::function<void()> task);
WIDGETSDK_API void CancelOneShotTask(uint64_t taskId);

// 时区时间解析、短日期格式化与系统工作集内存清理
WIDGETSDK_API bool ResolveZonedTime(const std::string& tzId, ZonedTime& outTime);
WIDGETSDK_API std::wstring FormatShortDate(const ZonedTime& time);
WIDGETSDK_API bool QueryMemoryUsagePercent(double& outPercent);
WIDGETSDK_API void TrimSystemMemoryAsync(
    std::shared_ptr<std::atomic<bool>> aliveFlag,
    std::function<void(int64_t freedMb, int afterPercent)> onCompleted);

} // namespace Platform

} // namespace Monitor
