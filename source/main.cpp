#include "database/database.h"
#include "simulation/simulation.h"

#include <windows.h>

int main() {
    Database db;
    db.initialize();
    Simulation sim(db);
    sim.initialize();

    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return 1;
    }

    SDL_Window* main_window = SDL_CreateWindow("Project Guidestar", 1920, 1080, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

    SDL_Event event;
    bool run = true;
    while (run) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                run = false;
            }
        }

        sim.step();

        SDL_SetRenderDrawColor(renderer, 5, 10, 15, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        sim.render(renderer);
        SDL_RenderPresent(renderer);

        Sleep(1);
    }

    return 0;
}
