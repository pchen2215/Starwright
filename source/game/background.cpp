#include "background.h"
#include "utils/random.h"
#include "render/shapes.h"

game::background game::generate_background(int width, int height, double density,
                                           const color::rgba& color) {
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
