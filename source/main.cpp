#include <SDL3/SDL.h>
#include "galaxy/galaxy.h"
#include "generation/galaxy_generator.h"
#include "mapobjects/map_object.h"
#include "mapobjects/system.h"
#include "mapobjects/system_object.h"
#include "gui/map_camera.h"
#include "gfx/shapes.h"
#include "utils/ellipse.h"
#include "utils/random.h"

int main() {
    Galaxy* galaxy = GalaxyGenerator().generate();
    System* system = SystemGenerator().generate();

    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Window* main_window = SDL_CreateWindow("Hello World!", 1920, 1080, SDL_WINDOW_RESIZABLE);
        SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

        // Main game loop
        SDL_Event event;
        bool quit = false;
        MapCamera camera(main_window);
        Vec2 mouse_position;
        while (!quit) {
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                    case SDL_EVENT_QUIT:
                        quit = true;
                        break;
                    case SDL_EVENT_MOUSE_MOTION:
                        mouse_position = Vec2(event.motion.x, event.motion.y);
                        break;
                    case SDL_EVENT_MOUSE_WHEEL:
                        // TODO: Offload camera movement to class Camera
                        if (event.wheel.y > 0) {
                            camera.zoom(1.1);
                        } else camera.zoom(0.9);
                        break;
                    case SDL_EVENT_KEY_DOWN:
                        // TODO: Offload camera movement to class Camera
                        switch (event.key.key) {
                            case SDLK_W:
                                camera.move_y(-10);
                                break;
                            case SDLK_A:
                                camera.move_x(-10);
                                break;
                            case SDLK_S:
                                camera.move_y(10);
                                break;
                            case SDLK_D:
                                camera.move_x(10);
                                break;
                            default:
                                break;
                        }
                        break;
                    default:
                        break;
                }
            }
            camera.update();

            SDL_SetRenderDrawColor(renderer, 4, 8, 12, 255);
            SDL_RenderClear(renderer);

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

            system->update_position();

            for (SystemObject* obj : system->get_objects()) {
                if (camera.in_view(obj->position())) {
                    gfx::render_circle_fill(renderer, camera.get_screen_position(obj->position()), 2);
                }
            }

            if (galaxy != nullptr) for (System* sys : galaxy->systems()) {
                if (camera.in_view(sys->position())) {
                    gfx::render_circle_fill(renderer, camera.get_screen_position(sys->position()), 2);
                }
            }

            SDL_RenderPresent(renderer);
        }
    }
    delete galaxy;
    delete system;
}
