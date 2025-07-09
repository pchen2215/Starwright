#ifndef __SYSTEM_H
#define __SYSTEM_H

// Same-directory headers
#include "include.h"

class System {
public:
    System() = default;

    /// <summary>
    /// Initializes the system.
    /// </summary>
    void initialize() = 0;

    /// <summary>
    /// Runs the system.
    /// </summary>
    void run() = 0;

};

#endif
