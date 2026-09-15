#include "core.h"
#include "routines.h"

// ================================================================================================

void sim::step(state& st)  {
    st.tick++;

    if (st.tick % MOVE_INTERVAL == 0) {
        gravity_routine(st.registry, st.tick);
        motion_routine(st.registry);
    }
}

// ================================================================================================
