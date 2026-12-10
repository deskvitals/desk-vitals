# 外部组件插件 SDK 构建辅助模块
# 下游插件只需：
#   list(APPEND CMAKE_MODULE_PATH "<path-to-sdk>/cmake")
#   include(WidgetPlugin)
#   widget_add_plugin(MyWidget MyWidgetTarget SOURCES MyWidget.cpp)

set(WIDGET_SDK_ROOT "${CMAKE_CURRENT_LIST_DIR}/..")

function(widget_add_plugin WIDGET_ID TARGET_NAME)
    set(multiValueArgs SOURCES EXTRA_LIBS TESTS)
    cmake_parse_arguments(ARG "" "" "${multiValueArgs}" ${ARGN})

    add_library(${TARGET_NAME} SHARED ${ARG_SOURCES})
    target_compile_features(${TARGET_NAME} PUBLIC cxx_std_20)
    target_include_directories(${TARGET_NAME} PRIVATE "${WIDGET_SDK_ROOT}/include")
    if (WIN32)
        target_link_libraries(${TARGET_NAME} PRIVATE
            "${WIDGET_SDK_ROOT}/lib/WidgetSdk.lib"
            ${ARG_EXTRA_LIBS}
        )
    elseif (APPLE)
        target_link_libraries(${TARGET_NAME} PRIVATE
            "${WIDGET_SDK_ROOT}/lib/libWidgetSdk.dylib"
            ${ARG_EXTRA_LIBS}
        )
        set_target_properties(${TARGET_NAME} PROPERTIES
            PREFIX ""
            BUILD_RPATH "@loader_path;@loader_path/../..;@executable_path;${WIDGET_SDK_ROOT}/lib"
            INSTALL_RPATH "@loader_path;@loader_path/../..;@executable_path"
        )
    else()
        message(FATAL_ERROR "WidgetSdk only supports Windows and macOS.")
    endif()

    if (MSVC)
        set_property(TARGET ${TARGET_NAME} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
        target_compile_options(${TARGET_NAME} PRIVATE /utf-8 /W3 /permissive- /Zc:preprocessor /GR- /wd4251 /wd4275)
        if (CMAKE_SIZEOF_VOID_P EQUAL 8 AND NOT CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|arm64")
            target_compile_options(${TARGET_NAME} PRIVATE /arch:SSE2)
        endif()
        target_compile_definitions(${TARGET_NAME} PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
    endif()

    set_target_properties(${TARGET_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>/widgets/${WIDGET_ID}"
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>/widgets/${WIDGET_ID}"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugin_archives/$<CONFIG>"
    )

    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/widget.json")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_CURRENT_SOURCE_DIR}/widget.json"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/widget.json"
        )
    endif()

    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/config.json")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_CURRENT_SOURCE_DIR}/config.json"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/config.json"
        )
    endif()

    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/new-instance.json")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_CURRENT_SOURCE_DIR}/new-instance.json"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/new-instance.json"
        )
    endif()

    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/lang")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${TARGET_NAME}>/lang"
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/lang"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/lang"
        )
    endif()

    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/schemas")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E rm -rf "$<TARGET_FILE_DIR:${TARGET_NAME}>/schemas"
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/schemas"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/schemas"
        )
    endif()

    if (BUILD_TESTING AND ARG_TESTS)
        set(TEST_TARGET "${WIDGET_ID}WidgetTests")
        add_executable(${TEST_TARGET} ${ARG_TESTS})
        target_compile_features(${TEST_TARGET} PUBLIC cxx_std_20)
        target_include_directories(${TEST_TARGET} PRIVATE "${WIDGET_SDK_ROOT}/include")
        if (WIN32)
            target_link_libraries(${TEST_TARGET} PRIVATE
                "${WIDGET_SDK_ROOT}/lib/WidgetSdk.lib"
            )
        elseif (APPLE)
            target_link_libraries(${TEST_TARGET} PRIVATE
                "${WIDGET_SDK_ROOT}/lib/libWidgetSdk.dylib"
            )
            set_target_properties(${TEST_TARGET} PROPERTIES
                BUILD_RPATH "${WIDGET_SDK_ROOT}/lib;@executable_path"
            )
        endif()
        if (MSVC)
            set_property(TARGET ${TEST_TARGET} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
            target_compile_options(${TEST_TARGET} PRIVATE /utf-8 /W3 /permissive- /Zc:preprocessor /GR- /wd4251 /wd4275)
            if (CMAKE_SIZEOF_VOID_P EQUAL 8 AND NOT CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|arm64")
                target_compile_options(${TEST_TARGET} PRIVATE /arch:SSE2)
            endif()
            target_compile_definitions(${TEST_TARGET} PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
        endif()
        set_target_properties(${TEST_TARGET} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests/bin/$<CONFIG>"
        )
        add_dependencies(${TEST_TARGET} ${TARGET_NAME})
        add_test(NAME ${TEST_TARGET} COMMAND $<TARGET_FILE:${TEST_TARGET}> WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>")
        if (WIN32)
            set_tests_properties(${TEST_TARGET} PROPERTIES
                ENVIRONMENT "PATH=$<TARGET_FILE_DIR:${TARGET_NAME}>/../..;$ENV{PATH}"
            )
        elseif (APPLE)
            set_tests_properties(${TEST_TARGET} PROPERTIES
                ENVIRONMENT "DYLD_LIBRARY_PATH=${WIDGET_SDK_ROOT}/lib"
            )
        endif()
    endif()
endfunction()
