FetchContent_Declare(doctest
    URL https://codeload.github.com/doctest/doctest/tar.gz/refs/tags/v2.4.12
    URL_HASH SHA256=73381c7aa4dee704bd935609668cf41880ea7f19fa0504a200e13b74999c2d70
)
FetchContent_MakeAvailable(doctest)

add_executable(imgui_notify_tests toast_width.cpp)
target_link_libraries(imgui_notify_tests PRIVATE ImGuiNotify::ImGuiNotify imgui_core doctest::doctest_with_main)

include("${doctest_SOURCE_DIR}/scripts/cmake/doctest.cmake")
doctest_discover_tests(imgui_notify_tests)
