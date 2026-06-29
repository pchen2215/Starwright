#include "game.h"
#include "common/time.h"
#include "sys/in.h"

#define BENCHMARK 0

#if BENCHMARK
#include <fstream>
#endif

// ================================================================================================

bool game::init() {
    // Set default flags
    _flags.set(FLAG_INITIALIZED, false);
    _flags.set(FLAG_RUNNING, true);
    _flags.set(FLAG_PAUSED, true);
    _flags.set(FLAG_MAX_TPS, false);

    constexpr u64 flags = SDL_WINDOW_RESIZABLE
                          | SDL_WINDOW_BORDERLESS
                          | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    _win = SDL_CreateWindow("Starwright", 1600, 900, flags);
    _rnd = SDL_CreateRenderer(_win, nullptr);

    gui::init(_win, _rnd);
    gui::set_theme();
    gui::set_font("fonts/IBMPlexMono-Regular.ttf");
    gui::set_dpi(SDL_GetWindowDisplayScale(_win));

    // Make event subscriptions
    sub_all();

    // Mark game as initialized
    _flags.set(FLAG_INITIALIZED, true);
    return true;
}

// ================================================================================================

void game::run() {
    assert(_flags[FLAG_INITIALIZED]);

    #if BENCHMARK
    _flags.set(FLAG_PAUSED, false);
    _flags.set(FLAG_MAX_TPS, true);
    _simulation.generate_galaxy();
    auto benchmark_start = std::chrono::steady_clock::now();
    #endif

    // Begin game loop
    auto last_tick = std::chrono::steady_clock::now();
    while (_flags[FLAG_RUNNING]) {
        gui::begin_frame(_win);

        // Initialize variables for FPS/TPS management
        auto frame_begin = std::chrono::steady_clock::now();
        std::chrono::nanoseconds frame_time(1'000'000'000 / _fps);
        std::chrono::nanoseconds tick_time(1'000'000'000 / _tps);

        { // Handle events
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                sys::in::update_state(e);
                gui::handle_event(e);
                _event_bus.pub(e);
            }
        }
        if (!_flags[FLAG_RUNNING]) { break; }

        // Run simulation
        if (!_flags[FLAG_PAUSED]) {
            // Max speed case
            if (_flags[FLAG_MAX_TPS]) {
                while (ns_since(frame_begin) < frame_time) {
                    // _simulation.run();
                }
                last_tick = std::chrono::steady_clock::now();
            // General case
            } else if (ns_since(last_tick) > tick_time) {
                u32 ticks = std::ceil((f64)_tps / _fps);
                for (u32 tick = 0; tick < ticks; tick++) {
                    // _simulation.run();
                }
                last_tick = std::chrono::steady_clock::now();
            }
        }

        {
            // TEMP - dev panel
            gui::scoped::window win("Dev Panel", nullptr, { 10, 10 });

            static int stars = 4000;
            ImGui::InputInt("Stars", &stars);

            ImGui::SameLine();
            if (ImGui::Button("Generate galaxy")) {
                // _simulation.generate_galaxy(stars);
            }

            static bool fullscreen = false;
            if (ImGui::Button("Maximize")) {
                SDL_SetWindowFullscreen(_win, true);
                fullscreen = true;
            }

            ImGui::SameLine();
            if (ImGui::Button("Restore")) {
                SDL_SetWindowFullscreen(_win, false);
                fullscreen = false;
            }

            static bool demo = false;
            ImGui::SameLine();
            if (ImGui::Button("Demo")) { demo = true; }
            if (demo) { ImGui::ShowDemoWindow(); }

            static bool paused = get_flag(flag::FLAG_PAUSED);
            ImGui::Checkbox("pause", &paused);
            set_flag(flag::FLAG_PAUSED, paused);

            static int tps;
            ImGui::InputInt("tps", &tps);
            if (ImGui::IsItemDeactivatedAfterEdit()) {
                set_tps(tps);
            }

            /*
            ImGui::Text("Current tick: %d", _simulation._tick);

            static auto checkpt = std::chrono::steady_clock::now();
            static u64 prev = _simulation._tick;
            static u64 curr = _simulation._tick;
            if ((std::chrono::steady_clock::now() - checkpt).count() > 1'000'000'000) {
                prev = curr;
                curr = _simulation._tick;
                checkpt = std::chrono::steady_clock::now();
            }
            ImGui::SameLine();
            ImGui::Text("(%d/s)", curr - prev);
            */

            static bool max = get_flag(flag::FLAG_MAX_TPS);
            ImGui::Checkbox("max speed", &max);
            set_flag(flag::FLAG_MAX_TPS, max);

            // TEMP
        }

        // Draw UI layout
        {
            const f32 dpi = gui::get_dpi();

            const f32 TOP_BAR_H = 120; // *dpi;
            const f32 LEFT_BAR_W = 250; // *dpi;
            const f32 RIGHT_BAR_W = 350; // *dpi;
            const f32 BOT_BAR_H = 60; // *dpi;

            gui::scoped::style sty_root;
            sty_root.push_var(ImGuiStyleVar_WindowBorderSize, 0);
            sty_root.push_var(ImGuiStyleVar_ChildBorderSize, 1 * dpi);

            sty_root.push_var(ImGuiStyleVar_WindowPadding, 3 * dpi, 3 * dpi);
            sty_root.push_var(ImGuiStyleVar_ItemSpacing, 3 * dpi, 3 * dpi);

            ImGui::SetNextWindowPos({ 0, 0 });
            auto [wx, wy] = ImGui::GetMainViewport()->WorkSize;
            wx /= dpi;
            wy /= dpi;

            const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration
                                           | ImGuiWindowFlags_NoMove
                                           | ImGuiWindowFlags_NoBringToFrontOnFocus;
            gui::scoped::window base("BASE", nullptr, { 0, 0 }, { wx, wy }, flags);

            // Top bar
            wx = ImGui::GetContentRegionAvail().x / dpi;
            {
                gui::scoped::style sty;

                static bool hovered = false;
                if (hovered) { sty.push_color(ImGuiCol_ChildBg, 100, 0, 0, 255); }

                gui::scoped::child top("BASE_TOP", { wx, TOP_BAR_H });
                ImGui::Text("w = %f", ImGui::GetWindowSize().x);
                ImGui::Text("h = %f", ImGui::GetWindowSize().y);

                hovered = ImGui::IsWindowHovered();
            }

            // Middle layout
            wy = ImGui::GetContentRegionAvail().y / dpi;
            {
                gui::scoped::style sty;

                sty.push_var(ImGuiStyleVar_ChildBorderSize, 0);
                sty.push_var(ImGuiStyleVar_ItemSpacing, 0, 0);
                gui::scoped::child mid("BASE_MID", { wx, wy - BOT_BAR_H });

                // Left bar
                const f32 availy = ImGui::GetContentRegionAvail().y / dpi;
                {
                    gui::scoped::child left("BASE_LEFT", { LEFT_BAR_W, availy });
                    sty.pop_all();

                    // Minimap
                    const f32 availx = ImGui::GetContentRegionAvail().x / dpi;
                    {
                        gui::scoped::style sty;

                        static bool hovered = false;
                        if (hovered) { sty.push_color(ImGuiCol_ChildBg, 100, 0, 0, 255); }

                        gui::scoped::child minimap("BASE_MINIMAP", { availx, availx });
                        ImGui::Text("w = %f", ImGui::GetWindowSize().x);
                        ImGui::Text("h = %f", ImGui::GetWindowSize().y);
                        hovered = ImGui::IsWindowHovered();
                    }

                    // Feed
                    const f32 availy = ImGui::GetContentRegionAvail().y / dpi;
                    {
                        gui::scoped::style sty;

                        static bool hovered = false;
                        if (hovered) { sty.push_color(ImGuiCol_ChildBg, 100, 0, 0, 255); }

                        gui::scoped::child minimap("BASE_FEED", { availx, availy });
                        ImGui::Text("w = %f", ImGui::GetWindowSize().x);
                        ImGui::Text("h = %f", ImGui::GetWindowSize().y);
                        hovered = ImGui::IsWindowHovered();
                    }

                }

                // Map
                ImGui::SameLine();
                f32 availx = ImGui::GetContentRegionAvail().x / dpi;
                {
                    gui::scoped::child minimap("BASE_MAP", { availx - RIGHT_BAR_W, availy });

                    const auto [w, h] = ImGui::GetWindowContentRegionMax();
                    // gui::draw_map(_simulation, _mapcam, { w, h });

                    ImGui::Text("w = %f", ImGui::GetWindowSize().x);
                    ImGui::Text("h = %f", ImGui::GetWindowSize().y);
                }


                // Navigation menu
                ImGui::SameLine();
                availx = ImGui::GetContentRegionAvail().x / dpi;
                {
                    gui::scoped::style sty;

                    static bool hovered = false;
                    if (hovered) { sty.push_color(ImGuiCol_ChildBg, 100, 0, 0, 255); }

                    gui::scoped::child nav("BASE_NAV", { availx, availy });
                    ImGui::Text("w = %f", ImGui::GetWindowSize().x);
                    ImGui::Text("h = %f", ImGui::GetWindowSize().y);
                    hovered = ImGui::IsWindowHovered();
                }
            }

            // Bottom bar
            wy = ImGui::GetContentRegionAvail().y / dpi;
            {
                gui::scoped::style sty;

                static bool hovered = false;
                if (hovered) { sty.push_color(ImGuiCol_ChildBg, 100, 0, 0, 255); }

                gui::scoped::child bot("BASE_BOT", { wx, wy });
                ImGui::Text("w = %f", ImGui::GetWindowSize().x);
                ImGui::Text("h = %f", ImGui::GetWindowSize().y);

                hovered = ImGui::IsWindowHovered();
            }
        }

        // Rendering
        SDL_RenderClear(_rnd);
        gui::display(_rnd);
        SDL_RenderPresent(_rnd);

        #if BENCHMARK
        if (_simulation._tick - (MINUTES_IN_YEAR * 3713) >= MINUTES_IN_MONTH[1]) {
            auto elapsed = std::chrono::steady_clock::now() - benchmark_start;
            std::ofstream log("log.txt", std::ios::app);
            log << elapsed.count() << " ns / " << (f64)elapsed.count() / 1'000'000'000 << " s\n";
            _flags.set(FLAG_RUNNING, false);
        }
        #endif

        // Stabilize FPS
        auto frame_time_actual = ns_since(frame_begin);
        if (frame_time_actual < frame_time) {
            SDL_DelayPrecise((frame_time - frame_time_actual).count());
        }
    }

    // Exit game
    gui::deinit();
    SDL_DestroyRenderer(_rnd);
    SDL_DestroyWindow(_win);
}

// ================================================================================================

void game::sub_all() {
    // Make GUI subscriptions
    // _gui.subscribe_to_router(_evt_router);

    // Quit event
    _event_bus.sub(SDL_EVENT_QUIT, [&]() {
        set_flag(FLAG_RUNNING, false);
    });

    // Pause event
    _event_bus.sub(SDL_EVENT_KEY_DOWN, [&](const SDL_Event& e) {
        if (e.key.scancode == SDL_SCANCODE_SPACE) {
            flip_flag(FLAG_PAUSED);
        }
    });
}

// ================================================================================================
