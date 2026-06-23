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
        f64 val = 5 * cam->zoom_val();
        if (sys::in::key_down(SDL_SCANCODE_LSHIFT)) { val *= 2; }

        if (sys::in::key_down(SDL_SCANCODE_W)) { cam->shift(0, val); }
        if (sys::in::key_down(SDL_SCANCODE_A)) { cam->shift(-val, 0); }
        if (sys::in::key_down(SDL_SCANCODE_S)) { cam->shift(0, -val); }
        if (sys::in::key_down(SDL_SCANCODE_D)) { cam->shift(val, 0); }

        if (sys::in::key_down(SDL_SCANCODE_MINUS)) {
            cam->set_zoom_val(cam->zoom_val() * 1.05);
        }
        if (sys::in::key_down(SDL_SCANCODE_EQUALS)) {
            cam->set_zoom_val(cam->zoom_val() * 0.95);
        }
    }

    // Draw entities
    {
        using namespace ecs;

        const registry& reg = sim._registry;
        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        static std::vector<eid> in_view;
        in_view.clear();

        // sim._sys_grid.query(cam->bounds(dim), in_view);

        // TEMP - this block should be replaced by querying the system grid
        mat::rectd bbox = cam->bounds(dim);
        eid id = 0;
        while (reg.exists(id)) {
            if (reg.has_component<cmp::star_system>(id)) {
                const mat::vec2d pos = reg.get_component<cmp::move>(id).position;
                if (bbox.contains(pos)) {
                    in_view.push_back(id);
                }
            }
            id++;
        }
        // TEMP

        for (i32 i = 0; i < in_view.size(); i++) {
            const cmp::star_system& sys = reg.get_component<cmp::star_system>(in_view[i]);

            for (const eid id: sys.stars) {
                const std::string& name = reg.get_component<cmp::name>(id).val;
                const mat::vec2d wpos = reg.get_component<cmp::move>(id).position;
                const mat::vec2f spos = cam->world_to_screen(wpos, dim);

                // TEMP - this block draws the star but the style/radius should be determined based on game factors
                ImVec2 c = { spos.x, spos.y };

                const f32 r = std::max(4.0, cam->world_to_screen(units::km_to_au(695700))) * get_dpi();
                const f32 stroke = 2 * get_dpi();
                const ImU32 fill = IM_COL32(255, 255, 255, 255);
                const ImU32 outline = IM_COL32(155, 155, 155, 255);

                draw_list->AddCircleFilled(c, r, fill);
                draw_list->AddCircle(c, r, outline, 0, stroke);

                c.x -= ImGui::CalcTextSize(name.data()).x / 2;
                c.y += r + stroke;
                draw_list->AddText(c, fill, name.data());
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
