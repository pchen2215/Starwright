#include <SDL3/SDL.h>
#include "gui/shapes.h"

#define C 1079252848.8
#define SCALING_FACTOR 0.000000115
#define MOVEMENT_INTERVAL (1.0 * 6.0) // in hours
#define WINDOW_X 1920
#define WINDOW_Y 1080
#define NUM_SHIPS (7)

int main() {
    srand('T' + 'H' + 'E' + 'D' + 'E' + 'M' + 'O');
    enum Planet {
        MERCURY, VENUS, EARTH, MARS,
        JUPITER, SATURN, URANUS, NEPTUNE
    };
    std::pair<long double, long double> pos[8];
    long double speed[8];
    long double angular[8];
    for (int i = 0; i < 8; i++) {
        angular[i] = (rand() % 3600) / 10.0;
    }
    long double radius[8];

    speed[MERCURY] = -0.00297 * MOVEMENT_INTERVAL;
    radius[MERCURY] = 57900000.0 * SCALING_FACTOR;

    speed[VENUS] = -0.00116 * MOVEMENT_INTERVAL;
    radius[VENUS] = 108000000.0 * SCALING_FACTOR;

    speed[EARTH] = -0.000717 * MOVEMENT_INTERVAL;
    radius[EARTH] = 147830000.0 * SCALING_FACTOR;

    speed[MARS] = -0.000381 * MOVEMENT_INTERVAL;
    radius[MARS] = 206000000.0 * SCALING_FACTOR;

    speed[JUPITER] = -0.0000604 * MOVEMENT_INTERVAL;
    radius[JUPITER] = 778000000.0 * SCALING_FACTOR;

    speed[SATURN] = -0.0000243 * MOVEMENT_INTERVAL;
    radius[SATURN] = 1400000000.0 * SCALING_FACTOR;

    speed[URANUS] = -0.00000853 * MOVEMENT_INTERVAL;
    radius[URANUS] = 2900000000.0 * SCALING_FACTOR;

    speed[NEPTUNE] = -0.00000434 * MOVEMENT_INTERVAL;
    radius[NEPTUNE] = 4500000000.0 * SCALING_FACTOR;

    std::pair<long double, long double> center(WINDOW_X / 2, WINDOW_Y / 2);

    /*

    srand(time(0));
    std::pair<long double, long double> ship_pos[NUM_SHIPS];
    Planet origin[NUM_SHIPS];
    for (int i = 0; i < NUM_SHIPS; i++) {
        origin[i] = EARTH;
    }
    Planet destination[NUM_SHIPS];
    int hours_waited[NUM_SHIPS] = { 0 };
    int hours_to_wait[NUM_SHIPS];
    for (int i = 0; i < NUM_SHIPS - 7; i++) {
        destination[i] = (Planet)(rand() % 8);
        hours_to_wait[i] = (rand() % (24 * 10)) + 24;
    }
    int planet = MERCURY;
    for (int i = NUM_SHIPS - 7; i < NUM_SHIPS; i++) {
        if (planet < EARTH) {
            destination[i] = (Planet)planet;
        } else destination[i] = (Planet)(planet + 1);
        planet++;
        hours_to_wait[i] = 24;
    }
    long double ship_speed = C * 0.01 * MOVEMENT_INTERVAL * SCALING_FACTOR;

    */

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Window* main_window = SDL_CreateWindow("Hello World!", WINDOW_X, WINDOW_Y, SDL_WINDOW_RESIZABLE);
        SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);

        // Main game loop
        SDL_Event event;
        bool quit = false;

        int camera_x = 0;
        int camera_y = 0;
        while (!quit) {
            while (SDL_PollEvent(&event)) {
                //If event is quit type
                if (event.type == SDL_EVENT_QUIT) {
                    //End the main loop
                    quit = true;
                }

                if (event.type == SDL_EVENT_KEY_DOWN) {
                    switch (event.key.key) {
                        case SDLK_W:
                            camera_y += 10;
                            break;
                        case SDLK_A:
                            camera_x += 10;
                            break;
                        case SDLK_S:
                            camera_y -= 10;
                            break;
                        case SDLK_D:
                            camera_x -= 10;
                            break;
                        default:
                            break;
                    }
                }
            }
            int window_x, window_y;
            int* pt1 = &window_x;
            int* pt2 = &window_y;
            SDL_GetWindowSizeInPixels(main_window, pt1, pt2);
            center.first = window_x / 2.0;
            center.second = window_y / 2.0;

            SDL_SetRenderDrawColor(renderer, 4, 8, 12, 255);
            SDL_RenderClear(renderer);

            for (int i = 0; i < 8; i++) {
                // Draw orbital paths
                SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
                SDL_RenderCircleOutline(renderer, center.first + camera_x, center.second + camera_y, radius[i]);
                // Calculate planet positions
                angular[i] += speed[i];
                pos[i].first = radius[i] * cos(angular[i]) + center.first;
                pos[i].second = radius[i] * sin(angular[i]) + center.second;
            }

            /*

            // Calculate ship movement
            for (int i = 0; i < NUM_SHIPS; i++) {
                if (hours_waited[i] < hours_to_wait[i]) {
                    ship_pos[i] = pos[origin[i]];
                    hours_waited[i]++;
                } else {
                    if (sqrtf((pow(pos[destination[i]].first - ship_pos[i].first, 2) + pow(pos[destination[i]].second - ship_pos[i].second, 2))) <= ship_speed) {
                        ship_pos[i] = pos[destination[i]];
                    } else {
                        double angle_to_center = atan2((pos[destination[i]].second - ship_pos[i].second), (pos[destination[i]].first - ship_pos[i].first));
                        ship_pos[i].first += ship_speed * cos(angle_to_center);
                        ship_pos[i].second += ship_speed * sin(angle_to_center);
                    }
                    if (pos[destination[i]].first == ship_pos[i].first && pos[destination[i]].second == ship_pos[i].second) {
                        hours_waited[i] = 0;
                        if (i < NUM_SHIPS - 7) {
                            origin[i] = destination[i];
                            destination[i] = (Planet)(rand() % 8);
                            hours_to_wait[i] = (rand() % 72) + 24;
                        } else std::swap(origin[i], destination[i]);
                    }
                }
            }

            */

            // Draw system bodies
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderCircleFill(renderer, center.first + camera_x, center.second + camera_y, 5);

            SDL_RenderCircleFill(renderer, pos[MERCURY].first + camera_x, pos[MERCURY].second + camera_y, 1.5);
            // DrawText("Mercury", pos[MERCURY].first, pos[MERCURY].second, 5, DARKBLUE);

            SDL_RenderCircleFill(renderer, pos[VENUS].first + camera_x, pos[VENUS].second + camera_y, 1.5);
            // DrawText("Venus", pos[VENUS].first, pos[VENUS].second, 5, DARKBLUE);

            SDL_RenderCircleFill(renderer, pos[EARTH].first + camera_x, pos[EARTH].second + camera_y, 1.5);
            // DrawText("Earth", pos[EARTH].first, pos[EARTH].second, 5, DARKBLUE);

            SDL_RenderCircleFill(renderer, pos[MARS].first + camera_x, pos[MARS].second + camera_y, 1.5);
            // DrawText("Mars", pos[MARS].first, pos[MARS].second, 2, DARKBLUE);

            SDL_RenderCircleFill(renderer, pos[JUPITER].first + camera_x, pos[JUPITER].second + camera_y, 2);
            // DrawText("Jupiter", pos[JUPITER].first, pos[JUPITER].second, 5, DARKBLUE);

            SDL_RenderCircleFill(renderer, pos[SATURN].first + camera_x, pos[SATURN].second + camera_y, 2);
            // DrawText("Saturn", pos[SATURN].first, pos[SATURN].second, 5, DARKBLUE);

            SDL_RenderCircleFill(renderer, pos[URANUS].first + camera_x, pos[URANUS].second + camera_y, 2);
            // DrawText("Uranus", pos[URANUS].first, pos[URANUS].second, 5, DARKBLUE);

            SDL_RenderCircleFill(renderer, pos[NEPTUNE].first + camera_x, pos[NEPTUNE].second + camera_y, 2);
            // DrawText("Neptune", pos[NEPTUNE].first, pos[NEPTUNE].second, 5, DARKBLUE);

            /*

            // Draw ships
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            for (int i = 0; i < NUM_SHIPS; i++) {
                SDL_DrawCircle(renderer, ship_pos[i].first, ship_pos[i].second, 1, true);
            }

            */

            SDL_RenderPresent(renderer);
        }

        // Close SDL
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(main_window);
        SDL_Quit();
    } else return 1;
    return 0;
}
