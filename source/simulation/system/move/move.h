#ifndef __MOVE_H
#define __MOVE_H

#include "move_tree.h"

class MoveSystem {
public:
    /// <summary>
    /// Initializes the move system.
    /// </summary>
    void initialize();

    /// <summary>
    /// Runs the move system.
    /// </summary>
    void run();

    // temp
    const std::vector<MoveTree>& move_trees() const { return _move_trees; }

    /// TODO:
    /// The movement system must be able to:
    /// - process all movement behavior
    /// - return the move component of an entity efficiently
    /// - get a list of entities near a given (x, y) coordinate efficiently
    /// - perform collision and arrival checking efficiently
    ///     - commands to be executed upon collision/arrival should be forwarded to the command handler
    /// 
    
private:
    std::vector<MoveTree> _move_trees; // TODO: store this in quadtree instead

    /// <summary>
    /// Processes a range of the MoveTree vector.
    /// </summary>
    /// <param name="begin">The beginning of the range (inclusive).</param>
    /// <param name="end">The end of the range (exclusive).</param>
    void process_move_trees(size_t begin, size_t end);
};

#endif
