#include <SDL3/SDL.h>
#include "galaxy/galaxy.h"
#include "generation/galaxy_generator.h"
#include "mapobjects/system.h"
#include "gui/shapes.h"
#include <chrono>

int main() {
    Galaxy* galaxy = GalaxyGenerator().generate();
    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Window* main_window = SDL_CreateWindow("Hello World!", 1920, 1080, SDL_WINDOW_RESIZABLE);
        SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

        // Main game loop
        SDL_Event event;
        bool quit = false;
        long double zoom = 1.0f;
        Vec2 mouse_click_pos(-10.0L, -10.0L);
        Vec2 mouse_current_pos(-10.0L, -10.0L);
        while (!quit) {
            auto start = std::chrono::high_resolution_clock::now();
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                    case SDL_EVENT_QUIT:
                        quit = true;
                        break;
                    case SDL_EVENT_MOUSE_WHEEL:
                        if (event.wheel.y > 0) {
                            zoom -= 0.05L;
                        } else zoom += 0.05L;
                        break;
                        /*
                    case SDL_EVENT_MOUSE_BUTTON_DOWN:
                        mouse_click_pos.x = event.motion.x;
                        mouse_click_pos.y = event.motion.y;
                        break;
                    case SDL_EVENT_MOUSE_MOTION:
                        mouse_current_pos.x = event.motion.x;
                        mouse_current_pos.y = event.motion.y;
                        break;
                        */
                    default:
                        break;
                }
            }
            std::pair<int, int> center;
            SDL_GetWindowSize(main_window, &center.first, &center.second);
            center.first /= 2;
            center.second /= 2;

            SDL_SetRenderDrawColor(renderer, 4, 8, 12, 255);
            SDL_RenderClear(renderer);

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            for (System* sys : galaxy->systems()) {
                SDL_RenderCircleFill(renderer, (sys->position().x * zoom * 0.015) + center.first, (sys->position().y * zoom * 0.015) + center.second, 1);
            }
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_RenderCircleFill(renderer, mouse_click_pos.x, mouse_click_pos.y, 2);
            SDL_RenderLine(renderer, mouse_click_pos.x, mouse_click_pos.y, mouse_current_pos.x, mouse_current_pos.y);
            SDL_RenderPresent(renderer);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
            std::cout << 1000.0L / duration.count() << " fps\n";
        }
    }
}
