#ifndef __MOVE_ROUTINE_H
#define __MOVE_ROUTINE_H

// =======================================================================================
// INCLUDES AND FORWARD DECLARATIONS
// =======================================================================================

#include <ezlib/thread_pool.h>

namespace sim { class move_packet; }

namespace sim {

// =======================================================================================
// MOVE ROUTINE
// =======================================================================================

    /// <summary>
    /// Runs the move routine on move data contained in the specified packet. The routine
    /// will update the position component of all move data instances in the packet using
    /// the associated velocity component.
    /// </summary>
    /// <param name="pkt">The packet.</param>
    /// <param name="tp">A pointer to the thread pool to use for processing, or nullptr if
    /// all processing should be single-threaded.</param>
    void move_routine(move_packet& pkt, ez::thread_pool* const tp);

}

// =======================================================================================
#endif
