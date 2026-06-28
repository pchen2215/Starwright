#include "map.h"
#include "gui.h"
#include "sys/in.h"
#include "common/math/math.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

// ================================================================================================

struct body_draw_props {
    std::string name;
    ImVec2 c;
    f32 r = 0;
    f32 stroke = 0;
    ImU32 col = 0;
    ImU32 scol = 0;
};

static body_draw_props draw_props(const ecs::registry& reg, const gui::camera* cam,
                                  mat::vec2f dim, ecs::eid id) {
    using namespace ecs;

    const mat::vec2f pos = cam->world_to_screen(reg.get_component<cmp::movable>(id).pos, dim);
    const f32 r = cam->world_to_screen(reg.get_component<ecs::cmp::radius>(id).val);
    const f32 dpi = gui::get_dpi();

    gfx::rgba col = { 255, 255, 255, 255 }; // TEMP - later determine based on game situation

    body_draw_props props = {
        .c = { pos.x, pos.y },
        .r = std::max(4.f, r) * dpi,
        .col = IM_COL32(col.r, col.g, col.b, col.a)
    };

    if (cam->zoom_val() < 100000) {
        col.r -= 100;
        col.g -= 100;
        col.b -= 100;

        props.name = reg.get_component<cmp::name>(id).val;
        props.stroke = std::clamp(std::cbrtf(r), 2.f * dpi, 10.f * dpi);
        props.scol = IM_COL32(col.r, col.g, col.b, col.a);
    }

    return props;
}

// ================================================================================================

void gui::draw_map(const sim::instance& sim, camera* cam) {
    const auto [w, h] = ImGui::GetMainViewport()->Size;
    const mat::vec2f dim = { w, h };

    // TEMP
    static f32 bg_col[3] = { 10. / 255, 10. / 255, 10. / 255 }; // (10, 10, 10, 255)
    static f32 orbit_path_col[3] = { .2, .2, .2 };
    {
        scoped::window win("map colors", nullptr, { 100, 100 });
        ImGui::ColorEdit3("Background", bg_col);
        ImGui::ColorEdit3("Orbit path", orbit_path_col);
    }
    // TEMP

    // Begin canvas
    gui::scoped::style style;
    style.push_var(ImGuiStyleVar_WindowBorderSize, 0);
    style.push_color(ImGuiCol_WindowBg, bg_col[0] * 255, bg_col[1] * 255, bg_col[2] * 255, 255);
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

        static std::vector<eid> visible;
        static std::vector<body_draw_props> to_draw;
        visible.clear();
        to_draw.clear();

        // Query for systems in camera with 1000 AU + 10% camera bounds as padding
        {
            const mat::vec2d padding = { 1000, 1000 };
            mat::rectd bbox = cam->bounds(dim * 1.1);
            bbox = mat::rectd(bbox.bl() - padding, bbox.tr() + padding);
            sim::query_coarse(reg, sim.loc_grid, bbox, visible);
        }

        for (i32 i = 0; i < visible.size(); i++) {
            const auto& sys = reg.get_component<cmp::star_system>(visible[i]);

            for (const eid id: sys.stars) {
                to_draw.push_back(draw_props(reg, cam, dim, id));
            }

            for (const eid id: sys.bodies) {
                to_draw.push_back(draw_props(reg, cam, dim, id));

                const auto& node = reg.get_component<cmp::orbit_node>(id);
                const mat::vec2d par_pos = reg.get_component<cmp::movable>(node.parent).pos;
                const ellipse path = reg.get_component<cmp::kepler>(id).to_ellipse();

                static std::vector<ImVec2> polyline_buf;
                polyline_buf.clear();
                {
                    const f32 r = cam->world_to_screen(path.rx);
                    const i32 segs = draw_list->_CalcCircleAutoSegmentCount(r);
                    const f64 drot = mat::dtor(360) / segs;
                    for (i32 i = 0; i < segs; i++) {
                        const mat::vec2d pt = par_pos + path.at_parametric(drot * i);
                        const mat::vec2f pos = cam->world_to_screen(pt, dim);
                        polyline_buf.emplace_back(pos.x, pos.y);
                    }

                    const ImU32 col = IM_COL32(orbit_path_col[0] * 255, orbit_path_col[1] * 255, orbit_path_col[2] * 255, 255);
                    draw_list->AddPolyline(polyline_buf.data(), polyline_buf.size(), col, 1.f, ImDrawFlags_Closed);
                }
            }

            for (const eid id: sys.spacecraft) {

                // TODO

            }
        }

        for (const body_draw_props& props: to_draw) {
            if (props.stroke != 0) {
                draw_list->AddCircleFilled(props.c, props.r, props.col);
                draw_list->AddCircle(props.c, props.r, props.scol, 0, props.stroke);
            } else {
                const ImVec2 max = { props.c.x + get_dpi(), props.c.y + get_dpi() };
                draw_list->AddRectFilled(props.c, max, props.scol);
            }
        }

        for (body_draw_props& props: to_draw) {
            props.c.x -= ImGui::CalcTextSize(props.name.data()).x / 2;
            props.c.y += props.r + props.stroke + (2 * get_dpi());
            draw_list->AddText(props.c, props.col, props.name.data());
        }
    }

    ImGui::End();
}

// ================================================================================================
