#pragma once

#include "camera.h"
#include "simulation/core.h"

namespace ui {

    void draw_map(const sim::state& sim, camera& cam, mat::vec2f dim);

}
