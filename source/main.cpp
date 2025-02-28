#include <SDL3/SDL.h>
#include "galaxy/galaxy.h"
#include "generation/galaxy_generator.h"
#include "mapobjects/system.h"
#include "gfx/shapes.h"
#include "utils/ellipse.h"
#include "utils/random.h"
#include <chrono>

std::vector<Ellipse> generate_density_waves() {
    std::vector<Ellipse> waves;
    int num_waves = 200;
    long double per_wave_rotation = 0.1;
    float per_wave_expansion = 1.025f;
    waves.emplace_back(Ellipse(Vec2(), 5, 4, std::numbers::pi / 2));
    for (int i = 1; i < num_waves; i++) {
        Ellipse new_wave = waves.back();
        new_wave.angle = i * per_wave_rotation;
        new_wave.semi_major *= per_wave_expansion;
        new_wave.semi_minor *= per_wave_expansion;
        waves.push_back(new_wave);
        if (i < num_waves * 0.985) {
            new_wave.angle += std::numbers::pi / 2;
            waves.push_back(new_wave);
        }
    }

    for (Ellipse& wave : waves) {
        wave.angle = -wave.angle;
    }
    return waves;
}

bool sort_ellipse(const Ellipse& a, const Ellipse& b) {
    return a.semi_major < b.semi_major;
}

#define RANDOM_OFFSET 25.0
std::vector<Vec2> generate_galaxy(std::vector<Ellipse>& density_waves) {
    std::sort(density_waves.begin(), density_waves.end(), sort_ellipse);
    std::vector<Vec2> systems;
    for (const Ellipse& wave : density_waves) {
        for (int i = 0; i < wave.semi_minor / 3; i++) {
            Vec2 new_system;
            long double angle = randf() * 2 * std::numbers::pi;
            new_system.x = wave.semi_major * cosl(angle);
            new_system.y = wave.semi_minor * sinl(angle);

            new_system = { new_system.x * cos(wave.angle) - new_system.y * sin(wave.angle), new_system.x * sin(wave.angle) + new_system.y * cos(wave.angle) };
            systems.push_back(new_system);
        }
    }

    long double max_dist = 0;
    for (Vec2 sys : systems) {
        if (sys.distance_to(Vec2()) > max_dist) {
            max_dist = sys.distance_to(Vec2());
        }
    }

    // Prune systems outside of spiral arms
    #define NEIGHBOR_DISTANCE 7.5
    for (size_t i = 0; i < systems.size(); i++) {
        // Find number of neighboring systems
        bool has_neighbor = false;
        for (const Vec2& sys : systems) {
            if (systems[i].distance_to(sys) < NEIGHBOR_DISTANCE && systems[i] != sys) {
                has_neighbor = true;
                break;
            }
        }

        if (!has_neighbor) {
            systems.erase(systems.begin() + i);
            i--;
        }
    }

    for (Vec2& sys : systems) {
        sys.x += (randf() - 0.5L) * RANDOM_OFFSET;
        sys.y += (randf() - 0.5L) * RANDOM_OFFSET;
    }

    return systems;
}


int main() {
    Galaxy* galaxy = GalaxyGenerator().generate();
    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Window* main_window = SDL_CreateWindow("Hello World!", 1920, 1080, SDL_WINDOW_RESIZABLE);
        SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

        std::vector<Ellipse> dw = generate_density_waves();
        std::vector<Vec2> systems = generate_galaxy(dw);
        Galaxy* galaxy = GalaxyGenerator().generate();

        #define DEFAULT_ZOOM 0.2

        // Main game loop
        SDL_Event event;
        bool quit = false;
        long double zoom = 1.0f;
        Vec2 mouse_click_pos(-10.0L, -10.0L);
        Vec2 mouse_current_pos(-10.0L, -10.0L);
        float radius = 100.0f;
        while (!quit) {
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                    case SDL_EVENT_QUIT:
                        quit = true;
                        break;
                    case SDL_EVENT_MOUSE_WHEEL:
                        if (event.wheel.y > 0) {
                            zoom -= 0.05L;
                        } else zoom += 0.05L;
                        zoom = std::clamp(zoom, 0.0L, 10.0L);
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


            if (galaxy != nullptr) for (System* sys : galaxy->systems()) {
                gfx::render_circle_fill(renderer, center.first + zoom * sys->position().x * DEFAULT_ZOOM, center.second + zoom * sys->position().y * DEFAULT_ZOOM, 1);
            }
            /*
            for (Vec2 sys : systems) {
                gfx::render_circle_fill(renderer, center.first + zoom * sys.x * DEFAULT_ZOOM, center.second + zoom * sys.y * DEFAULT_ZOOM, 1);
            }
            */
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
