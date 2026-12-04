#pragma once

#if defined(_WIN32) || defined(_WIN64)
    #ifdef WIDGETSDK_EXPORTS
        #define WIDGETSDK_API __declspec(dllexport)
    #else
        #define WIDGETSDK_API __declspec(dllimport)
    #endif
    #define MON_PLUGIN_EXPORT extern "C" __declspec(dllexport)
    #define MON_SHARED_LIB_EXT L".dll"
#else
    #define WIDGETSDK_API __attribute__((visibility("default")))
    #define MON_PLUGIN_EXPORT extern "C" __attribute__((visibility("default")))
    #if defined(__APPLE__)
        #define MON_SHARED_LIB_EXT L".dylib"
    #else
        #define MON_SHARED_LIB_EXT L".so"
    #endif
#endif
