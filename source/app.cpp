#include "app.h"
#include "core/timer.h"
#include "engine/sys/in.h"
#include "engine/sys/event.h"
#include "engine/ui/ui.h"
#include "game/ui/sizes.h"
#include "simulation/core.h"
#include <chrono>

// TODO find a place to put all these
static app_state appst;

static sys::evt::bus evtbus;
static SDL_Window* win = nullptr;
static SDL_Renderer* rnd = nullptr;

static i32 fps = 60;

static bool paused = true;
static bool max_tps = false;
static i32 tps = 1;
// TODO

// ================================================================================================

bool app::init() {
    static constexpr u64 flags = SDL_WINDOW_RESIZABLE
                                 | SDL_WINDOW_BORDERLESS
                                 | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    win = SDL_CreateWindow("Starwright", 1600, 900, flags);
    rnd = SDL_CreateRenderer(win, nullptr);

    ui::init(win, rnd);
    ui::set_theme(); // TODO: read from file
    ui::set_font("fonts/IBMPlexMono-Regular.ttf"); // TODO: move to theme loading
    ui::init_metrics();

    appst.dpi = SDL_GetWindowDisplayScale(win);
    return true;
}

void app::deinit() {
    ui::deinit();
    SDL_DestroyRenderer(rnd);
    SDL_DestroyWindow(win);

    win = nullptr;
    rnd = nullptr;
}

// ================================================================================================

// TEMP
#include "game/ui/map.h"
#include "game/ui/menus.h"
// TEMP

static void draw_ui_game(const sim::state& st, ui::map& m, ui::menu_manager& menus) {
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration
                                   | ImGuiWindowFlags_NoMove
                                   | ImGuiWindowFlags_NoBringToFrontOnFocus;
    const mat::vec2f dim = ImGui::GetMainViewport()->WorkSize;
    ui::window win = {
        .title = "BASE",
        .flags = flags,
        .show_header = false
    };
    ui::window::scope scope(win, { 0, 0}, dim);
    m.open(st, dim, menus);
}
// TEMP

int app::run() {

    // TEMP - probably bundle this in struct
    sim::state sim;
    ui::map map;
    ui::menu_manager menus;
    // TEMP

    timer::tp last_tick = timer::now(); // time of last simulation tick

    mode m = MODE_MAIN_MENU;
    evtbus.sub(SDL_EVENT_QUIT, [&m]() { m = MODE_QUIT; }); // TODO find way to sub to bus during init

    while (m != MODE_QUIT) {
        ui::begin_frame(appst);

        const timer::tp fbegin = timer::now();
        const timer::ns fbudget = 1'000'000'000 / fps; // # of ns this frame should use
        const timer::ns tbudget = 1'000'000'000 / tps;

        {
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                sys::in::update_state(e);
                ui::handle_event(e);
                evtbus.pub(e);
            }
        }

        // TEMP - dev panel
        static ui::window win = {
            .title = "Dev Panel"
        };
        if (win.is_open) {
            ui::window::scope scope(win, { 10, 10 }, ui::metrics.dp({ 300, 200 }));

            static bool fullscreen = false;
            if (ImGui::Button("Maximize")) {
                SDL_SetWindowFullscreen(::win, true);
                fullscreen = true;
            }

            ImGui::SameLine();
            if (ImGui::Button("Restore")) {
                SDL_SetWindowFullscreen(::win, false);
                fullscreen = false;
            }

            static bool demo = false;
            ImGui::SameLine();
            if (ImGui::Button("Demo")) { demo = true; }
            if (demo) { ImGui::ShowDemoWindow(); }

            ImGui::Checkbox("pause", &paused);

            static int tps_loc = tps;
            ImGui::InputInt("tps", &tps_loc);
            if (ImGui::IsItemDeactivatedAfterEdit()) {
                tps = tps_loc = std::max(tps_loc, 1);
            }

            ImGui::Text("Current tick: %d", sim.tick);

            static auto checkpt = std::chrono::steady_clock::now();
            static u64 prev = sim.tick;
            static u64 curr = sim.tick;
            if ((std::chrono::steady_clock::now() - checkpt).count() > 1'000'000'000) {
                prev = curr;
                curr = sim.tick;
                checkpt = std::chrono::steady_clock::now();
            }
            ImGui::SameLine();
            ImGui::Text("(%d/s)", curr - prev);

            ImGui::Checkbox("max speed", &max_tps);

            if (ImGui::Button("Reset")) {
                sim.registry.clear();
                sim.loc_grid.deinit();
                sim.tick = 0;
                m = MODE_MAIN_MENU;
            }

            static f32 dpi = appst.dpi;
            ImGui::InputFloat("dpi", &dpi);
            if (ImGui::IsItemDeactivatedAfterEdit()) {
                appst.dpi = dpi;
            }
        }
        // TEMP

        switch (m) {
            case MODE_MAIN_MENU: {

                // TEMP
                const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration
                                               | ImGuiWindowFlags_NoMove
                                               | ImGuiWindowFlags_NoBringToFrontOnFocus;
                mat::vec2f win_dim = ImGui::GetMainViewport()->WorkSize;
                ui::window win = {
                    .title = "BASE",
                    .flags = flags,
                    .show_header = false
                };
                ui::window::scope scope(win, { 0, 0 }, win_dim);

                const mat::vec2f menu_dim = ui::metrics.dp({ 500, 300 });
                ImGui::SetCursorPos(ui::centered(menu_dim));

                {
                    ui::scoped::style sty;
                    sty.push_var(ImGuiStyleVar_ChildBorderSize, ui::metrics.dp(1));
                    ui::scoped::child child("##TEST", menu_dim);

                    static int stars = 4000;
                    ImGui::InputInt("Stars", &stars);

                    if (ImGui::Button("Start game")) {
                        sim::generate_galaxy(sim, stars);
                        m = MODE_GAME;
                    }
                    
                }
                // TEMP

                // TODO: call main menu UI function
                break;
            }
            case MODE_GAME: {
                if (!paused) { // Run sim if not paused
                    if (max_tps) {
                        while (timer::elapsed_since(fbegin) < fbudget) { sim::step(sim); }
                        last_tick = timer::now();
                    } else if (timer::elapsed_since(last_tick) > tbudget) {
                        sim::step_for(sim, (tps / fps) + 1);
                        last_tick = timer::now();
                    }
                }

                draw_ui_game(sim, map, menus);
                menus.open_all(sim);
                break;
            }
            case MODE_SANDBOX: {
                // TODO: call sandbox UI function
                break;
            }
            default: {
                m = MODE_QUIT;
                break;
            }
        }

        SDL_RenderClear(rnd);
        ui::display(rnd);
        SDL_RenderPresent(rnd);

        const timer::ns ftaken = timer::elapsed_since(fbegin);
        if (ftaken < fbudget) {
            SDL_DelayPrecise(fbudget - ftaken);
        }
    }

    return EXIT_SUCCESS;
}

// ================================================================================================
