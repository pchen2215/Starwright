#ifndef __ORBIT_ROUTINE_H
#define __ORBIT_ROUTINE_H

// =======================================================================================
// INCLUDES AND FORWARD DECLARATIONS
// =======================================================================================

#include <ezlib/thread_pool.h>

namespace sim { class move_packet; }

namespace sim {

// =======================================================================================
// ORBIT ROUTINE
// =======================================================================================

    /// <summary>
    /// Runs the orbit routine on kmove data contained in the specified packet.
    /// </summary>
    /// <param name="pkt">The packet.</param>
    /// <param name="tp">A pointer to the thread pool to use for processing, or nullptr if
    /// all processing should be single-threaded.</param>
    void orbit_routine(move_packet& pkt, ez::thread_pool* const tp);

}

// =======================================================================================
#endif
