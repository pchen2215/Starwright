#include "game.h"
#include "utils/random.h"
#include <chrono>
#include <thread>

Game::Game():
    _database(), _simulation(_database), _window_h(DEFAULT_WINDOW_WIDTH),
    _window_v(DEFAULT_WINDOW_HEIGHT) {
    // Set frame rate and simulation speed to default
    set_frame_rate(DEFAULT_FRAME_RATE);
    set_simulation_speed(DEFAULT_SIMULATION_SPEED);

    // Set ambient star layer intensity
    _ambient_star_intensity[0] = 30;
    for (int i = 1; i < AMBIENT_STAR_LAYERS; i++) {
        _ambient_star_intensity[i] = _ambient_star_intensity[i - 1] + 25;
    }
}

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

    // Create window
    _game_window = SDL_CreateWindow("Guidestar: The New Odyssey", 1920, 1080,
                                    SDL_WINDOW_BORDERLESS);
    _renderer = SDL_CreateRenderer(_game_window, nullptr);
    update_window_dimensions();

    // Generate ambient stars
    generate_ambient_stars();

    // REVISIT: this is for the dummy simulation
    _simulation.initialize();
    set_frame_rate(40);
    set_simulation_speed(60 * 24);

    return true;
}

/// REVISIT: everything below this point is just the dummy simulation of the
/// earth + jupiter system. Of course, a lot of code can be kept, such as the
/// framerate stabilization. However everything needs to be reorganized.

int Game::run() {
    SDL_Event event;
    bool run = true;
    while (run) {
        // Mark frame begin time
        auto frame_begin = std::chrono::steady_clock::now();

        // Process user input
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT: run = false; break;
            case SDL_EVENT_KEY_DOWN:
                switch (event.key.key) {
                case SDLK_SPACE:
                    _metaflags[Metaflag::SIMULATION_PAUSED].flip();
                    break;
                default: break;
                }
                break;
            default: break;
            }
        }

        // Run simulation if not paused
        if (!_metaflags[Metaflag::SIMULATION_PAUSED]) {
            for (int step = 0; step < _steps_per_frame; step++) {
                _simulation.step();
                // Autopause after 365 days
                if (_simulation.time().minutes_since_epoch() == 60 * 24 * 30) {
                    _metaflags.set(Metaflag::SIMULATION_PAUSED);
                    break;
                }
            }
        }

        // Maintain minimum frame rate if possible
        auto frame_time_actual = std::chrono::steady_clock::now() - frame_begin;
        auto frame_time_diff
            = std::chrono::nanoseconds(_frame_time) - frame_time_actual;
        bool slow = false; // check if the simulation rate is too fast
        if (frame_time_diff.count() > 0) {
            std::this_thread::sleep_for(frame_time_diff);
        } else slow = true;

        // Render background
        SDL_SetRenderDrawColor(_renderer, 5, 5, 5, 255);
        SDL_RenderClear(_renderer);
        render_ambient_stars();

        // Render entities
        SDL_SetRenderDrawColor(_renderer, 255, 255, 255, 255);
        _simulation.render(_renderer);

        // if the simulation rate is too fast then display a red dot in corner
        if (slow) {
            SDL_SetRenderDrawColor(_renderer, 255, 0, 0, 255);
            gfx::render_circle_fill(_renderer, 10, 10, 5);
        }

        // Finish rendering
        SDL_RenderPresent(_renderer);
    }

    return 0;
}

void Game::set_frame_rate(int frame_rate) {
    _frame_rate = frame_rate;
    _frame_time = 1000000000 / _frame_rate;
    // Recalculate steps per frame
    set_simulation_speed(_simulation_speed);
}

void Game::set_simulation_speed(int simulation_speed) {
    _simulation_speed = simulation_speed;
    _steps_per_frame = _simulation_speed / _frame_rate;
}

void Game::update_window_dimensions() {
    SDL_GetWindowSizeInPixels(_game_window, &_window_h, &_window_v);
}

void Game::generate_ambient_stars() {
    _ambient_stars.clear();
    for (int i = 0; i < AMBIENT_STAR_LAYERS; i++) {
        _ambient_stars.push_back(std::vector<vec2>());
        for (int j = 0; j < MAX_AMBIENT_STARS / AMBIENT_STAR_LAYERS; j++) {
            _ambient_stars.back().emplace_back(randf() * _window_h,
                                               randf() * _window_v);
        }
    }
}

void Game::render_ambient_stars() {
    for (int i = 0; i < _ambient_stars.size(); i++) {
        uint8_t intensity = _ambient_star_intensity[i];
        SDL_SetRenderDrawColor(_renderer, intensity, intensity, intensity, 255);
        for (const vec2& star: _ambient_stars[i]) {
            gfx::render_circle_fill(_renderer, star, 1);
        }
    }
}
