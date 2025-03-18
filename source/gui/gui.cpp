#include "gui.h"

#include "../utils/random.h"
#include "../gfx/shapes.h"
#include "../mapobjects/system.h"
#include "../motion/orbit.h"

void gui::render_map(SDL_Renderer* renderer, const MapCamera& camera, Galaxy& galaxy) {
    // Render systems
    for (System* sys : galaxy.systems()) {
        if (camera.in_view(sys->position())) {
            // Render orbital paths
            if (sys->trajectory() != nullptr) {
                Orbit* orbit = dynamic_cast<Orbit*>(sys->trajectory());
                SDL_SetRenderDrawColor(renderer, 30, 60, 90, 255);
                gfx::render_circle_outline(renderer, sys->barycenter(), orbit->distance());
            }

            // Render system objects
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            gfx::render_circle_fill(renderer, camera.get_screen_position(sys->primary()->position()), 1.0f);
        }
    }
}
