cmake_minimum_required(VERSION 3.20)
project(OverlayPanel LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC AND NOT CMAKE_GENERATOR_PLATFORM)
    set(CMAKE_VS_PLATFORM_NAME "Win32")
endif()

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.92.8
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

add_library(imgui_core STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_dx11.cpp
)
target_include_directories(imgui_core PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)
target_compile_definitions(imgui_core PUBLIC
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

add_executable(OverlayPanel WIN32
    src/panel_main.cpp
    src/echo_ui_stub.cpp
    app.rc
)
target_include_directories(OverlayPanel PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/echo_ui/shaders
)
target_link_libraries(OverlayPanel PRIVATE
    imgui_core
    gdiplus
    d3d11
    dxgi
    d3dcompiler
)

if(MSVC)
    target_link_options(OverlayPanel PRIVATE "/MANIFEST:NO")
endif()

option(BUILD_UI_TESTS "Build UI integration tests" ON)
if(BUILD_UI_TESTS)
    add_executable(overlay_ui_tests
        tests/integration_ui_only.cpp
        src/echo_ui_stub.cpp
    )
    target_include_directories(overlay_ui_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_link_libraries(overlay_ui_tests PRIVATE
        imgui_core
        gdiplus
        ole32
    )
endif()
