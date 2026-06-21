#include "game.h"
#include "common/time.h"
#include "sys/in.h"

#define BENCHMARK 0

#if BENCHMARK
#include <fstream>
#endif

#include <imgui.h>

// ================================================================================================

bool game::init() {
    // Set default flags
    _flags.set(FLAG_INITIALIZED, false);
    _flags.set(FLAG_RUNNING, true);
    _flags.set(FLAG_PAUSED, true);
    _flags.set(FLAG_MAX_TPS, false);

    constexpr u64 flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS;
    _win = SDL_CreateWindow("Starwright", 1600, 900, flags);
    _rnd = SDL_CreateRenderer(_win, nullptr);

    gui::init(_win, _rnd);
    gui::add_font("fonts/IBMPlexMono-Regular.ttf");

    // Initialize simulation
    _simulation.init();

    // Make event subscriptions
    subscribe_to_router();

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
        gui::begin_frame(_win);

        static bool open = true;
        if (open) {
            gui::window_guard wguard("Test Window", &open, 10, 10, 300, 100);
            static f32 val;
            ImGui::InputFloat("Value", &val);
            if (ImGui::IsItemDeactivatedAfterEdit()) {
                gui::set_dpi(val);

                ImGuiIO& io = ImGui::GetIO();
                ImGuiStyle& style = ImGui::GetStyle();

                // Reset style to default before rescaling to avoid compounding scale on repeated calls
                static ImGuiStyle base_style;
                static bool base_style_saved = false;
                if (!base_style_saved) {
                    base_style = style;
                    base_style_saved = true;
                }

                style = base_style;
                style.ScaleAllSizes(gui::get_dpi());

                // Rescale fonts (requires rebuilding font atlas)
                io.FontGlobalScale = gui::get_dpi();
            }
        }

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

void game::subscribe_to_router() {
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
