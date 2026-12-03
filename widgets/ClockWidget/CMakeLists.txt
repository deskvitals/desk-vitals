cmake_minimum_required(VERSION 3.20)
project(ClockWidgetExample LANGUAGES CXX)

# 默认查找同级或通过 -DWIDGET_SDK_DIR=... 指定的 SDK 根目录
if (NOT WIDGET_SDK_DIR)
    set(WIDGET_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../..")
endif()

include("${WIDGET_SDK_DIR}/cmake/WidgetPlugin.cmake")

widget_add_plugin(Clock ClockWidget
    SOURCES ClockWidget.cpp
    EXTRA_LIBS advapi32
)
