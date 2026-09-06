#include "map.h"
#include "core/math/math.h"
#include "engine/sys/in.h"
#include "engine/ui/ui.h"

// ================================================================================================

enum map_mode {
    MAP_MODE_SYSTEM,
    MAP_MODE_GALAXY
};

// ================================================================================================

void ui::draw_map(const sim::state& sim, camera& cam, mat::vec2f dim) {

    // Check input state
    if (ImGui::IsWindowHovered()) {
        // Compute values
        f64 shift_val = cam.stow(20);
        f32 zoom_val = 0.05;
        if (sys::in::key_down(SDL_SCANCODE_LSHIFT)) { shift_val *= 2; }
        if (sys::in::key_down(SDL_SCANCODE_LSHIFT)) { zoom_val *= 3; }

        // Shift camera
        if (sys::in::key_down(SDL_SCANCODE_W)) { cam.pos.y += shift_val; }
        if (sys::in::key_down(SDL_SCANCODE_A)) { cam.pos.x -= shift_val; }
        if (sys::in::key_down(SDL_SCANCODE_S)) { cam.pos.y -= shift_val; }
        if (sys::in::key_down(SDL_SCANCODE_D)) { cam.pos.x += shift_val; }

        const mat::vec2f mouse = ui::get_mouse_relative_pos();

        // Zoom camera
        const f32 wheel = ImGui::GetIO().MouseWheel;
        if (wheel != 0) {
            if (wheel > 0) { zoom_val = -zoom_val; }
            zoom_at(cam, mouse, dim, cam.zoom_val() * (1 + zoom_val));
        } else if (sys::in::key_down_one(SDL_SCANCODE_MINUS, SDL_SCANCODE_EQUALS)) {
            if (sys::in::key_down(SDL_SCANCODE_EQUALS)) { zoom_val = -zoom_val; }
            cam.set_zoom_val(cam.zoom_val() * (1 + zoom_val));
        }

        // Dragging
        static mat::vec2d wdown;
        static mat::vec2d wup;
        if (ImGui::IsMouseClicked(2)) {
            wdown = cam.stow(mouse, dim);
        } else if (ImGui::IsMouseDown(2)) {
            wup = cam.stow(mouse, dim);
            cam.pos += wdown - wup;
        }

    }

    // Prepare camera mode
    map_mode mmode = MAP_MODE_GALAXY;

    // Query and draw entities
    {
        using namespace ecs;

        const registry& reg = sim.registry;
        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        static std::vector<eid> systems;
        static std::vector<eid> to_draw;
        systems.clear();
        to_draw.clear();

        // Query for systems in camera with 1000 AU + 5% camera bounds as padding
        {
            const mat::vec2d padding = { 1000, 1000 };
            mat::rectd bbox = cam.bounds(dim * 1.05);
            bbox = mat::rectd(bbox.bl() - padding, bbox.tr() + padding);
            sim::query_coarse(reg, sim.loc_grid, bbox, systems);
        }

        for (i32 i = 0; i < systems.size(); i++) {
            const auto& sys = reg.get_component<cmp::star_system>(systems[i]);

            for (const eid id: sys.stars) { to_draw.push_back(id); }
            for (const eid id: sys.bodies) {
                const eid par = reg.get_component<cmp::orbit_node>(id).parent;
                assert(par != NULL_ENT);

                // Don't draw if body's apparent position is < 4px from its parent
                const mat::vec2d p1 = reg.get_component<cmp::movable>(id).pos;
                const mat::vec2d p2 = reg.get_component<cmp::movable>(par).pos;
                const f32 cutoff = ui::metrics.dp(4);

                if (mat::distance(cam.wtos(p1, dim), cam.wtos(p2, dim)) < cutoff) {
                    continue;
                }
                mmode = MAP_MODE_SYSTEM;
                to_draw.push_back(id);

                // Draw orbit
                {
                    static std::vector<mat::vec2f> buf;
                    buf.clear();

                    const mat::ellipd path = reg.get_component<cmp::kepler>(id).to_ellipse();
                    const f32 r = std::max(cam.wtos(path.rx), cam.wtos(path.ry));
                    const i32 segs = std::clamp((i32)(std::sqrt(r) * 8), 12, 1024);
                    const f64 drot = mat::dtor(360) / segs;

                    // Force current body position to be vertex of orbit polyline
                    f64 initial = 0;
                    if (cam.bounds(dim).contains(p1)) {
                        initial = std::atan2(p1.y - path.c.y, p1.x - path.c.x);
                    }

                    for (i32 i = 0; i < segs; i++) {
                        const mat::vec2d pt = p2 + mat::at_polar(path, initial + drot * i);
                        buf.push_back(cam.wtos(pt, dim));
                    }

                    // TODO: get orbit path color from settings or smth
                    const rgba col = { 255, 0, 0, 255 };
                    draw_polyline(draw_list, buf, col, ui::metrics.dp(1), true);
                }
            }
        }

        // Draw bodies
        for (const eid id: to_draw) {
            mat::vec2f pos = cam.wtos(reg.get_component<cmp::movable>(id).pos, dim);
            f32 r = cam.wtos(reg.get_component<ecs::cmp::radius>(id).val);
            r = std::max(r, ui::metrics.dp(3.f));
            const f32 stroke = std::clamp(std::cbrtf(r), 2.f, 10.f);

            // TODO: get colors dynamically
            const rgba fill_col = { 255, 255, 255, 255 };
            const rgba outline_col = { 155, 155, 155, 255 };
            draw_circle_filled(draw_list, pos, r, fill_col);
            draw_circle(draw_list, pos, r, outline_col, ui::metrics.dp(stroke));

            const std::string& name = reg.get_component<cmp::name>(id).val;
            pos.x -= ImGui::CalcTextSize(name.data()).x / 2;
            pos.y += r + ui::metrics.dp(stroke + 1);
            // TODO: get color dynamically
            draw_text(draw_list, name, pos, { 255, 255, 255, 255 });
        }
    }
}

// ================================================================================================
