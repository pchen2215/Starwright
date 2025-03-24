#ifndef GUI_H
#define GUI_H

#include <SDL3/SDL.h>
#include "map_camera.h"
#include "../galaxy/galaxy.h"

namespace gui {

    void render_map(SDL_Renderer* renderer, const MapCamera& camera, Galaxy& galaxy);
    void render_system(SDL_Renderer* renderer, const MapCamera& camera, const System& system);

}

#endif
