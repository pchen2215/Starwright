#include "game.h"
#include <thread>

// TEMP INCLUDES
#include <SDL3/SDL.h>
#include "utils/spatial/bounding_box.h"
#include "system/move_system/move_node/move_node.h"
#include "render/shapes.h"
#include "generate/galaxy.h"
#include "utils/units.h"
constexpr int FPS = 60;
constexpr std::chrono::nanoseconds MIN_FRAME_TIME((int)1e+9 / FPS);

int Game::run() {
    BoundingBox bbox1({ { 200, 600 }, { 500, 200 } });
    BoundingBox bbox2({ { 0, 100 }, { 100, 0 } });
    MoveNode node;

    std::vector<ellipse> waves = generate::make_density_waves(generate::GalaxySpin::CLOCKWISE);
    std::vector<vec2> galaxy = generate::make_galaxy(5000 * units::LY_TO_AU, waves);

    SDL_Window* window = SDL_CreateWindow("Guidestar: The New Odyssey", 1900, 1000, SDL_WINDOW_BORDERLESS);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    bool exit = false;
    while (!exit) {
        auto frame_begin = std::chrono::steady_clock::now();
        auto remainder = std::chrono::nanoseconds(_frame_time);

        // Poll events
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            switch (e.type) {
                case SDL_EVENT_QUIT: exit = true; break;
                case SDL_EVENT_KEY_DOWN:
                    switch (e.key.key) {
                        case SDLK_UP: bbox2.shift(0, 5); break;
                        case SDLK_DOWN: bbox2.shift(0, -5); break;
                        case SDLK_LEFT: bbox2.shift(-5, 0); break;
                        case SDLK_RIGHT: bbox2.shift(5, 0); break;
                        default: break;
                    }
                    break;
                default: break;
            }
        }

        SDL_SetRenderDrawColor(renderer, 5, 5, 5, 255);
        SDL_RenderClear(renderer);

        if (BoundingBox::overlaps(bbox1, bbox2)) {
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        } else SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

        int h; SDL_GetWindowSizeInPixels(window, nullptr, &h); h--;
        std::array<vec2, 4> corners = { bbox1.get_corner<BoundingBox::corner::TL>(),
                                        bbox1.get_corner<BoundingBox::corner::TR>(),
                                        bbox1.get_corner<BoundingBox::corner::BR>(),
                                        bbox1.get_corner<BoundingBox::corner::BL>() };

        SDL_RenderLine(renderer, corners[0].x, h - corners[0].y, corners[1].x, h - corners[1].y);
        SDL_RenderLine(renderer, corners[1].x, h - corners[1].y, corners[2].x, h - corners[2].y);
        SDL_RenderLine(renderer, corners[2].x, h - corners[2].y, corners[3].x, h - corners[3].y);
        SDL_RenderLine(renderer, corners[3].x, h - corners[3].y, corners[0].x, h - corners[0].y);

        corners = { bbox2.get_corner<BoundingBox::corner::TL>(),
                    bbox2.get_corner<BoundingBox::corner::TR>(),
                    bbox2.get_corner<BoundingBox::corner::BR>(),
                    bbox2.get_corner<BoundingBox::corner::BL>() };

        SDL_RenderLine(renderer, corners[0].x, h - corners[0].y, corners[1].x, h - corners[1].y);
        SDL_RenderLine(renderer, corners[1].x, h - corners[1].y, corners[2].x, h - corners[2].y);
        SDL_RenderLine(renderer, corners[2].x, h - corners[2].y, corners[3].x, h - corners[3].y);
        SDL_RenderLine(renderer, corners[3].x, h - corners[3].y, corners[0].x, h - corners[0].y);

        for (int i = 0; i < 24 * 60 / 10; i++) { node.process(); }
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        constexpr double SCALING = 250;
        vec2 star = node[0].position * SCALING + vec2{ 600, 600 };
        vec2 planet = node[3].position * SCALING + vec2{ 600, 600 };
        vec2 moon = node[9].position * SCALING + vec2{ 600, 600 };
        star.y = h - star.y;
        planet.y = h - planet.y;
        moon.y = h - moon.y;
        gfx::render_circle_fill(renderer, star, 5);
        gfx::render_circle_fill(renderer, planet, 5);
        gfx::render_circle_fill(renderer, moon, 5);

        constexpr double GAL_SCALING = 0.000002;
        for (const vec2& pt: galaxy) { gfx::render_circle_fill(renderer, (pt * GAL_SCALING) + vec2(1900 / 2, 1000 / 2), 2); }

        // Finalize rendering
        SDL_RenderPresent(renderer);

        // Stabilize framerate
        remainder -= (std::chrono::steady_clock::now() - frame_begin);
        if (remainder.count() > 0) { std::this_thread::sleep_for(remainder); }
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
