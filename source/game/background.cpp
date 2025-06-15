#include "background.h"
#include "utils/random.h"
#include "render/shapes.h"

game::background game::generate_background(int width, int height, double density,
                                           const std::array<uint8_t, 4>& color) {
    game::background bg;
    // Generate stars
    density = std::clamp(density, 0.0, 1.0) / 10.0;
    int stars = (width * density) * (height * density) / 4;
    for (int i = 0; i < game::BG_LAYERS; i++) for (int j = 0; j < stars; j++) {
        bg.stars[i].emplace_back(randf() * width, randf() * height);
    }

    // Set color and return
    bg.color = color;
    return bg;
}

void game::render_background(SDL_Renderer* r, const background& bg) {
    // Clear background
    SDL_SetRenderDrawColor(r, bg.color[0], bg.color[1], bg.color[2], bg.color[3]);
    SDL_RenderClear(r);

    // Render background stars
    uint8_t intensity = 30;
    for (int i = 0; i < game::BG_LAYERS; i++) {
        SDL_SetRenderDrawColor(r, intensity, intensity, intensity, 255);
        for (int j = 0; j < bg.stars[i].size(); j++) {
            gfx::render_circle_fill(r, bg.stars[i][j], 1.25);
        }
        intensity += 25;
    }
}
