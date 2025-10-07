#ifndef __CTXBUILD_H
#define __CTXBUILD_H

// Same-directory headers
#include "all.h"

// Other-directory headers
#include "simulation/modules/all.h"

/// <summary>
/// Class ctxbuild is a class wrapper around context-building functions.
/// It has sole responsibility for collecting and transforming data from
/// modules into context form for procedures.
/// </summary>
class ctxbuild {
public:
    ctxbuild() = delete;

    /// <summary>
    /// Builds a move context from the provided move module.
    /// </summary>
    /// <param name="move_module">The move module.</param>
    /// <returns>A move context built using the provided data.</returns>
    static move_ctx move_context(MoveModule& move_module);

    /// <summary>
    /// Builds an orbit context from the provided move module.
    /// </summary>
    /// <param name="move_module">The move module.</param>
    /// <returns>An orbit context built using the provided data.</returns>
    static orbit_ctx orbit_context(MoveModule& move_module);
};

#endif
