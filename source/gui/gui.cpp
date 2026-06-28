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

static constexpr ImVec4 to_imcol(u8 r, u8 g, u8 b, u8 a) {
    return { r / 255.f, g / 255.f, b / 255.f, a / 255.f };
}

static constexpr ImVec4 to_imcol(gfx::rgba col) { return to_imcol(col.r, col.g, col.b, col.a); }

void gui::set_theme() {
    ImGuiStyle& style = ImGui::GetStyle();

    static constexpr ImVec4 COL_UNDEF = { 1, 0, 1, 1 };
    static constexpr ImVec4 COL_INVIS = { 0, 0, 0, 0 };
    static constexpr ImVec4 COL_WINDOW_BG = to_imcol(5, 5, 5, 235);

    ImVec4* cols = style.Colors;
    cols[ImGuiCol_Text] = { 1, 1, 1, 1 };
    cols[ImGuiCol_TextDisabled] = { .5, .5, .5, 1 };
    cols[ImGuiCol_WindowBg] = COL_WINDOW_BG;
    cols[ImGuiCol_ChildBg] = COL_INVIS;
    cols[ImGuiCol_PopupBg] = COL_WINDOW_BG;
    cols[ImGuiCol_Border] = to_imcol(50, 50, 50, 255);
    cols[ImGuiCol_BorderShadow] = COL_INVIS;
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
