#include "app.h"
#include "gui/gui.h"
#include "simulation/core.h"
#include "sys/in.h"
#include "sys/event.h"
#include <chrono>

// TODO find a place to put all these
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

    gui::init(win, rnd);
    gui::set_theme(); // TODO: read from file
    gui::set_font("fonts/IBMPlexMono-Regular.ttf"); // TODO: move to theme loading
    gui::set_dpi(SDL_GetWindowDisplayScale(win));

    return true;
}

void app::deinit() {
    gui::deinit();
    SDL_DestroyRenderer(rnd);
    SDL_DestroyWindow(win);

    win = nullptr;
    rnd = nullptr;
}

// ================================================================================================

// TEMP
#include "common/time.h"
#include "gui/map.h"

static void draw_ui_game(const sim::state& st, gui::camera& cam) {
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration
                                   | ImGuiWindowFlags_NoMove
                                   | ImGuiWindowFlags_NoBringToFrontOnFocus;
    const auto [x, y] = ImGui::GetMainViewport()->WorkSize;
    gui::scoped::window win("BASE", nullptr, { 0, 0 }, { x, y }, flags);
    gui::draw_map(st, cam, { x, y });
}
// TEMP

int app::run() {

    // TEMP - probably bundle this in struct
    sim::state sim;
    gui::camera cam;
    // TEMP

    auto last_tick = std::chrono::steady_clock::now(); // time of last simulation tick

    mode m = MODE_MAIN_MENU;
    evtbus.sub(SDL_EVENT_QUIT, [&m]() { m = MODE_QUIT; }); // TODO find way to sub to bus during init

    while (m != MODE_QUIT) {
        gui::begin_frame(win);

        const auto frame_begin = std::chrono::steady_clock::now();
        const std::chrono::nanoseconds fbudget(1'000'000'000 / fps); // # of ns this frame should use
        const std::chrono::nanoseconds tbudget(1'000'000'000 / tps);

        {
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                sys::in::update_state(e);
                gui::handle_event(e);
                evtbus.pub(e);
            }
        }

        // TEMP - dev panel
        {
            gui::scoped::window win("Dev Panel", nullptr, { 10, 10 });

            static int stars = 4000;
            ImGui::InputInt("Stars", &stars);

            ImGui::SameLine();
            if (ImGui::Button("Generate galaxy")) {
                sim::generate_galaxy(sim, stars);
                m = MODE_GAME;
            }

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
                tps = tps_loc;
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
        }
        // TEMP

        switch (m) {
            case MODE_MAIN_MENU: {

                // TEMP
                const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration
                                               | ImGuiWindowFlags_NoMove
                                               | ImGuiWindowFlags_NoBringToFrontOnFocus;
                auto [wx, wy] = ImGui::GetMainViewport()->WorkSize;
                wx /= gui::get_dpi(); wy /= gui::get_dpi();
                gui::scoped::window base("BASE", nullptr, { 0, 0 }, { wx, wy }, flags);

                mat::vec2f child_dim = { 1000, 700 };
                wx = ImGui::GetContentRegionAvail().x;
                wy = ImGui::GetContentRegionAvail().y;
                wx = (wx - child_dim.x * gui::get_dpi()) * 0.5;
                wy = (wy - child_dim.y * gui::get_dpi()) * 0.5;
                ImGui::SetCursorPos({ wx, wy });

                {
                    gui::scoped::style sty;
                    sty.push_var(ImGuiStyleVar_ChildBorderSize, 1 * gui::get_dpi());
                    gui::scoped::child child("##TEST", child_dim);
                }
                // TEMP

                // TODO: call main menu UI function
                break;
            }
            case MODE_GAME: {
                if (!paused) { // Run sim if not paused
                    if (max_tps) {
                        while (ns_since(frame_begin) < fbudget) { sim::step(sim); }
                        last_tick = std::chrono::steady_clock::now();
                    } else if (ns_since(last_tick) > tbudget) {
                        sim::step_for(sim, (tps / fps) + 1);
                        last_tick = std::chrono::steady_clock::now();
                    }
                }

                draw_ui_game(sim, cam);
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
        gui::display(rnd);
        SDL_RenderPresent(rnd);

        const auto ns_taken = std::chrono::steady_clock::now() - frame_begin;
        if (ns_taken < fbudget) {
            SDL_DelayPrecise((fbudget - ns_taken).count());
        }
    }

    return EXIT_SUCCESS;
}

// ================================================================================================
