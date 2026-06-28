#ifndef __GUI_MAP_H
#define __GUI_MAP_H

#include "camera.h"
#include "simulation/core.h"

namespace gui {

    void draw_map(const sim::instance& sim, camera& cam, mat::vec2f dim);

}

#endif
