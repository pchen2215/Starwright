#ifndef __MOVE_ROUTINE_H
#define __MOVE_ROUTINE_H

// =======================================================================================

#include <exl/thread_pool.h>

namespace sim { class move_package; }

namespace sim {

// =======================================================================================
// MOVE ROUTINE
// =======================================================================================

    /// <summary>
    /// Runs the move routine on move data contained in the specified package. The routine
    /// will update the position component of all move data instances in the package using
    /// the associated velocity component.
    /// </summary>
    /// <param name="pkg">The package.</param>
    /// <param name="tp">A pointer to the thread pool to use for processing, or nullptr if
    /// all processing should be single-threaded.</param>
    void move_routine(move_package& pkg, exl::thread_pool* const tp);

}

// =======================================================================================
#endif
