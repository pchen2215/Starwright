#include "gui.h"

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

// =======================================================================================

void gui::init(const gfx::winpt win, gfx::renderer rnd) {
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui_ImplSDL3_InitForSDLRenderer(win, rnd.base);
    ImGui_ImplSDLRenderer3_Init(rnd.base);

    ImGuiStyle& style = ImGui::GetStyle();
    style.FontSizeBase = FONT_SIZE;
    style.WindowBorderSize = 1;
    style.WindowRounding = 0;
    style.FrameBorderSize = 1;

    // TEMP
    {
        const ImVec4 base = { (f32)20 / 255, (f32)20 / 255, (f32)20 / 255, 1 };
        const ImVec4 hover = { (f32)40 / 255, (f32)40 / 255, (f32)40 / 255, 1 };
        const ImVec4 active = { (f32)60 / 255, (f32)60 / 255, (f32)60 / 255, 1 };

        const ImVec4 border = { (f32)70 / 255, (f32)70 / 255, (f32)70 / 255, 1 };

        style.Colors[ImGuiCol_Border] = border;

        style.Colors[ImGuiCol_WindowBg] = base;
        style.Colors[ImGuiCol_MenuBarBg] = base;
        style.Colors[ImGuiCol_Button] = base;

        style.Colors[ImGuiCol_ButtonHovered] = hover;
        style.Colors[ImGuiCol_TabHovered] = hover;
        style.Colors[ImGuiCol_FrameBgHovered] = hover;
        style.Colors[ImGuiCol_HeaderHovered] = hover;
        style.Colors[ImGuiCol_ResizeGripHovered] = hover;
        style.Colors[ImGuiCol_ScrollbarGrabHovered] = hover;

        style.Colors[ImGuiCol_ButtonActive] = active;
        style.Colors[ImGuiCol_HeaderActive] = active;
        style.Colors[ImGuiCol_TabSelected] = active;
        style.Colors[ImGuiCol_FrameBgActive] = active;
        style.Colors[ImGuiCol_Header] = active;
    }
    // TEMP
}

// =======================================================================================

void gui::deinit() {
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

// =======================================================================================

void gui::handle_event(const SDL_Event& e) {
    ImGui_ImplSDL3_ProcessEvent(&e);
}

// =======================================================================================

void gui::begin_frame(const gfx::winpt win) {
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGuiWindowFlags flags = 0;
    flags |= ImGuiWindowFlags_NoResize;
    flags |= ImGuiWindowFlags_MenuBar;
    flags |= ImGuiWindowFlags_NoDecoration;
    flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    if (gfx::win_is_maximized(win)) {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    } else ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 4);

    ImGui::SetNextWindowPos({ 0, 0 });
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    ImGui::Begin("Starwright 4x", nullptr, flags); {
        ImGui::PopStyleVar(2);

        ImGui::BeginMenuBar(); {

            ImGui::SetCursorPosX(ImGui::GetStyle().WindowPadding.x);
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 20, 0 });
            if (ImGui::BeginMenu("Game")) {

                ImGui::EndMenu();
            }
            ImGui::PopStyleVar();

            if (ImGui::BeginMenu("Character")) {

                ImGui::EndMenu();
            }

            const f32 x_avail = ImGui::GetContentRegionAvail().x;
            ImGui::SetCursorPosX(x_avail + ImGui::GetCursorPosX() - MMC_WIDTH);

            if (ImGui::Button("##MIN", { MMC_BUTTON_WIDTH, 0 })) {
                gfx::win_minimize(win);
            }
            if (ImGui::Button("##MAX", { MMC_BUTTON_WIDTH, 0 })) {
                const bool max = gfx::win_is_maximized(win);
                max ? gfx::win_restore(win) : gfx::win_maximize(win);
            }

            ImVec4 c = { (f32)170 / 255, (f32)60 / 255, (f32)50 / 255, 1 };
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, c);
            c = { (f32)130 / 255, (f32)20 / 255, (f32)10 / 255, 1 };
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, c);

            if (ImGui::Button("##CLOSE", { MMC_BUTTON_WIDTH, 0 })) {
                exit(0);
            }
            ImGui::PopStyleColor(2);
        } ImGui::EndMenuBar();
        ImGui::PopStyleVar(2);

    } ImGui::End();

    ImGui::ShowDemoWindow();
}

// =======================================================================================

void gui::display(gfx::renderer rnd) {
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), rnd.base);
}

// =======================================================================================

void gui::apply_theme() {



}

// =======================================================================================

void gui::set_font(const std::string& ttf) {
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->AddFontFromFileTTF(ttf.c_str());
}

// =======================================================================================

void gui::set_dpi(const f32 dpi) {
    assert(0 < dpi);
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(dpi);
    style.FontScaleDpi = dpi;
}

// =======================================================================================
