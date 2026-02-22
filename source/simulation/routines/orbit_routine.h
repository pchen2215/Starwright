#ifndef __ORBIT_ROUTINE_H
#define __ORBIT_ROUTINE_H

// =======================================================================================

#include <exl/thread_pool.h>

namespace sim { class move_package; }

namespace sim {

// =======================================================================================
// ORBIT ROUTINE
// =======================================================================================

    /// <summary>
    /// Runs the orbit routine on kmove data contained in the specified package.
    /// </summary>
    /// <param name="pkg">The package.</param>
    /// <param name="tp">A pointer to the thread pool to use for processing, or nullptr if
    /// all processing should be single-threaded.</param>
    void orbit_routine(move_package& pkg, exl::thread_pool* const tp);

}

// =======================================================================================
#endif
