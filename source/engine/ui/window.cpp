#include "window.h"
#include "metrics.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

// ================================================================================================

static void header(const std::string& title, const std::string& subtitle, bool* open) {
    // Window title
    assert(!title.empty());
    ImGui::SetCursorPos({ ui::metrics.dp(5), ui::metrics.dp(2) });
    ImGui::Text(title.data());
    const f32 close_dim = ImGui::GetCursorPosY() - ui::metrics.dp(6);

    // Window subtitle
    if (!subtitle.empty()) {
        ImGui::SetCursorPos({ ui::metrics.dp(5), ImGui::GetCursorPosY() - ui::metrics.dp(5) });
        ImGui::SetWindowFontScale(0.75);
        ImGui::Text(subtitle.data());
        ImGui::SetWindowFontScale(1);
    }
    const mat::vec2f cursor = ImGui::GetCursorPos();

    // Close button
    const mat::vec2f region = ImGui::GetWindowSize();
    ImGui::SetCursorPos({ region.x - ui::metrics.dp(3) - close_dim, ui::metrics.dp(3)});
    if (ImGui::Button("x", { close_dim, close_dim })) {
        *open = false;
    }

    ImGui::SetCursorPos(cursor);
}

// ================================================================================================

ui::window::scope::~scope() { ImGui::End(); }

ui::window::scope::scope(window& w, mat::vec2f pos, mat::vec2f dim) {
    assert(!w.title.empty());
    w.flags |= ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar;

    ImGui::SetNextWindowPos(pos, ImGuiCond_Appearing);
    ImGui::SetNextWindowSize({ dim.x, dim.y });
    ImGui::Begin(w.title.data(), &w.is_open, w.flags);

    // Header bar
    if (w.show_header) {
        // Title
        ImGui::SetCursorPos({ ui::metrics.dp(5), ui::metrics.dp(2) });
        ImGui::Text(w.title.data());
        const f32 close_dim = ImGui::GetCursorPosY() - ui::metrics.dp(6);

        // Window subtitle
        if (!w.subtitle.empty()) {
            ImGui::SetCursorPos({ ui::metrics.dp(5), ImGui::GetCursorPosY() - ui::metrics.dp(5) });
            ImGui::SetWindowFontScale(0.75);
            ImGui::Text(w.subtitle.data());
            ImGui::SetWindowFontScale(1);
        }
        const mat::vec2f cursor = ImGui::GetCursorPos();

        // Close button
        // TODO: need to style button so it doesnt look bad
        const mat::vec2f region = ImGui::GetWindowSize();
        ImGui::SetCursorPos({ region.x - ui::metrics.dp(3) - close_dim, ui::metrics.dp(3) });
        if (ImGui::Button("x", { close_dim, close_dim })) {
            w.is_open = false;
        }

        ImGui::SetCursorPos(cursor);
    }
}

// ================================================================================================
