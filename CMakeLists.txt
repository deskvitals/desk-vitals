cmake_minimum_required(VERSION 3.20)
project(DeskMonitorSdkWidgets LANGUAGES CXX)

set(WIDGET_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
add_subdirectory(examples)

# 自动发现并构建社区共建桌面组件（每个组件位于 widgets/<Name>/CMakeLists.txt）
file(GLOB COMMUNITY_WIDGET_CMAKE_LISTS "${CMAKE_CURRENT_SOURCE_DIR}/widgets/*/CMakeLists.txt")
foreach(WIDGET_CMAKE ${COMMUNITY_WIDGET_CMAKE_LISTS})
    get_filename_component(WIDGET_DIR "${WIDGET_CMAKE}" DIRECTORY)
    add_subdirectory("${WIDGET_DIR}")
endforeach()
