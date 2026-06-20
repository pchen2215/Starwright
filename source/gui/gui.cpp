#include "gui.h"

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

void gui::init(SDL_Window* win, gfx::renderer rnd) {
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    // io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui_ImplSDL3_InitForSDLRenderer(win, rnd.base);
    ImGui_ImplSDLRenderer3_Init(rnd.base);
}

void gui::deinit() {
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

void gui::handle_event(const SDL_Event& e) {
    ImGui_ImplSDL3_ProcessEvent(&e);
}

void gui::begin_frame(SDL_Window* win) {
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    // TEMP
    ImGui::ShowDemoWindow();
}

void gui::display(gfx::renderer rnd) {
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), rnd.base);
}
