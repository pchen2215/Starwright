#include "ui.h"
#include <misc/freetype/imgui_freetype.h>

// ================================================================================================

namespace ui::detail {

    static ImGuiStyle base_style;

}

// ================================================================================================

void ui::init(SDL_Window* win, SDL_Renderer* rnd) {
    ImGui::CreateContext();
    
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.Fonts->SetFontLoader(ImGuiFreeType::GetFontLoader());

    ImGui_ImplSDL3_InitForSDLRenderer(win, rnd);
    ImGui_ImplSDLRenderer3_Init(rnd);

    // Set style fields
    ImGuiStyle& sty = ImGui::GetStyle();
    {
        // Windows
        sty.WindowPadding = { 6, 6 };
        sty.WindowRounding = 0;
        sty.WindowBorderSize = 1;
        sty.WindowMenuButtonPosition = ImGuiDir_None;

        // Child windows
        sty.ChildRounding = 0;
        sty.ChildBorderSize = 1;

        // Popup windows
        sty.PopupRounding = 0;
        sty.PopupBorderSize = 1;

        // Frames
        sty.FramePadding = { 4, 2 };
        sty.FrameRounding = 0;
        sty.FrameBorderSize = 1;

        // Items
        sty.ItemSpacing = { 4, 4 };
        sty.ItemInnerSpacing = { 4, 4 };

        // Scrollbars
        sty.ScrollbarSize = 12;
        sty.ScrollbarRounding = 0;
        sty.ScrollbarPadding = 2;

        // Grabs
        sty.GrabMinSize; // TODO
        sty.GrabRounding = 0;

        // Images
        sty.ImageRounding = 0;
        sty.ImageBorderSize = 1;

        // Tabs
        sty.TabRounding = 0;
        sty.TabBorderSize = 1;
        sty.TabMinWidthBase; // TODO
        sty.TabMinWidthShrink; // TODO
        sty.TabCloseButtonMinWidthSelected; // TODO
        sty.TabCloseButtonMinWidthUnselected; // TODO
        sty.TabBarBorderSize = 1;
        sty.TabBarOverlineSize; // TODO

        // Tables

        // Trees
        sty.TreeLinesFlags = ImGuiTreeNodeFlags_DrawLinesToNodes;

        // Drag-drop

        // Colors

        // Separators

        // Misc
    }
    detail::base_style = sty;
}

// ================================================================================================

