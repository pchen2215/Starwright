#include "ctxbuild.h"

orbit_ctx ctxbuild::orbit_context(MoveModule& move_module) {
    return { move_module._orbit_components, move_module._orbit_chunks };
}
