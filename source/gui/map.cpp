#include "map.h"
#include "gui.h"
#include "sys/in.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

// ================================================================================================

void gui::draw_map(const sim::instance& sim, camera* cam) {
    const auto [w, h] = ImGui::GetMainViewport()->Size;
    const mat::vec2f dim = { w, h };

    // Begin canvas
    gui::scoped::style style;
    style.push_var(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::SetNextWindowPos({ 0, 0 });
    ImGui::SetNextWindowSize({ dim.x, dim.y });

    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration
                                    | ImGuiWindowFlags_NoMove
                                    | ImGuiWindowFlags_NoBringToFrontOnFocus;
    ImGui::Begin("Canvas", nullptr, window_flags);
    style.pop_all();

    // Check input state
    if (ImGui::IsWindowHovered()) {

        // Compute values
        f64 shift_val = cam->screen_to_world(20);
        f32 zoom_val = 0.1;
        if (sys::in::key_down(SDL_SCANCODE_LSHIFT)) { shift_val *= 2; }
        if (sys::in::key_down(SDL_SCANCODE_LSHIFT)) { zoom_val *= 3; }

        // Shift camera
        if (sys::in::key_down(SDL_SCANCODE_W)) { cam->shift(0, shift_val); }
        if (sys::in::key_down(SDL_SCANCODE_A)) { cam->shift(-shift_val, 0); }
        if (sys::in::key_down(SDL_SCANCODE_S)) { cam->shift(0, -shift_val); }
        if (sys::in::key_down(SDL_SCANCODE_D)) { cam->shift(shift_val, 0); }

        // Zoom camera
        const f32 wheel = ImGui::GetIO().MouseWheel;
        if (wheel != 0) {
            if (wheel > 0) { zoom_val = -zoom_val; }
            zoom_at(*cam, sys::in::cursor_pos(), dim, cam->zoom_val() * (1 + zoom_val));
        } else if (sys::in::key_down_one(SDL_SCANCODE_MINUS, SDL_SCANCODE_EQUALS)) {
            if (sys::in::key_down(SDL_SCANCODE_EQUALS)) { zoom_val = -zoom_val; }
            cam->set_zoom_val(cam->zoom_val() * (1 + zoom_val));
        }

        // Dragging
        static mat::vec2d wdown;
        static mat::vec2d wup;
        if (ImGui::IsMouseClicked(2)) {
            wdown = cam->screen_to_world(sys::in::cursor_pos(), dim);
        } else if (ImGui::IsMouseDown(2)) {
            wup = cam->screen_to_world(sys::in::cursor_pos(), dim);
            cam->shift(wdown - wup);
        }

    }

    // Query and draw entities
    {
        using namespace ecs;

        const registry& reg = sim._registry;
        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        static std::vector<eid> in_view;
        in_view.clear();

        // Query for systems in camera with 1000 AU + 10% camera bounds as padding
        {
            const mat::vec2d padding = { 1000, 1000 };
            mat::rectd bbox = cam->bounds(dim * 1.1);
            bbox = mat::rectd(bbox.bl() - padding, bbox.tr() + padding);
            sim::query_coarse(reg, sim.loc_grid, bbox, in_view);
        }

        for (i32 i = 0; i < in_view.size(); i++) {
            const auto& sys = reg.get_component<cmp::star_system>(in_view[i]);

            for (const eid id: sys.stars) {
                const auto& name = reg.get_component<cmp::name>(id);
                const auto& move = reg.get_component<cmp::movable>(id);

                const mat::vec2f pos = cam->world_to_screen(move.pos, dim);
                ImVec2 c = { pos.x, pos.y };

                // TEMP - this block draws the star but the style/radius should be determined based on game factors
                const f32 r = std::max(4.f, cam->world_to_screen(units::km_to_au(695700))) * get_dpi();
                const f32 stroke = std::clamp(std::cbrt(r), 2.f * get_dpi(), 10.f * get_dpi());
                const ImU32 fill = IM_COL32(255, 255, 255, 255);
                const ImU32 outline = IM_COL32(155, 155, 155, 255);

                if (cam->zoom_val() < 100000) {
                    draw_list->AddCircleFilled(c, r, fill);
                    draw_list->AddCircle(c, r, outline, 0, stroke);

                    c.x -= ImGui::CalcTextSize(name.val.data()).x / 2;
                    c.y += r + stroke + (2 * get_dpi());
                    draw_list->AddText(c, fill, name.val.data());
                } else draw_list->AddRectFilled(c, { c.x + get_dpi(), c.y + get_dpi() }, fill);
                // TEMP
            }

            for (const eid id: sys.bodies) {

            }

            for (const eid id: sys.spacecraft) {

            }
        }
    }

    ImGui::End();
}

// ================================================================================================
