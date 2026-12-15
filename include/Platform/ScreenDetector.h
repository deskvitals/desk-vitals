#pragma once
#include "Common/Platform.h"
#include "Common/SdkExport.h"
#include <cstdint>
#include <string>
#include <vector>

namespace Monitor {

// 屏幕前台场景模式 (统一抽象桌面、普通窗口、应用全屏专注与游戏模式，避免多探测器重复采样)
enum class ScreenSceneMode {
    Desktop = 0, // 前台位于桌面或任务栏等壳层
    Normal = 1,  // 普通窗口使用中
    Focus = 2,   // 进入全屏/专注模式 (如浏览器 F11、全屏视频、PPT 等)
    Gaming = 3   // 进入全屏游戏模式 (属于全屏态且命中游戏识别规则)
};

// 全屏游戏结构化多信号判定输入（由平台层采集 OS 通知态、窗口类与已加载模块，彻底告别穷举进程白名单）
struct WIDGETSDK_API FullscreenGameSignals {
    bool isExclusiveD3dFullscreen = false;
    bool isPresentationMode = false;
    bool moduleProbeAccessDenied = false;
    std::string windowClass;
    std::string processName;
    std::vector<std::string> loadedModules;
};

struct WIDGETSDK_API ScreenState {
    ScreenSceneMode mode = ScreenSceneMode::Normal;
    bool isFullScreen = false;          // Focus 与 Gaming 均为 true (触发全屏隐藏避让)
    bool isFocus = false;               // 仅 Focus 模式为 true (非游戏类的应用全屏)
    bool isGaming = false;              // 仅 Gaming 模式为 true
    NativeWindowHandle foregroundWindow = 0;
    uint32_t foregroundPid = 0;
    uintptr_t fullScreenMonitor = 0;    // 全屏窗口所在显示器 (支持多屏精细避让)
    std::string processName;

    bool operator==(const ScreenState& other) const {
        return mode == other.mode &&
            isFullScreen == other.isFullScreen &&
            isFocus == other.isFocus &&
            isGaming == other.isGaming &&
            foregroundWindow == other.foregroundWindow &&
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
    static ScreenState RefreshIfStale(uint64_t maxAgeMs = 150);

    // 直接读取最近一次缓存状态 (不发起系统查询)
    static ScreenState GetCachedState();

    // 判断指定组件窗口在当前场景下是否应自动隐藏 (同屏全屏避让)
    static bool ShouldHideWidget(NativeWindowHandle widgetHandle, const ScreenState& state);

    // 非游戏类应用全屏兜底判断 (macOS 与极少数纯视频播放器/浏览器兜底)
    static bool IsNonGameFullScreenApp(const std::string& processName);

    // 基于 OS 全屏态、窗口类名与进程已加载运行时模块的多信号全屏游戏分类器（纯函数，便于单测验证）
    static bool ClassifyFullscreenGame(const FullscreenGameSignals& signals);
};

} // namespace Monitor
