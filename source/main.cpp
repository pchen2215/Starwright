#include <SDL3/SDL.h>
#include "galaxy/galaxy.h"
#include "motion/orbit.h"
#include "generation/galaxy_generator.h"
#include "mapobjects/map_object.h"
#include "mapobjects/system.h"
#include "mapobjects/system_object.h"
#include "gui/gui.h"
#include "gui/map_camera.h"
#include "gfx/shapes.h"
#include "utils/ellipse.h"
#include "utils/random.h"

#define CURSOR_DETECTION_DISTANCE 25.0

int main() {
    char input = ' ';
    std::cout << "Enter 'm' to launch galaxy map viewer\nEnter 'e' to launch economy simulation\n";
    while (input != 'm' && input != 'e') {
        std::cin >> input;
    }

    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return 1;
    }

    System* system = SystemGenerator().generate();
    Galaxy* galaxy = nullptr;
    if (input == 'm') {
        Galaxy* galaxy = GalaxyGenerator().generate();
    }
    std::numbers::pi;
    SDL_Window* main_window = SDL_CreateWindow("Project Guidestar", 1920, 1080, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

    // Main game loop
    SDL_Event event;
    bool quit = false;
    MapCamera camera(main_window);
    camera.set_scaling(100.0);
    Vec2 mouse_position;
    bool mouse_down = false;
    Vec2 pos_temp;
    while (!quit) {
        while (SDL_PollEvent(&event)) {
            MapObject* below_cursor = nullptr;
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    quit = true;
                    break;
                case SDL_EVENT_MOUSE_MOTION:
                    // TODO: Offload camera movement to class Camera
                    mouse_position = Vec2(event.motion.x, event.motion.y);
                    if (mouse_down) {
                        camera.cursor_shift(pos_temp, camera.get_galaxy_position(mouse_position));
                    }
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    mouse_down = true;
                    // TODO: Offload camera movement to class Camera
                    pos_temp = camera.get_galaxy_position(mouse_position);
                    break;
                case SDL_EVENT_MOUSE_BUTTON_UP:
                    mouse_down = false;
                    break;
                case SDL_EVENT_MOUSE_WHEEL:
                    // TODO: Offload camera movement to class Camera
                    if (camera.lockon() == nullptr) {
                        if (event.wheel.y > 0) {
                            camera.cursor_zoom(0.9, mouse_position);
                        } else camera.cursor_zoom(1.1, mouse_position);
                    } else {
                        if (event.wheel.y > 0) {
                            camera.zoom(0.9);
                        } else camera.zoom(1.1);
                    }
                    break;
                case SDL_EVENT_KEY_DOWN:
                    // TODO: Offload camera movement to class Camera
                    switch (event.key.key) {
                        case SDLK_W:
                            camera.set_lockon(nullptr);
                            camera.shift(Vec2(0, camera.get_galaxy_distance(-10)));
                            break;
                        case SDLK_A:
                            camera.set_lockon(nullptr);
                            camera.shift(Vec2(camera.get_galaxy_distance(-10), 0));
                            break;
                        case SDLK_S:
                            camera.set_lockon(nullptr);
                            camera.shift(Vec2(0, camera.get_galaxy_distance(10)));
                            break;
                        case SDLK_D:
                            camera.set_lockon(nullptr);
                            camera.shift(Vec2(camera.get_galaxy_distance(10), 0));
                            break;
                        case SDLK_EQUALS:
                            camera.zoom(0.9);
                            break;
                        case SDLK_MINUS:
                            camera.zoom(1.1);
                            break;
                        default:
                            break;
                    }
                    break;
                default:
                    break;
            }
        }


        SDL_SetRenderDrawColor(renderer, 5, 10, 15, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        system->update_position();
        if (input == 'm') for (System* sys : galaxy->systems()) {
            sys->update_position();
        }

        camera.update();

        gui::render_system(renderer, camera, *system);
        if (input == 'm') {
            gui::render_map(renderer, camera, *galaxy);
        }

        SDL_RenderPresent(renderer);
    }
    delete galaxy;
    delete system;

    return 0;
}
