#pragma once

#ifdef WIDGETSDK_EXPORTS
    #define WIDGETSDK_API __declspec(dllexport)
#else
    #define WIDGETSDK_API __declspec(dllimport)
#endif
