#include "game.h"
#include <SDL3/SDL.h>
#include <chrono>
#include <thread>

Game::Game():
    _database(), _simulation(_database), _null_database(true), _null_simulation(true),
    _frame_rate(0), _frame_time(0), _simulation_rate(0), _steps_per_frame(0), _paused(true) { }

bool Game::initialize() {

    /// TODO: implement
    /// 
    /// This function does not do anything right now.
    /// What it should do is load in game settings from a file.
    /// The file or filepath should probably be taken in as an argument.
    /// The filepath for settings should be absolute.
    /// The settings should be an editable .txt file so the user can
    /// change settings to fix stuff if the app is ever crashing before
    /// reaching the point where you can change settings from within the app.

    return true;
}

/// REVISIT: everything below this point is just the dummy simulation of the earth + jupiter system.
/// Of course, a lot of code can be kept, such as the framerate stabilization.
/// However everything needs to be reorganized.

int Game::run() {
    // REVISIT: this is for the dummy simulation
    _simulation.initialize();

    SDL_Window* main_window = SDL_CreateWindow("Project Guidestar", 1920 * 0.75, 1080 * 0.75, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

    set_frame_simulation_rate(40, 60 * 24);

    SDL_Event event;
    bool run = true;
    while (run) {
        /* Mark frame begin time */
        auto frame_begin = std::chrono::steady_clock::now();

        /* Process user input */
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                /* Quit app */
                case SDL_EVENT_QUIT:
                    run = false;
                    break;
                /* Key pressed */
                case SDL_EVENT_KEY_DOWN:
                    switch (event.key.key) {
                        /* Space key */
                        case SDLK_SPACE:
                            _paused = !_paused;
                            break;
                        /* Unmapped key */
                        default:
                            break;
                    }
                    break;
                /* Ignore other event types */
                default:
                    break;
            }
        }

        /* Run simulation if not paused */
        if (!_paused) for (int step = 0; step < _steps_per_frame; step++) {
            _simulation.step();
        }

        /* Maintain frame rate if possible */
        auto frame_time_actual = std::chrono::steady_clock::now() - frame_begin;
        auto frame_time_diff = _frame_time - frame_time_actual;
        bool slow = false; // check if the simulation rate is too fast
        if (frame_time_diff.count() > 0) {
            std::this_thread::sleep_for(frame_time_diff);
        } else slow = true;

        /* Display GUI */
        SDL_SetRenderDrawColor(renderer, 5, 10, 15, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        _simulation.render(renderer);

        // if the simulation rate is too fast then display a red dot in corner
        if (slow) {
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            gfx::render_circle_fill(renderer, 0, 0, 5);
        }

        SDL_RenderPresent(renderer);
    }

    return 0;
}

void Game::set_frame_simulation_rate(int frame_rate, int simulation_rate) {
    _frame_rate = frame_rate;
    _simulation_rate = simulation_rate;
    _frame_time = std::chrono::nanoseconds(1000000000 / _frame_rate);
    _steps_per_frame = _simulation_rate / _frame_rate;
}
