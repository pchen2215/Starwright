#ifndef __QUADTREE_H
#define __QUADTREE_H

// Higher-level headers
#include "common/data_structures/slot_map.h"

#include <arclib/rect.h>

// External headers
#include <functional>

// Forward declarations
namespace ctx { class MoveStorage; }

/// <summary>
/// Quadtree sorts move data by position for logarithmic-time spatial querying.
/// </summary>
class Quadtree {
    using idx_t = uint32;
    static constexpr idx_t NULL_IDX = UINT32_MAX;
public:
    Quadtree() = default;

    /// <summary>
    /// Initializes the quadtree.
    /// </summary>
    /// <param name="storage">The owning move storage.</param>
    /// <param name="area">The area to be managed by the tree.</param>
    void initialize(const ctx::MoveStorage& storage, arcl::rectd area);

    /// <summary>
    /// Finds the ID of all move data instances in the tree within a given
    /// bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A reference to a vector containing the ID of all move data
    /// within the provided bounding box.</returns>
    const std::vector<uint32>& query(arcl::rectd bbox) const;

    /// <summary>
    /// Attaches a data instance to the tree. Its position will be fetched
    /// for internal operations automatically using the provided ID.
    /// </summary>
    /// <param name="id">The ID of the data instance.</param>
    void attach(uint32 id);

    /// <summary>
    /// Detaches a data instance from the tree.
    /// </summary>
    /// <param name="id">The ID of the data instance.</param>
    void detach(uint32 id);

    /// <summary>
    /// Updates the tree. This function should be called after items have
    /// been attached to or detached from the tree. This function should be
    /// called after any item in the tree has change position.
    /// </summary>
    void update();

private:
    std::function<arcl::vec2d(uint32)> get_position;

    // Internal structs
    struct item_node {
        uint32 id = ID_NULL;
        idx_t node = NULL_IDX;
        idx_t prev = NULL_IDX;
        idx_t next = NULL_IDX;
    };
    struct tree_node {
        arcl::rectd bbox;
        idx_t parent = NULL_IDX;
        idx_t children = NULL_IDX;
        idx_t items = NULL_IDX;
        idx_t num_items = NULL_IDX;

        /// <summary>
        /// Checks if the tree node is a leaf.
        /// </summary>
        /// <returns>true if the node is a leaf, else false.</returns>
        bool is_leaf() const { return children == NULL_IDX; }
    };

    // Data storage
    ds::slot_map<tree_node> _nodes;
    ds::slot_map<item_node> _items;

    // Mutable buffers
    mutable std::vector<uint32> _query_buffer;
    mutable std::vector<idx_t> _to_visit;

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
    /// This function can result in logical memory leaks if
    /// any node in the subtree had a non-empty item list.
    /// </summary>
    /// <param name="n"></param>
    void destroy_children(idx_t n);

    /// <summary>
    /// Finds the leaf node whose bounding box contains the given point.
    /// </summary>
    /// <param name="pt">The point.</param>
    /// <param name="idx">The index of the node to begin searching from. </param>
    /// <returns>The index of the leaf node that contains the point.</returns>
    idx_t find_leaf(arcl::vec2d pt, idx_t idx) const;
};

#endif
