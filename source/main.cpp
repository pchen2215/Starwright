#include <SDL3/SDL.h>
#include "galaxy/galaxy.h"
#include "motion/orbit.h"
#include "generation/galaxy_generator.h"
#include "mapobjects/map_object.h"
#include "mapobjects/system.h"
#include "mapobjects/system_object.h"
#include "gui/map_camera.h"
#include "gfx/shapes.h"
#include "utils/ellipse.h"
#include "utils/random.h"

#define CURSOR_DETECTION_DISTANCE 25.0

int main() {
    Galaxy* galaxy = nullptr;// GalaxyGenerator().generate();
    System* system = SystemGenerator().generate();

    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Window* main_window = SDL_CreateWindow("Hello World!", 1920, 1080, SDL_WINDOW_RESIZABLE);
        SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

        // Main game loop
        SDL_Event event;
        bool quit = false;
        MapCamera camera(main_window);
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
                        for (SystemObject* obj : system->get_objects()) {
                            if (mouse_position.distance_to(camera.get_screen_position(obj->position())) <= CURSOR_DETECTION_DISTANCE) {
                                below_cursor = obj;
                            }
                        }
                        // TODO: Offload camera movement to class Camera
                        camera.set_lockon(below_cursor);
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
                                camera.shift(Vec2(0, -10) * camera.scaling());
                                break;
                            case SDLK_A:
                                camera.set_lockon(nullptr);
                                camera.shift(Vec2(-10, 0) * camera.scaling());
                                break;
                            case SDLK_S:
                                camera.set_lockon(nullptr);
                                camera.shift(Vec2(0, 10) * camera.scaling());
                                break;
                            case SDLK_D:
                                camera.set_lockon(nullptr);
                                camera.shift(Vec2(10, 0) * camera.scaling());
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

            camera.update();

            for (SystemObject* obj : system->get_objects()) {
                if (camera.in_view(obj->position())) {
                    const System* sys = obj->system();
                    if (sys->trajectory() != nullptr) {
                        SDL_SetRenderDrawColor(renderer, 25, 50, 75, 255);
                        gfx::render_circle_outline(renderer, camera.get_screen_position(dynamic_cast<Orbit*>(sys->trajectory())->parent()->barycenter()),
                                                   dynamic_cast<Orbit*>(sys->trajectory())->distance() / camera.scaling());
                        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                    }
                    gfx::render_circle_fill(renderer, camera.get_screen_position(obj->position()), 2);

                    if (mouse_position.distance_to(camera.get_screen_position(obj->position())) <= CURSOR_DETECTION_DISTANCE) {
                        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                        gfx::render_circle_outline(renderer, camera.get_screen_position(obj->position()), CURSOR_DETECTION_DISTANCE);
                        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                    }
                }
            }

            if (galaxy != nullptr) for (System* sys : galaxy->systems()) {
                if (camera.in_view(sys->position())) {
                    gfx::render_circle_fill(renderer, camera.get_screen_position(sys->position()), 1);
                }
            }

            SDL_RenderPresent(renderer);
        }
    }
    delete galaxy;
    delete system;
}
