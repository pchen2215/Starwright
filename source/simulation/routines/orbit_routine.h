#ifndef __ORBIT_ROUTINE_H
#define __ORBIT_ROUTINE_H

// =======================================================================================

namespace sim { class move_package; }

namespace sim {

// =======================================================================================
// ORBIT ROUTINE
// =======================================================================================

    /// <summary>
    /// Runs the orbit routine on kmove data contained in the specified package.
    /// </summary>
    /// <param name="pkg">The package.</param>
    void orbit_routine(move_package& pkg);

}

// =======================================================================================
#endif
