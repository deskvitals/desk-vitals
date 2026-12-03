#pragma once
#include "Common/SdkExport.h"
#include "Common/Win32Common.h"
#include <mutex>
#include <string>
#include <vector>

namespace Monitor {

struct WallpaperHostTarget {
    HWND parentHost = nullptr;   // 桌面图标下方的壁纸宿主窗口（Win11 为 Progman，Win10 为独立壁纸 WorkerW）
    HWND insertAfter = nullptr;  // 若非空（如 SHELLDLL_DefView），插入到其正下方；否则置于宿主顶部
    HWND workerBelow = nullptr;  // Win11 Progman 子壁纸 WorkerW，确保始终压在挂件下方
};

class WIDGETSDK_API Win32Native {
public:
    static HWND GetDesktopHostWindow();
    static WallpaperHostTarget GetWallpaperHostTarget(bool allowSpawn = true);
    static void ScreenPointToWindowCoords(HWND hWnd, int& inOutX, int& inOutY);
    static bool IsDesktopOrShellWindow(HWND hWnd);
    static std::wstring GetWindowClassName(HWND hWnd);
    static std::string GetProcessNameFromHandle(HANDLE hProc);
    static std::string GetProcessNameFromPid(DWORD pid);
    static UINT GetTaskbarCreatedMessage();
    static bool IsRectOnAnyMonitor(int x, int y, int w, int h);
    static int TrackPopupMenuWithPadding(HMENU hMenu, UINT flags, int x, int y, HWND hWnd, int padYDip = 2);
};

// 桌面底层保活管理器 (桌面宿主监视、防僵死句柄与原地无感自愈；同时维护顶层防任务栏遮挡、桌面层与桌底壁纸层)
class WIDGETSDK_API DesktopLayerManager {
public:
    static void RegisterTopmost(HWND hWnd);
    static void Register(HWND hWnd);
    static void RegisterWallpaper(HWND hWnd);
    static void Unregister(HWND hWnd);
    static void EnsureWindowAboveTaskbar(HWND hWnd);
    static void EnsureWindowOnDesktop(HWND hWnd);
    static void EnsureWindowOnWallpaper(HWND hWnd);
    static void KeepOnDesktop(HWND hWnd) { EnsureWindowOnDesktop(hWnd); }
    static void CheckAndMaintain();

    using ForegroundCallback = void(*)();
    static void SetForegroundCallback(ForegroundCallback cb);

private:
    static void EnsureHook();
    static void EnsureTaskbarReorderHook();
    static void EnsureTimer();
    static void MaintainTopmostOnly();
    static void CleanupMonitorsIfUnused();
    static void CALLBACK OnWinEvent(HWINEVENTHOOK hHook, DWORD event, HWND hWnd, LONG idObject, LONG idChild, DWORD dwEventThread, DWORD dwmsEventTime);
    static VOID CALLBACK DesktopTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime);

    static std::vector<HWND> s_topmostWindows;
    static std::vector<HWND> s_desktopWindows;
    static std::vector<HWND> s_wallpaperWindows;
    static std::mutex s_mutex;
    static HWINEVENTHOOK s_hook;
    static HWINEVENTHOOK s_reorderHook;
    static DWORD s_taskbarPid;
    static UINT_PTR s_timerId;
    static ForegroundCallback s_fgCallback;
};

} // namespace Monitor
