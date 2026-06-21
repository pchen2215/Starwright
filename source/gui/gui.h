#ifndef __GUI_H
#define __GUI_H

#include "gfx/gfx.h"
#include "widgets.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <misc/freetype/imgui_freetype.h>

namespace gui {

// ================================================================================================
// INITIALIZATION

    inline void init(SDL_Window* win, SDL_Renderer* rnd) {
        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        io.Fonts->SetFontLoader(ImGuiFreeType::GetFontLoader());

        ImGui_ImplSDL3_InitForSDLRenderer(win, rnd);
        ImGui_ImplSDLRenderer3_Init(rnd);
    }

    inline void deinit() {
        ImGui_ImplSDLRenderer3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }

// ================================================================================================
// CONFIGURATION

    f32 get_dpi();
    void set_dpi(const f32 val);

    inline void add_font(const std::string& ttf) {
        ImFontConfig cfg;
        cfg.OversampleH = 3;
        cfg.OversampleV = 1;
        cfg.FontLoaderFlags |= ImGuiFreeTypeLoaderFlags_LightHinting;
        ImGui::GetIO().Fonts->AddFontFromFileTTF(ttf.data(), 17 * get_dpi(), &cfg);
    }

// ================================================================================================
// RUNTIME OPERATIONS

    inline void handle_event(const SDL_Event& e) {
        ImGui_ImplSDL3_ProcessEvent(&e);
    }

    inline void begin_frame(SDL_Window* win) {
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        ImGui::ShowDemoWindow();
    }

    inline void display(SDL_Renderer* rnd) {
        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), rnd);
    }

}

#endif
