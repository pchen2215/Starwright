#include "gui.h"

static f32 __dpi_val = 1.0;

// ================================================================================================

f32 gui::get_dpi() {
    return __dpi_val;
}

// ================================================================================================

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
    style.ScaleAllSizes(gui::get_dpi());
    io.FontGlobalScale = gui::get_dpi();
}

// ================================================================================================
