cmake_minimum_required(VERSION 3.20)
project(DeskVitalsSdkExamples LANGUAGES CXX)

if (NOT WIDGET_SDK_DIR)
    set(WIDGET_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/..")
endif()

add_subdirectory(MinimalWidget)
