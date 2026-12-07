#pragma once

#if defined(_WIN32) || defined(_WIN64)
    #ifdef WIDGETSDK_EXPORTS
        #define WIDGETSDK_API __declspec(dllexport)
    #else
        #define WIDGETSDK_API __declspec(dllimport)
    #endif
    #define MON_PLUGIN_EXPORT extern "C" __declspec(dllexport)
    #define MON_SHARED_LIB_EXT L".dll"
#elif defined(__APPLE__)
    #define WIDGETSDK_API __attribute__((visibility("default")))
    #define MON_PLUGIN_EXPORT extern "C" __attribute__((visibility("default")))
    #define MON_SHARED_LIB_EXT L".dylib"
#else
    #error "DeskVitals desktop client only supports Windows and macOS."
#endif
