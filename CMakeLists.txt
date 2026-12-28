cmake_minimum_required(VERSION 3.24)
project(ImGuiNotify LANGUAGES CXX)

include(cmake/ImGuiNotify.cmake)

option(IMGUI_NOTIFY_BUILD_EXAMPLES "Build the SDL3 native renderer demo" ${PROJECT_IS_TOP_LEVEL})
if(PROJECT_IS_TOP_LEVEL)
    option(BUILD_TESTING "Build ImGuiNotify tests" OFF)
    include(CTest)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
endif()

if(IMGUI_NOTIFY_BUILD_EXAMPLES OR (PROJECT_IS_TOP_LEVEL AND BUILD_TESTING))
    include(cmake/Dependencies.cmake)
endif()

if(IMGUI_NOTIFY_BUILD_EXAMPLES)
    enable_language(C)
    if(APPLE)
        enable_language(OBJCXX)
    endif()
    add_subdirectory(examples/sdl3)
endif()

if(PROJECT_IS_TOP_LEVEL AND BUILD_TESTING)
    add_subdirectory(tests)
endif()
