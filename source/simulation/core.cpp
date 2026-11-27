#include "core.h"
#include "motion/updates.h"

// ================================================================================================

void sim::step(state& st)  {
    st.tick++;

    if (st.tick % MOVE_INTERVAL == 0) {
        update_gravity(st.registry, st.tick);
        update_motion(st.registry);
    }
}

// ================================================================================================
