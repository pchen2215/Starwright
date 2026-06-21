#include "map.h"
#include "sys/in.h"

// ================================================================================================

void gui::draw_map(const sim::instance& sim, camera* cam, const f32 w, const f32 h) {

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

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    // 2. Strip borders, padding, and rounding for a seamless edge-to-edge fit
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    // 3. Use flags to lock down the window so the user cannot move or resize it
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | 
                                    ImGuiWindowFlags_NoMove | 
                                    ImGuiWindowFlags_NoResize | 
                                    ImGuiWindowFlags_NoSavedSettings | 
                                    ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("Map", nullptr, window_flags);

    ImGui::PopStyleVar();
    ImGui::PopStyleVar();
    ImGui::PopStyleVar();

    // Draw entities
    {
        using namespace ecs;

        const registry& reg = sim._registry;
        const mat::vec2f screen = { w, h };
        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        static std::vector<eid> in_view;
        in_view.clear();

        // sim._sys_grid.query(cam->bounds(screen), in_view);
        mat::rectd bbox = cam->bounds(screen);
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
                const mat::vec2f spos = cam->world_to_screen(wpos, screen);

                const ImU32 fill = IM_COL32(255, 255, 255, 255);
                const ImU32 outline = IM_COL32(155, 155, 155, 255);
                draw_list->AddCircleFilled({ spos.x, spos.y }, 3, fill);
                draw_list->AddCircle({ spos.x, spos.y }, 3, outline);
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
