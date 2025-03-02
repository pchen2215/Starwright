#include <SDL3/SDL.h>
#include "galaxy/galaxy.h"
#include "generation/galaxy_generator.h"
#include "mapobjects/system.h"
#include "gfx/shapes.h"
#include "utils/ellipse.h"
#include "utils/random.h"

#include <chrono>

int main() {
    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Window* main_window = SDL_CreateWindow("Hello World!", 1920, 1080, SDL_WINDOW_RESIZABLE);
        SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

        //std::vector<Ellipse> dw = generate_density_waves();
        //std::vector<Vec2> systems = generate_galaxy(dw);
        Galaxy* galaxy = GalaxyGenerator().generate();

        System* system = SystemGenerator().generate();

        #define DEFAULT_ZOOM 0.2

        // Main game loop
        SDL_Event event;
        bool quit = false;
        long double zoom = 1.0f;
        Vec2 mouse_click_pos(-10.0L, -10.0L);
        Vec2 mouse_current_pos(-10.0L, -10.0L);
        float radius = 100.0f;
        int camera_offset_x = 0;
        int camera_offset_y = 0;
        while (!quit) {
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                    case SDL_EVENT_QUIT:
                        quit = true;
                        break;
                    case SDL_EVENT_MOUSE_WHEEL:
                        if (event.wheel.y > 0) {
                            zoom *= 0.95L;
                        } else zoom *= 1.05L;
                        zoom = std::clamp(zoom, 0.5L, (long double)DBL_MAX);
                        break;
                    case SDL_EVENT_MOUSE_BUTTON_DOWN:
                        std::cout << mouse_click_pos.distance_to(Vec2(event.motion.x, event.motion.y)) * (1.0 / DEFAULT_ZOOM) * (1.0 / zoom) << "\n";
                        mouse_click_pos.x = event.motion.x;
                        mouse_click_pos.y = event.motion.y;
                        break;
                    case SDL_EVENT_MOUSE_MOTION:
                        mouse_current_pos.x = event.motion.x;
                        mouse_current_pos.y = event.motion.y;
                        break;
                    case SDL_EVENT_KEY_DOWN:
                        switch (event.key.key) {
                            case SDLK_EQUALS:
                                radius += 10.0f;
                                break;
                            case SDLK_MINUS:
                                radius -= 10.0f;
                                radius = std::max(radius, 0.0f);
                                break;
                            case SDLK_W:
                                camera_offset_y += 10;
                                break;
                            case SDLK_A:
                                camera_offset_x += 10;
                                break;
                            case SDLK_S:
                                camera_offset_y -= 10;
                                break;
                            case SDLK_D:
                                camera_offset_x -= 10;
                                break;
                            default:
                                break;
                        }
                        break;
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

            system->update_position();
            for (const Vec2& obj : system->get_positions()) {
                gfx::render_circle_fill(renderer, center.first + zoom * obj.x * DEFAULT_ZOOM + camera_offset_x, center.second + zoom * obj.y * DEFAULT_ZOOM + camera_offset_y, 2);
            }

            if (galaxy != nullptr) for (System* sys : galaxy->systems()) {
                gfx::render_circle_fill(renderer, center.first + zoom * sys->position().x * DEFAULT_ZOOM + camera_offset_x, center.second + zoom * sys->position().y * DEFAULT_ZOOM + camera_offset_y, 2);
            } //else for (Vec2 sys : systems) {
               // gfx::render_circle_fill(renderer, center.first + zoom * sys.x * DEFAULT_ZOOM, center.second + zoom * sys.y * DEFAULT_ZOOM, 1);
            //}

            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

            /*
            for (Ellipse e : waves) {
                e.center += Vec2(center.first, center.second);
                e.semi_major *= zoom;
                e.semi_minor *= zoom;
                gfx::render_ellipse(renderer, e);
            }
            */

            gfx::render_circle_fill(renderer, mouse_click_pos.x, mouse_click_pos.y, 2);
            SDL_RenderLine(renderer, mouse_click_pos.x, mouse_click_pos.y, mouse_current_pos.x, mouse_current_pos.y);
            SDL_RenderPresent(renderer);
        }
    }
}
