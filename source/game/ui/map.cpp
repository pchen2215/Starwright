#include "map.h"
#include "sizes.h"
#include "core/math/math.h"
#include "engine/sys/in.h"
#include "engine/ui/ui.h"
#include <functional>

// ================================================================================================

enum map_mode {
    MAP_MODE_SYSTEM,
    MAP_MODE_GALAXY
};

// ================================================================================================

// Returns true if should break lock-on behavior
static bool process_camera_input(ui::camera& cam, mat::vec2f dim) {
    bool break_lock = false;

    // Panning/zoom values
    f64 pan_val = cam.stow(20);
    f32 zoom_val = 0.05;
    if (ImGui::IsKeyDown(ImGuiKey_LeftShift)) {
        pan_val *= 2;
        zoom_val *= 3;
    }

    // Check for panning
    {
        const bool up = ImGui::IsKeyDown(ImGuiKey_W);
        const bool left = ImGui::IsKeyDown(ImGuiKey_A);
        const bool down = ImGui::IsKeyDown(ImGuiKey_S);
        const bool right = ImGui::IsKeyDown(ImGuiKey_D);

        if (up || left || down || right) { break_lock = true; }
        if (up) { cam.pos.y += pan_val; }
        if (left) { cam.pos.x -= pan_val; }
        if (down) { cam.pos.y -= pan_val; }
        if (right) { cam.pos.x += pan_val; }
    }

    const mat::vec2f mpos_screen = ui::get_mouse_relative_pos();

    // Check for zooming
    {
        const f32 wheel = ImGui::GetIO().MouseWheel;
        if (wheel != 0) {
            if (wheel > 0) { zoom_val = -zoom_val; }
            zoom_at(cam, mpos_screen, dim, cam.zoom_val() * (1 + zoom_val));
        } else if (ImGui::IsKeyDown(ImGuiKey_Minus) || ImGui::IsKeyDown(ImGuiKey_Equal)) {
            if (ImGui::IsKeyDown(ImGuiKey_Equal)) { zoom_val = -zoom_val; }
            cam.set_zoom_val(cam.zoom_val() * (1 + zoom_val));
        }
    }

    // Check for dragging
    {
        static mat::vec2d wdown;
        static mat::vec2d wup;
        if (ImGui::IsMouseClicked(2)) {
            wdown = cam.stow(mpos_screen, dim);
            break_lock = true;
        } else if (ImGui::IsMouseDown(2)) {
            wup = cam.stow(mpos_screen, dim);
            cam.pos += wdown - wup;
        }
    }

    return break_lock;
}

// ================================================================================================

static void context_menu_eid_item(const sim::state& sim, const std::vector<ecs::eid>& context,
                             const std::string& label, const std::function<void(ecs::eid)> func) {
    using namespace ecs;
    const registry& reg = sim.registry;

    assert(!context.empty());
    if (context.size() == 1) {
        if (ImGui::MenuItem(label.data())) {
            func(context[0]);
        }
    } else {
        static std::vector<std::string> names;
        names.clear();
        for (eid id: context) {
            names.push_back(reg.get_component<cmp::name>(id).val);
        }
        assert(names.size() == context.size());

        if (ImGui::BeginMenu((label + "...").data())) {
            for (u32 i = 0; i < names.size(); i++) {
                if (ImGui::MenuItem(names[i].data())) {
                    func(context[i]);
                }
            }
            ImGui::EndMenu();
        }
    }
}

// ================================================================================================

void ui::map::open(const sim::state& sim, mat::vec2f dim, menu_manager& menus) {
    using namespace ecs;
    const registry& reg = sim.registry;

    // Check input state
    if (ImGui::IsWindowHovered()) {
        bool stop_following = process_camera_input(cam, dim);
        if (stop_following) { following = NULL_ENT; }
    }
    if (following != NULL_ENT) {
        cam.pos = reg.get_component<cmp::movable>(following).pos;
    }

    // Prepare buffers
    static std::vector<eid> systems;
    static std::vector<eid> to_draw;
    systems.clear();
    to_draw.clear();

    // Query and draw entities
    map_mode mmode = MAP_MODE_GALAXY;
    {
        ImDrawList* draw_list = ImGui::GetWindowDrawList();

        // Query for systems in 105% of camera bounds w/ 1000 AU of padding
        {
            const mat::vec2d padding = { 1000, 1000 };
            mat::rectd bbox = cam.bounds(dim * 1.05);
            bbox = mat::rectd(bbox.bl() - padding, bbox.tr() + padding);
            sim::query_coarse(reg, sim.loc_grid, bbox, systems);
        }

        for (const eid sid: systems) {
            const auto& sys = reg.get_component<cmp::star_system>(sid);

            for (const eid id: sys.stars) { to_draw.push_back(id); }
            for (const eid id: sys.bodies) {
                const eid par = reg.get_component<cmp::orbit_node>(id).parent;
                assert(par != NULL_ENT);

                // Don't draw if body's apparent position is too close to its parent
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
            f32 r = cam.wtos(reg.get_component<cmp::radius>(id).val);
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

    // User interaction
    {
        static std::vector<eid> hovering;
        const mat::vec2d mpos_world = cam.stow(ui::get_mouse_relative_pos(), dim);
        const mat::vec2f mpos_screen = ui::get_mouse_absolute_pos(); // absolute pos

        // Update hovered item(s)
        hovering.clear();
        if (mmode == MAP_MODE_SYSTEM) {

            // Get all items under mouse
            for (eid id: to_draw) {
                f64 r = reg.get_component<cmp::radius>(id).val;
                r += cam.stow(ui::metrics.dp(5)); // add padding for detection

                if (mat::distance(mpos_world, reg.get_component<cmp::movable>(id).pos) < r) {
                    hovering.push_back(id);
                }
            }

            // Sort items by distance to mouse
            std::sort(hovering.begin(), hovering.end(), [&reg, mpos_world](eid e1, eid e2) {
                const mat::vec2d pos1 = reg.get_component<cmp::movable>(e1).pos;
                const mat::vec2d pos2 = reg.get_component<cmp::movable>(e2).pos;
                return mat::distance2(mpos_world, pos1) < mat::distance2(mpos_world, pos2);
            });

        } else {

            // TODO: basically do same thing but for systems vector and cmp::stationary

        }

        if (ImGui::IsWindowHovered()) {
            if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                if (!hovering.empty()) {
                    // TODO: determine if hovered object is planet or ship
                    // click ship should select it, click planet should open inspect menu
                    menus.add_planet_menu(hovering[0], mpos_screen);
                }
            }
        }

        // Context menu
        static bool context_set = false;
        static std::vector<eid> context;
        ImGui::SetNextWindowSizeConstraints(ui::metrics[CONTEXT_MENU], { F32_MAX, F32_MAX });
        if (ImGui::BeginPopupContextWindow("CONTEXT MENU")) {
            // Register context upon first opening
            if (!context_set) {
                context_set = true;
                context = hovering;
            }

            if (!context.empty()) {
                context_menu_eid_item(sim, context, "Inspect", [&menus, mpos_screen](eid id) {
                    menus.add_planet_menu(id, mpos_screen); // TODO: determine if inspected object is planet or ship
                });

                context_menu_eid_item(sim, context, "Focus Camera", [this](ecs::eid id) {
                    following = id;
                });
            }

            ImGui::EndPopup();
        } else {
            // Clear context if menu not open
            context_set = false;
            context.clear();
        }
    }
}

// ================================================================================================
