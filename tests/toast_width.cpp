#define NOTIFY_RENDER_OUTSIDE_MAIN_WINDOW false
#include "ImGuiNotify.hpp"
#include <doctest/doctest.h>

struct ImGuiFixture
{
    ImGuiFixture()
    {
        ImGui::CreateContext();
        auto& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        io.DisplaySize = ImVec2(1280, 720);
        unsigned char* pixels;
        int width, height;
        io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);
    }

    ~ImGuiFixture()
    {
        ImGui::notifications.clear();
        ImGui::DestroyContext();
    }

    float renderWidth()
    {
        ImGui::NewFrame();
        ImGui::RenderNotifications();
        ImGui::Render();
        const auto* window = ImGui::FindWindowByName("##TOAST0");
        REQUIRE(window != nullptr);
        return window->Hidden ? 0.f : window->Size.x;
    }

    float showWarning()
    {
        ImGui::InsertNotification({ImGuiToastType::Warning, "This is a warning!"});
        // Dear ImGui can hide a new window for its first layout pass.
        const float width = renderWidth();
        return width > 0.f ? width : renderWidth();
    }

    void checkStableWidth(float width)
    {
        REQUIRE(width > 0.f);
        for (int frame = 1; frame <= 45; ++frame)
        {
            CAPTURE(frame);
            REQUIRE(renderWidth() == width);
        }
    }
};

TEST_CASE_FIXTURE(ImGuiFixture, "Warning width stays stable from the first visible frame")
{
    checkStableWidth(showWarning());
}

TEST_CASE_FIXTURE(ImGuiFixture, "A longer message immediately resizes a reused toast window")
{
    const float warning = showWarning();
    REQUIRE(warning > 0.f);
    ImGui::RemoveNotification(0);
    ImGui::InsertNotification({ImGuiToastType::Info,
        "A longer notification that wraps across multiple lines when it reaches the viewport limit."});

    const float width = renderWidth();
    CHECK(width > warning);
    CHECK(width < ImGui::GetIO().DisplaySize.x);
    checkStableWidth(width);
}
