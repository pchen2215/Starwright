#ifndef __TIME_MODULE_H
#define __TIME_MODULE_H

// Same-directory headers
#include "include.h"
#include "timestamp.h"

class TimeModule {
public:
    TimeModule() = default;

    /// <summary>
    /// Retrieves the current timestamp.
    /// </summary>
    /// <returns>The timestamp.</returns>
    Timestamp& now();

    /// <summary>
    /// Retrieves the current timestamp.
    /// </summary>
    /// <returns>The timestamp.</returns>
    const Timestamp& now() const;

private:
    Timestamp _now;
};

#endif
