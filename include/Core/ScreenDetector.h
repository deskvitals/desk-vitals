#pragma once
#include "Common/SdkExport.h"
#include "Common/Win32Common.h"
#include <string>

namespace Monitor {

// 屏幕前台场景模式 (统一抽象桌面、普通窗口、应用全屏专注与游戏模式，避免多探测器重复采样)
enum class ScreenSceneMode {
    Desktop = 0, // 前台位于桌面或任务栏等壳层
    Normal = 1,  // 普通窗口使用中
    Focus = 2,   // 进入全屏/专注模式 (如浏览器 F11、全屏视频、PPT 等)
    Gaming = 3   // 进入全屏游戏模式 (属于全屏态且命中游戏识别规则)
};

struct WIDGETSDK_API ScreenState {
    ScreenSceneMode mode = ScreenSceneMode::Normal;
    bool isFullScreen = false;          // Focus 与 Gaming 均为 true (触发全屏隐藏避让)
    bool isFocus = false;               // 仅 Focus 模式为 true (非游戏类的应用全屏)
    bool isGaming = false;              // 仅 Gaming 模式为 true
    HWND foregroundHwnd = nullptr;
    DWORD foregroundPid = 0;
    HMONITOR fullScreenMonitor = nullptr; // 全屏窗口所在显示器 (支持多屏精细避让)
    std::string processName;

    bool operator==(const ScreenState& other) const {
        return mode == other.mode &&
            isFullScreen == other.isFullScreen &&
            isFocus == other.isFocus &&
            isGaming == other.isGaming &&
            foregroundHwnd == other.foregroundHwnd &&
            foregroundPid == other.foregroundPid &&
            fullScreenMonitor == other.fullScreenMonitor &&
            processName == other.processName;
    }
    bool operator!=(const ScreenState& other) const { return !(*this == other); }
};

class WIDGETSDK_API ScreenDetector {
public:
    // 执行一次轻量前台/全屏/游戏检测并更新全局共享缓存
    static ScreenState Detect();

    // 若缓存距离上次采样不超过 maxAgeMs 则直接复用，否则触发一次新检测 (跨线程共享零重复开销)
    static ScreenState RefreshIfStale(ULONGLONG maxAgeMs = 150);

    // 直接读取最近一次缓存状态 (不发起 Win32 查询)
    static ScreenState GetCachedState();

    // 判断指定组件窗口在当前场景下是否应自动隐藏 (同屏全屏避让)
    static bool ShouldHideWidget(HWND widgetHwnd, const ScreenState& state);

    // 底层 Win32 窗口/桌面壳层识别工具
    static std::wstring GetWindowClassName(HWND hWnd);
    static bool IsShellFlyoutWindowClass(const std::wstring& cls);
    static bool IsShellFlyoutProcessName(const std::string& lowerProcName);
    static bool IsDesktopOrShellWindow(HWND hWnd);

private:
    static std::string GetProcessNameFromPid(DWORD pid);
    static bool IsNonGameFullScreenApp(const std::string& processName);
};

} // namespace Monitor