void ui::set_theme() {
    ImGuiStyle& style = ImGui::GetStyle();

    static constexpr ImVec4 COL_UNDEF = { 1, 0, 1, 1 };
    static constexpr ImVec4 COL_INVIS = { 0, 0, 0, 0 };
    static constexpr ImVec4 COL_WINDOW_BG = to_imcol(5, 5, 5, 255);

    auto set = [c1 = style.Colors, c2 = detail::base_style.Colors](ImGuiCol_ col, ImVec4 val) {
        c1[col] = c2[col] = val;
    };

    set(ImGuiCol_Text, { 1, 1, 1, 1 });
    set(ImGuiCol_TextDisabled, { .5, .5, .5, 1 });
    set(ImGuiCol_WindowBg, COL_WINDOW_BG);
    set(ImGuiCol_ChildBg, COL_INVIS);
    set(ImGuiCol_PopupBg, COL_WINDOW_BG);
    set(ImGuiCol_Border, to_imcol(50, 50, 50, 255));
    set(ImGuiCol_BorderShadow, COL_INVIS);
    // cols[ImGuiCol_FrameBg] =                    { 0.16f, 0.29f, 0.48f, 0.54f };
    // cols[ImGuiCol_FrameBgHovered] =             { 0.26f, 0.59f, 0.98f, 0.40f };
    // cols[ImGuiCol_FrameBgActive] =              { 0.26f, 0.59f, 0.98f, 0.67f };
    // cols[ImGuiCol_TitleBg] =                    { 0.04f, 0.04f, 0.04f, 1.00f };
    // cols[ImGuiCol_TitleBgActive] =              { 0.16f, 0.29f, 0.48f, 1.00f };
    // cols[ImGuiCol_TitleBgCollapsed] =           { 0.00f, 0.00f, 0.00f, 0.51f };
    // cols[ImGuiCol_MenuBarBg] =                  { 0.14f, 0.14f, 0.14f, 1.00f };
    // cols[ImGuiCol_ScrollbarBg] =                { 0.02f, 0.02f, 0.02f, 0.53f };
    // cols[ImGuiCol_ScrollbarGrab] =              { 0.31f, 0.31f, 0.31f, 1.00f };
    // cols[ImGuiCol_ScrollbarGrabHovered] =       { 0.41f, 0.41f, 0.41f, 1.00f };
    // cols[ImGuiCol_ScrollbarGrabActive] =        { 0.51f, 0.51f, 0.51f, 1.00f };
    // cols[ImGuiCol_CheckMark] =                  { 0.26f, 0.59f, 0.98f, 1.00f };
    // cols[ImGuiCol_CheckboxSelectedBg] =         { 0.22f, 0.48f, 0.80f, 0.45f };
    // cols[ImGuiCol_SliderGrab] =                 { 0.24f, 0.52f, 0.88f, 1.00f };
    // cols[ImGuiCol_SliderGrabActive] =           { 0.26f, 0.59f, 0.98f, 1.00f };
    // cols[ImGuiCol_Button] =                     { 0.26f, 0.59f, 0.98f, 0.40f };
    // cols[ImGuiCol_ButtonHovered] =              { 0.26f, 0.59f, 0.98f, 1.00f };
    // cols[ImGuiCol_ButtonActive] =               { 0.06f, 0.53f, 0.98f, 1.00f };
    // cols[ImGuiCol_Header] =                     { 0.26f, 0.59f, 0.98f, 0.31f };
    // cols[ImGuiCol_HeaderHovered] =              { 0.26f, 0.59f, 0.98f, 0.80f };
    // cols[ImGuiCol_HeaderActive] =               { 0.26f, 0.59f, 0.98f, 1.00f };
    // cols[ImGuiCol_Separator] =                  { 0.43f, 0.43f, 0.50f, 0.50f };
    // cols[ImGuiCol_SeparatorHovered] =           { 0.10f, 0.40f, 0.75f, 0.78f };
    // cols[ImGuiCol_SeparatorActive] =            { 0.10f, 0.40f, 0.75f, 1.00f };
    // cols[ImGuiCol_ResizeGrip] =                 { 0.26f, 0.59f, 0.98f, 0.20f };
    // cols[ImGuiCol_ResizeGripHovered] =          { 0.26f, 0.59f, 0.98f, 0.67f };
    // cols[ImGuiCol_ResizeGripActive] =           { 0.26f, 0.59f, 0.98f, 0.95f };
    // cols[ImGuiCol_InputTextCursor] =            { 1.00f, 1.00f, 1.00f, 1.00f };
    // cols[ImGuiCol_TabHovered] =                 { 0.26f, 0.59f, 0.98f, 0.80f };
    // cols[ImGuiCol_Tab] =                        { 0.18f, 0.35f, 0.58f, 0.86f };
    // cols[ImGuiCol_TabSelected] =                { 0.20f, 0.41f, 0.68f, 1.00f };
    // cols[ImGuiCol_TabSelectedOverline] =        { 0.26f, 0.59f, 0.98f, 1.00f };
    // cols[ImGuiCol_TabDimmed] =                  { 0.07f, 0.10f, 0.15f, 0.97f };
    // cols[ImGuiCol_TabDimmedSelected] =          { 0.14f, 0.26f, 0.42f, 1.00f };
    // cols[ImGuiCol_TabDimmedSelectedOverline] =  { 0.50f, 0.50f, 0.50f, 0.00f };
    // cols[ImGuiCol_PlotLines] =                  { 0.61f, 0.61f, 0.61f, 1.00f };
    // cols[ImGuiCol_PlotLinesHovered] =           { 1.00f, 0.43f, 0.35f, 1.00f };
    // cols[ImGuiCol_PlotHistogram] =              { 0.90f, 0.70f, 0.00f, 1.00f };
    // cols[ImGuiCol_PlotHistogramHovered] =       { 1.00f, 0.60f, 0.00f, 1.00f };
    // cols[ImGuiCol_TableHeaderBg] =              { 0.19f, 0.19f, 0.20f, 1.00f };
    // cols[ImGuiCol_TableBorderStrong] =          { 0.31f, 0.31f, 0.35f, 1.00f };
    // cols[ImGuiCol_TableBorderLight] =           { 0.23f, 0.23f, 0.25f, 1.00f };
    // cols[ImGuiCol_TableRowBg] =                 { 0.00f, 0.00f, 0.00f, 0.00f };
    // cols[ImGuiCol_TableRowBgAlt] =              { 1.00f, 1.00f, 1.00f, 0.06f };
    // cols[ImGuiCol_TextLink] =                   { 0.26f, 0.59f, 0.98f, 1.00f };
    // cols[ImGuiCol_TextSelectedBg] =             { 0.26f, 0.59f, 0.98f, 0.35f };
    // cols[ImGuiCol_TreeLines] =                  { 0.43f, 0.43f, 0.50f, 0.50f };
    // cols[ImGuiCol_DragDropTarget] =             { 1.00f, 1.00f, 0.00f, 0.90f };
    // cols[ImGuiCol_DragDropTargetBg] =           { 0.00f, 0.00f, 0.00f, 0.00f };
    // cols[ImGuiCol_UnsavedMarker] =              { 1.00f, 1.00f, 1.00f, 1.00f };
    // cols[ImGuiCol_NavCursor] =                  { 0.26f, 0.59f, 0.98f, 1.00f };
    // cols[ImGuiCol_NavWindowingHighlight] =      { 1.00f, 1.00f, 1.00f, 0.70f };
    // cols[ImGuiCol_NavWindowingDimBg] =          { 0.80f, 0.80f, 0.80f, 0.20f };
    // cols[ImGuiCol_ModalWindowDimBg] =           { 0.80f, 0.80f, 0.80f, 0.35f };
}

// ================================================================================================

void ui::set_font(const std::string& ttf) {
    ImFontConfig cfg;
    cfg.OversampleH = 3;
    cfg.OversampleV = 1;
    cfg.FontLoaderFlags |= ImGuiFreeTypeLoaderFlags_LightHinting;

    ImGuiIO& io = ImGui::GetIO();
    io.FontDefault = io.Fonts->AddFontFromFileTTF(ttf.data(), metrics.dp(17), &cfg);
}

// ================================================================================================

void ui::begin_frame(const app_state& appst) {
    if (appst.dpi != metrics.dpi()) {
        metrics.rebuild(appst.dpi);

        ImGuiStyle& sty = ImGui::GetStyle();
        sty = detail::base_style;
        sty.ScaleAllSizes(appst.dpi);

        // TODO figure out should rebuild font here?
        sty.FontScaleDpi = appst.dpi;
    }

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

// ================================================================================================
