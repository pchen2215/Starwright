#include <SDL3/SDL.h>

#define C 1079252848.8
#define SCALING_FACTOR 0.000000115
#define MOVEMENT_INTERVAL (1.0 / 12.0) // in hours
#define WINDOW_X 1920
#define WINDOW_Y 1080
#define NUM_SHIPS (7)

void SDL_DrawCircle(SDL_Renderer* renderer, float center_x, float center_y, float radius, bool filled = false) {
    // Set draw color
    SDL_FColor rcolor;
    SDL_GetRenderDrawColorFloat(renderer, &rcolor.r, &rcolor.g, &rcolor.b, &rcolor.a);

    // Decide number of triangles to draw
    #define PX_PER_LINE_SEGMENT 10
    int num_triangles = ceil(2 * std::numbers::pi / asin(PX_PER_LINE_SEGMENT / (2 * radius)));
    num_triangles = std::clamp(num_triangles, 16, 144);

    // Prepare to draw triangles
    SDL_Vertex vertices[3];
    vertices[0].position = vertices[1].position = vertices[2].position = { center_x, center_y };
    vertices[1].position.x += radius;
    vertices[0].color = vertices[1].color = vertices[2].color
        = { rcolor.r, rcolor.g, rcolor.b, rcolor.a };

    // Draw triangles
    float current_angle = 0.0f;
    for (int i = 0; i < num_triangles; i++) {
        // Calculate vertex
        int v = i % 2;
        current_angle += 2 * std::numbers::pi / num_triangles;
        vertices[v].position.x = center_x + radius * cos(current_angle);
        vertices[v].position.y = center_y + radius * sin(current_angle);
        if (filled) {
            SDL_RenderGeometry(renderer, nullptr, vertices, 3, nullptr, 0);
        } else SDL_RenderLine(renderer, vertices[0].position.x, vertices[0].position.y,
                              vertices[1].position.x, vertices[1].position.y);
    }
}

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
    long double ship_speed = C * 0.001 * MOVEMENT_INTERVAL * SCALING_FACTOR;

    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Window* main_window = SDL_CreateWindow("Hello World!", WINDOW_X, WINDOW_Y, SDL_WINDOW_RESIZABLE);
        SDL_Renderer* renderer = SDL_CreateRenderer(main_window, nullptr);
        // Main game loop
        SDL_Event e;
        bool quit = false;
        int count = 0;
        while (!quit) {
            while (SDL_PollEvent(&e)) {
                //If event is quit type
                if (e.type == SDL_EVENT_QUIT) {
                    //End the main loop
                    quit = true;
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
                SDL_DrawCircle(renderer, center.first, center.second, radius[i]);
                // Calculate planet positions
                angular[i] += speed[i];
                pos[i].first = radius[i] * cos(angular[i]) + center.first;
                pos[i].second = radius[i] * sin(angular[i]) + center.second;
            }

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

            // Draw system bodies
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_DrawCircle(renderer, center.first, center.second, 5, true);

            SDL_DrawCircle(renderer, pos[MERCURY].first, pos[MERCURY].second, 1.5, true);
            // DrawText("Mercury", pos[MERCURY].first, pos[MERCURY].second, 5, DARKBLUE);

            SDL_DrawCircle(renderer, pos[VENUS].first, pos[VENUS].second, 1.5, true);
            // DrawText("Venus", pos[VENUS].first, pos[VENUS].second, 5, DARKBLUE);

            SDL_DrawCircle(renderer, pos[EARTH].first, pos[EARTH].second, 1.5, true);
            // DrawText("Earth", pos[EARTH].first, pos[EARTH].second, 5, DARKBLUE);

            SDL_DrawCircle(renderer, pos[MARS].first, pos[MARS].second, 1.5, true);
            // DrawText("Mars", pos[MARS].first, pos[MARS].second, 2, DARKBLUE);

            SDL_DrawCircle(renderer, pos[JUPITER].first, pos[JUPITER].second, 2, true);
            // DrawText("Jupiter", pos[JUPITER].first, pos[JUPITER].second, 5, DARKBLUE);

            SDL_DrawCircle(renderer, pos[SATURN].first, pos[SATURN].second, 2, true);
            // DrawText("Saturn", pos[SATURN].first, pos[SATURN].second, 5, DARKBLUE);

            SDL_DrawCircle(renderer, pos[URANUS].first, pos[URANUS].second, 2, true);
            // DrawText("Uranus", pos[URANUS].first, pos[URANUS].second, 5, DARKBLUE);

            SDL_DrawCircle(renderer, pos[NEPTUNE].first, pos[NEPTUNE].second, 2, true);
            // DrawText("Neptune", pos[NEPTUNE].first, pos[NEPTUNE].second, 5, DARKBLUE);

            // Draw ships
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            for (int i = 0; i < NUM_SHIPS; i++) {
                SDL_DrawCircle(renderer, ship_pos[i].first, ship_pos[i].second, 1, true);
            }

            SDL_RenderPresent(renderer);
            if (count++ == 10000) {
                quit = true;
            }
        }
    } else return 1;
    return 0;
}
