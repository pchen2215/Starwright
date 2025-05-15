#include "database/database.h"
#include "simulation/simulation.h"

#include <chrono>
#include <thread>

int main() {
    Database db;
    db.initialize();
    Simulation sim(db);
    sim.initialize();

    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return 1;
    }

    SDL_Window* main_window = SDL_CreateWindow("Project Guidestar", 1920 * 0.75, 1080 * 0.75, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

    int day = 0;

    SDL_Event event;
    bool run = true;
    while (run) {
        auto frame_begin = std::chrono::steady_clock::now();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                run = false;
            }
        }

        // Run simulation at 1 day per frame for 10 years
        constexpr int days_per_sec = 1;
        if (day++ < 365 * 10) {
            for (int min = 0; min < 60 * 24 * days_per_sec; min++) {
                sim.step();
            }
        }

        SDL_SetRenderDrawColor(renderer, 5, 10, 15, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        sim.render(renderer);

        SDL_RenderPresent(renderer);

        auto frame_end = std::chrono::steady_clock::now();
        auto frame_duration = frame_end - frame_begin;
    }

    return 0;
}
