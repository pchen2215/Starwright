#ifndef __MOVE_TREE_H
#define __MOVE_TREE_H

// Same-directory headers
#include "include.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "utils/spatial/bounding_box.h"

// Forward declaration
class MoveModule;

/// <summary>
/// Class MoveTree organizes move states by position for efficient proximity
/// lookup. It is attached to the MoveModule and provides logarithmic-time collection
/// of states by position.
/// </summary>
class MoveTree {
    using idx_t = uint32;
    static constexpr idx_t null = -1;
public:
    MoveTree() = delete;
    MoveTree(const MoveModule& move_module);

    /// <summary>
    /// Initializes the move tree.
    /// </summary>
    /// <param name="area">The area to be managed by the move tree.</param>
    void initialize(const BoundingBox& area);

    /// <summary>
    /// Finds the move ID of all entities in the tree within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A vector containing the move ID of all entities within the bounding
    /// box. There is no guarantee about the order of items in the vector.</returns>
    std::vector<move_ID> query(const BoundingBox& bbox) const;

    /// <summary>
    /// Finds the move ID of all entities in the tree within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <param name="vec">The vector to add the entities' move IDs to.
    /// There is no guarantee about the order of elements in the vector.</param>
    void query(const BoundingBox& bbox, std::vector<move_ID>& vec) const;

    /// <summary>
    /// Attaches an entity to the tree. Its position will be fetched for
    /// internal operations automatically using the provided move ID.
    /// </summary>
    /// <param name="id">The entity's move ID.</param>
    void attach(move_ID id);

    /// <summary>
    /// Detaches an entity from the tree.
    /// </summary>
    /// <param name="id">The entity's move ID.</param>
    void detach(move_ID id);

    /// <summary>
    /// Updates the tree. This function should be called after items have
    /// been attached to or detached from the tree. This function should be
    /// called after any item in the tree has change position.
    /// </summary>
    void update();

private:
    // Reference to owner module
    const MoveModule& _move_module;

    // Internal structs
    struct item_node {
        move_ID id = id::null;
        idx_t node = null;
        idx_t prev = null;
        idx_t next = null;
    };
    struct tree_node {
        BoundingBox bbox;
        idx_t parent = null;
        idx_t children = null;
        idx_t items = null;
        idx_t num_items = null;

        /// <summary>
        /// Checks if the tree node is a leaf.
        /// </summary>
        /// <returns>true if the node is a leaf, else false.</returns>
        bool is_leaf() const;
    };

    // Data storage
    ds::index_map<idx_t, tree_node> _nodes;
    ds::index_map<idx_t, item_node> _items;

    /// <summary>
    /// Moves an item to the leaf node whose bounding box contains it.
    /// The item should not be in a list upon this function call. This function
    /// does not make sure the old node's list is updated properly.
    /// </summary>
    /// <param name="i">The index of the item to percolate.</param>
    void percolate(idx_t i);

    /// <summary>
    /// Removes an item from its node. This function only removes the item from
    /// the node's list. It does not modify the item data in any way.
    /// </summary>
    /// <param name="i">The index of the item to remove from its node.</param>
    void remove_from_node(idx_t i);

    /// <summary>
    /// Rebalances a subtree with root node n.
    /// </summary>
    /// <param name="n">The root node of the subtree to balance.</param>
    /// <returns>The number of items in the subtree.</returns>
    idx_t rebalance(idx_t n);

    /// <summary>
    /// Splits a leaf node into its four quadrant subnodes.
    /// </summary>
    /// <param name="n">The node to partition.</param>
    void partition(idx_t n);

    /// <summary>
    /// Splits an existing leaf node into four child leaf nodes.
    /// </summary>
    /// <param name="n">The node whose children to make.</param>
    void make_children(idx_t n);

    /// <summary>
    /// Turns a node into a leaf by deleting its entire subtree.
    /// This function can result in MoveTree-level memory leaks if
    /// any node in the subtree had a non-empty item list.
    /// </summary>
    /// <param name="n"></param>
    void destroy_children(idx_t n);

    /// <summary>
    /// Finds the leaf node whose bounding box contains the given point.
    /// </summary>
    /// <param name="pt">The point.</param>
    /// <param name="n">The index of the node to begin searching from.
    /// The function will start searching from the root by default.</param>
    /// <returns>The index of the leaf node that contains the point.</returns>
    idx_t find_leaf(const vec2& pt, idx_t n = 0) const;

    /// <summary>
    /// Recursively collects items contained in a bounding box in the subtree with
    /// the specified root.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <param name="vec">The vector to place items into.</param>
    /// <param name="n">The index of the current node.</param>
    void collect_items(const BoundingBox& bbox, std::vector<ID>& vec, idx_t n) const;
};

#endif
