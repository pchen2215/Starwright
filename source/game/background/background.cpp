#include "background.h"
#include "common/random/random.h"

void game::generate_background(background& bg, int width, int height) {
    int stars = (width * bg.density) * (height * bg.density) / 4;
    for (int i = 0; i < game::BG_LAYERS; i++) {
        bg.stars[i].clear();
        for (int j = 0; j < stars; j++) {
            bg.stars[i].emplace_back(rng::randf() * width, rng::randf() * height);
        }
    }
}
