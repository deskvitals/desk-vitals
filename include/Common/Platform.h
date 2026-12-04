#pragma once
#include <cstdint>
#include <cstddef>

#if defined(_WIN32) || defined(_WIN64)
    #define MON_PLATFORM_WINDOWS 1
    #define MON_PLATFORM_MACOS   0
    #define MON_PLATFORM_LINUX   0
#elif defined(__APPLE__)
    #define MON_PLATFORM_WINDOWS 0
    #define MON_PLATFORM_MACOS   1
    #define MON_PLATFORM_LINUX   0
#else
    #define MON_PLATFORM_WINDOWS 0
    #define MON_PLATFORM_MACOS   0
    #define MON_PLATFORM_LINUX   1
#endif

namespace Monitor {

// 跨平台原生窗口句柄占位类型（Windows 下即 reinterpret_cast<uintptr_t>(HWND)）
using NativeWindowHandle = uintptr_t;

} // namespace Monitor
