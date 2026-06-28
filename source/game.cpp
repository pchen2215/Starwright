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

    SDL_MaximizeWindow(_win); // TEMP

    // Initialize simulation
    _simulation.init();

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
        std::chrono::nanoseconds frame_time(1000000000 / _fps);
        std::chrono::nanoseconds tick_time(1000000000 / _tps);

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
                    _simulation.run();
                }
                last_tick = std::chrono::steady_clock::now();
            // General case
            } else if (ns_since(last_tick) > tick_time) {
                u32 ticks = std::ceil((f64)_tps / _fps);
                for (u32 tick = 0; tick < ticks; tick++) {
                    _simulation.run();
                }
                last_tick = std::chrono::steady_clock::now();
            }
        }

        // Rendering
        SDL_RenderClear(_rnd);
        gui::draw_map(_simulation, &_mapcam);

        // TEMP - dev panel
        {
            gui::scoped::window win("Dev Panel", nullptr, mat::vec2f(10, 10));

            static int stars = 4000;
            ImGui::InputInt("Stars", &stars);

            ImGui::SameLine();
            if (ImGui::Button("Generate galaxy")) {
                _simulation.generate_galaxy(stars);
            }

            if (ImGui::Button("Maximize")) {
                SDL_MaximizeWindow(_win);
            }

            ImGui::SameLine();
            if (ImGui::Button("Restore")) {
                SDL_RestoreWindow(_win);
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

            static bool max = get_flag(flag::FLAG_MAX_TPS);
            ImGui::Checkbox("max speed", &max);
            set_flag(flag::FLAG_MAX_TPS, max);

        }
        // TEMP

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
