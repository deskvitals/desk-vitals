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
#include <utility>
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

enum class MessageDialogButtons : uint8_t {
    Ok       = 0,
    OkCancel = 1,
    YesNo    = 2,
};

enum class MessageDialogIcon : uint8_t {
    Info    = 0,
    Warning = 1,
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

struct HttpResponse {
    bool networkOk = false;
    int statusCode = 0;
    int64_t serverDateUtc = 0;
    std::string body;
    std::string errorDetail;
};

struct AppHostConfig {
    std::wstring singleInstanceKey;
    std::wstring hostChannelId;
    std::wstring hostWindowTitle;
    std::wstring crashLogPath;
    std::function<void()> onWakeupExisting;
    std::function<void()> onLayerResetNeeded;
};

struct LicenseDialogCallbacks {
    std::wstring dialogTitle;
    std::wstring purchaseLabel;
    std::function<std::wstring()> getStatusText;
    std::function<std::wstring()> getDeviceIdText;
    std::function<bool()> canDeactivate;
    std::function<bool(const std::string& rawKey, std::string& outError)> onActivate;
    std::function<bool(std::string& outError)> onDeactivate;
    std::function<void()> onBuy;
};

// 跨平台系统托盘契约（Windows -> Shell_NotifyIconW，macOS -> NSStatusItem，Linux -> StatusNotifierItem/AppIndicator）
class WIDGETSDK_API ITrayIcon {
public:
    virtual ~ITrayIcon() = default;

    virtual bool Initialize(
        const std::wstring& tooltip,
        const std::function<void(ICanvas&, int sizePx)>& iconPainter,
        std::function<void()> onMenuRequested,
        std::function<void()> onDoubleClicked) = 0;
    virtual void UpdateTooltip(const std::wstring& tooltip) = 0;
    virtual bool PopupMenu(const MenuNode& root) = 0;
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

// 跨平台桌面挂件窗口契约（Windows -> Layered/DComp HWND，macOS -> NSWindow，Linux -> X11/layer-shell）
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

WIDGETSDK_API uint64_t ScheduleOneShotTask(uint32_t delayMs, std::function<void()> task);
WIDGETSDK_API void CancelOneShotTask(uint64_t taskId);

// 宿主机运行时生命周期与主线程调度
WIDGETSDK_API bool InitAppHost(const AppHostConfig& config);
WIDGETSDK_API void ShutdownAppHost();
WIDGETSDK_API bool PostToMainThread(std::function<void()> task);
WIDGETSDK_API int RunMainLoop();
WIDGETSDK_API void QuitMainLoop(int exitCode = 0);

// 系统托盘与开机自启 / 应用重启
WIDGETSDK_API std::unique_ptr<ITrayIcon> CreateTrayIcon();
WIDGETSDK_API bool IsAutoStartEnabled(const std::wstring& valueName);
WIDGETSDK_API bool SetAutoStart(const std::wstring& valueName, bool enable);
WIDGETSDK_API bool RestartApplication();

// 原生提示框、授权弹窗与按需 HTTP 请求
WIDGETSDK_API bool ShowMessageDialog(
    const std::wstring& title,
    const std::wstring& message,
    MessageDialogButtons buttons = MessageDialogButtons::Ok,
    MessageDialogIcon icon = MessageDialogIcon::Info);
WIDGETSDK_API void ShowLicenseActivationDialog(const LicenseDialogCallbacks& callbacks);
WIDGETSDK_API HttpResponse HttpRequest(
    const std::string& method,
    const std::string& url,
    const std::string& userAgent,
    const std::string& body = "",
    const std::vector<std::pair<std::string, std::string>>& headers = {},
    uint32_t maxBodyBytes = 512 * 1024);

// 硬件指纹、密码学验签与本机受保护存储
WIDGETSDK_API std::string ComputeSha256Hex(const uint8_t* data, size_t len);
WIDGETSDK_API std::string ComputeHardwareFingerprintHex();
WIDGETSDK_API std::string GetHostDeviceName();
WIDGETSDK_API bool VerifyEcdsaP256Spki(
    const std::string& messageAscii,
    const std::string& sigBase64Url,
    const std::string& spkiPublicKeyBase64);
WIDGETSDK_API bool WriteProtectedData(const std::wstring& filePath, const std::string& plainBytes);
WIDGETSDK_API bool ReadProtectedData(const std::wstring& filePath, std::string& outPlainBytes);

// 时区时间解析、短日期格式化与系统工作集内存清理
WIDGETSDK_API bool ResolveZonedTime(const std::string& tzId, ZonedTime& outTime);
WIDGETSDK_API std::wstring FormatShortDate(const ZonedTime& time);
WIDGETSDK_API bool QueryMemoryUsagePercent(double& outPercent);
WIDGETSDK_API void TrimSystemMemoryAsync(
    std::shared_ptr<std::atomic<bool>> aliveFlag,
    std::function<void(int64_t freedMb, int afterPercent)> onCompleted);

} // namespace Platform

} // namespace Monitor
