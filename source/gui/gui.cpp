#include "gui.h"

#include "../utils/random.h"
#include "../gfx/shapes.h"
#include "../mapobjects/system.h"
#include "../motion/orbit.h"

void gui::render_map(SDL_Renderer* renderer, const MapCamera& camera, Galaxy& galaxy) {
    // Render systems
    for (System* sys : galaxy.systems()) {
        if (camera.in_view(sys->position())) {
            render_system(renderer, camera, *sys);
        }
    }
}

void gui::render_system(SDL_Renderer* renderer, const MapCamera& camera, const System& system) {
    // Render orbital path, if one exists
    if (system.trajectory() != nullptr) {
        Orbit* orbit = dynamic_cast<Orbit*>(system.trajectory());
        SDL_SetRenderDrawColor(renderer, 255 / 3, 255 / 3, 255 / 3, 255);
        gfx::render_circle_outline(renderer, camera.get_screen_position(orbit->parent()->barycenter()),
                                   camera.get_screen_distance(orbit->distance()));
    }

    // Render system primary, if one exists
    if (system.primary() != nullptr) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        gfx::render_circle_fill(renderer, camera.get_screen_position(system.primary()->position()),
                                std::max(3.0, camera.get_screen_distance(system.primary()->radius)));
    }

    // Render all system members
    for (System* member : system.members()) {
        render_system(renderer, camera, *member);
    }
}