#include "gui.h"
#include <misc/freetype/imgui_freetype.h>

// ================================================================================================

void gui::init(SDL_Window* win, SDL_Renderer* rnd) {
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.Fonts->SetFontLoader(ImGuiFreeType::GetFontLoader());

    ImGui_ImplSDL3_InitForSDLRenderer(win, rnd);
    ImGui_ImplSDLRenderer3_Init(rnd);

    // Set nonconfigurable style fields
    ImGuiStyle& th = ImGui::GetStyle();
    th.WindowMenuButtonPosition = ImGuiDir_None;
}

void gui::deinit() {
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

// ================================================================================================

void gui::set_theme() {
    ImGuiStyle& th = ImGui::GetStyle();

    th.WindowRounding = 0;
    th.WindowBorderSize = 1;

    th.WindowPadding = th.ItemSpacing = { 6, 6 };
    th.FramePadding = { 4, 2 };
}

// ================================================================================================

static f32 __dpi_val = 1.0;

f32 gui::get_dpi() {
    return __dpi_val;
}

void gui::set_dpi(const f32 val) {
    __dpi_val = val;

    ImGuiIO& io = ImGui::GetIO();
    ImGuiStyle& style = ImGui::GetStyle();

    // TEMP - rest of this function was vibe coded

    // Reset style to default before rescaling to avoid compounding scale on repeated calls
    static ImGuiStyle base_style;
    static bool base_style_saved = false;
    if (!base_style_saved) {
        base_style = style;
        base_style_saved = true;
    }

    style = base_style;
    style.ScaleAllSizes(__dpi_val);
    io.FontGlobalScale = __dpi_val;
}

// ================================================================================================

void gui::set_font(const std::string& ttf) {
    ImFontConfig cfg;
    cfg.OversampleH = 3;
    cfg.OversampleV = 1;
    cfg.FontLoaderFlags |= ImGuiFreeTypeLoaderFlags_LightHinting;
    ImGui::GetIO().Fonts->AddFontFromFileTTF(ttf.data(), 17 * get_dpi(), &cfg);
}

// ================================================================================================
