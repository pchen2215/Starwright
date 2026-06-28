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

    // Set style fields
    ImGuiStyle& th = ImGui::GetStyle();
    {
        // Windows
        th.WindowPadding = { 6, 6 };
        th.WindowRounding = 0;
        th.WindowBorderSize = 1;
        th.WindowMenuButtonPosition = ImGuiDir_None;

        // Child windows
        th.ChildRounding = 0;
        th.ChildBorderSize = 1;

        // Popup windows
        th.PopupRounding = 0;
        th.PopupBorderSize = 1;

        // Frames
        th.FramePadding = { 4, 2 };
        th.FrameRounding = 0;
        th.FrameBorderSize = 1;

        // Items
        th.ItemSpacing = { 4, 4 };
        th.ItemInnerSpacing = { 4, 4 };

        // Scrollbars
        th.ScrollbarSize = 12;
        th.ScrollbarRounding = 0;
        th.ScrollbarPadding = 2;

        // Grabs
        th.GrabMinSize; // TODO
        th.GrabRounding = 0;

        // Images
        th.ImageRounding = 0;
        th.ImageBorderSize = 1;

        // Tabs
        th.TabRounding = 0;
        th.TabBorderSize = 1;
        th.TabMinWidthBase; // TODO
        th.TabMinWidthShrink; // TODO
        th.TabCloseButtonMinWidthSelected; // TODO
        th.TabCloseButtonMinWidthUnselected; // TODO
        th.TabBarBorderSize = 1;
        th.TabBarOverlineSize; // TODO

        // Tables

        // Trees
        th.TreeLinesFlags = ImGuiTreeNodeFlags_DrawLinesToNodes;

        // Drag-drop

        // Colors

        // Separators

        // Misc
    }
}

void gui::deinit() {
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

// ================================================================================================

void gui::set_theme() {
    ImGuiStyle& style = ImGui::GetStyle();

    static constexpr ImVec4 COL_UNDEF = { 1, 0, 1, 1 };
    static constexpr ImVec4 COL_INVIS = { 0, 0, 0, 0 };
    static constexpr ImVec4 COL_WINDOW_BG = { .01, .01, .01, .85 };

    ImVec4* colors = style.Colors;

    colors[ImGuiCol_Text] = { 1, 1, 1, 1 };
    colors[ImGuiCol_TextDisabled] = { .5, .5, .5, 1 };
    colors[ImGuiCol_WindowBg] = COL_WINDOW_BG;
    colors[ImGuiCol_ChildBg] = COL_INVIS;
    colors[ImGuiCol_PopupBg] = COL_WINDOW_BG;
    colors[ImGuiCol_Border] = { .2, .2, .2, 1 };
    colors[ImGuiCol_BorderShadow] = COL_INVIS;
    // colors[ImGuiCol_FrameBg] = ImVec4(0.10f, 0.10f, 0.10f, 0.29f);
    // colors[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.20f, 0.20f, 0.39f);
    // colors[ImGuiCol_FrameBgActive] = ImVec4(0.29f, 0.29f, 0.29f, 0.49f);
    // colors[ImGuiCol_TitleBg] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
    // colors[ImGuiCol_TitleBgActive] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
    // colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.02f, 0.02f, 0.02f, 0.80f);
    // colors[ImGuiCol_MenuBarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.80f);
    // colors[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.80f);
    // colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.12f, 0.12f, 0.12f, 0.49f);
    // colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.16f, 0.16f, 0.16f, 0.59f);
    // colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.20f, 0.20f, 0.20f, 0.78f);
    // colors[ImGuiCol_CheckMark] = ImVec4(0.84f, 0.84f, 0.84f, 1.00f);
    // colors[ImGuiCol_CheckboxSelectedBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    // colors[ImGuiCol_SliderGrab] = ImVec4(0.22f, 0.22f, 0.22f, 0.80f);
    // colors[ImGuiCol_SliderGrabActive] = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
    // colors[ImGuiCol_Button] = ImVec4(0.16f, 0.16f, 0.16f, 0.59f);
    // colors[ImGuiCol_ButtonHovered] = ImVec4(0.22f, 0.22f, 0.22f, 0.78f);
    // colors[ImGuiCol_ButtonActive] = ImVec4(0.27f, 0.27f, 0.27f, 0.98f);
    // colors[ImGuiCol_Header] = ImVec4(0.08f, 0.08f, 0.08f, 0.61f);
    // colors[ImGuiCol_HeaderHovered] = ImVec4(0.12f, 0.12f, 0.12f, 0.80f);
    // colors[ImGuiCol_HeaderActive] = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);
    // colors[ImGuiCol_Separator] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    // colors[ImGuiCol_SeparatorHovered] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    // colors[ImGuiCol_SeparatorActive] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    // colors[ImGuiCol_ResizeGrip] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    // colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    // colors[ImGuiCol_ResizeGripActive] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    // colors[ImGuiCol_InputTextCursor] = ImVec4(0.84f, 0.84f, 0.84f, 1.00f);
    // colors[ImGuiCol_TabHovered] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    // colors[ImGuiCol_Tab] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
    // colors[ImGuiCol_TabSelected] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    // colors[ImGuiCol_TabSelectedOverline] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_TabDimmed] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_TabDimmedSelected] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_TabDimmedSelectedOverline] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_PlotLines] = ImVec4(0.84f, 0.84f, 0.84f, 1.00f);
    // colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_PlotHistogram] = ImVec4(0.84f, 0.84f, 0.84f, 1.00f);
    // colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_TableHeaderBg] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
    // colors[ImGuiCol_TableBorderStrong] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    // colors[ImGuiCol_TableBorderLight] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    // colors[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    // colors[ImGuiCol_TableRowBgAlt] = ImVec4(0.02f, 0.02f, 0.02f, 0.80f);
    // colors[ImGuiCol_TextLink] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_TextSelectedBg] = ImVec4(0.39f, 0.39f, 0.39f, 0.39f);
    // colors[ImGuiCol_TreeLines] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
    // colors[ImGuiCol_DragDropTarget] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_DragDropTargetBg] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_UnsavedMarker] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_NavCursor] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_NavWindowingDimBg] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    // colors[ImGuiCol_ModalWindowDimBg] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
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
