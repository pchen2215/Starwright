#include "map.h"
#include "gui.h"
#include "sys/in.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

// ================================================================================================

void gui::draw_map(const sim::instance& sim, camera* cam) {

    // Handle input
    {
        if (sys::in::key_down_one(SDL_SCANCODE_W, SDL_SCANCODE_UP)) {
            cam->shift(0, 5 * cam->zoom_val());
        }
        if (sys::in::key_down_one(SDL_SCANCODE_A, SDL_SCANCODE_LEFT)) {
            cam->shift(-5 * cam->zoom_val(), 0);
        }
        if (sys::in::key_down_one(SDL_SCANCODE_S, SDL_SCANCODE_DOWN)) {
            cam->shift(0, -5 * cam->zoom_val());
        }
        if (sys::in::key_down_one(SDL_SCANCODE_D, SDL_SCANCODE_RIGHT)) {
            cam->shift(5 * cam->zoom_val(), 0);
        }

        if (sys::in::key_down(SDL_SCANCODE_MINUS)) {
            cam->set_zoom_val(cam->zoom_val() * 1.05);
        }
        if (sys::in::key_down(SDL_SCANCODE_EQUALS)) {
            cam->set_zoom_val(cam->zoom_val() * 0.95);
        }
    }

    // Begin canvas
    const auto [w, h] = ImGui::GetMainViewport()->Size;
    const mat::vec2f dim = { w, h };
    {
        ImGui::SetNextWindowPos({ 0, 0 });
        ImGui::SetNextWindowSize({ dim.x, dim.y });

        gui::scoped::style style;
        style.push_var(ImGuiStyleVar_WindowBorderSize, 0);

        ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration
                                        | ImGuiWindowFlags_NoMove
                                        | ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::Begin("Canvas", nullptr, window_flags);
    }

    // Draw entities
    {
        using namespace ecs;

        const registry& reg = sim._registry;
        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        static std::vector<eid> in_view;
        in_view.clear();

        // sim._sys_grid.query(cam->bounds(screen), in_view);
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

        for (i32 i = 0; i < in_view.size(); i++) {
            const cmp::star_system& sys = reg.get_component<cmp::star_system>(in_view[i]);

            for (const eid id: sys.stars) {
                const mat::vec2d wpos = reg.get_component<cmp::move>(id).position;
                const mat::vec2f spos = cam->world_to_screen(wpos, dim);

                ImVec2 c = { spos.x, spos.y };
                const f32 r = 3 * get_dpi();
                const ImU32 fill = IM_COL32(255, 255, 255, 255);
                const ImU32 outline = IM_COL32(155, 155, 155, 255);
                draw_list->AddCircleFilled(c, r, fill);
                draw_list->AddCircle(c, r, outline);

                const std::string& label = reg.get_component<cmp::name>(id).val;
                c.x -= ImGui::CalcTextSize(label.data()).x / 2;
                c.y += r + 2 * get_dpi();
                draw_list->AddText(c, fill, label.data());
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
