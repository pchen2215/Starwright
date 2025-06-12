#ifndef __MOVE_TREE_H
#define __MOVE_TREE_H

#include "system/id.h"
#include "utils/spatial/bounding_box.h"
#include "utils/data_structures/recycle_array.h"

// TEMP
#include <SDL3/SDL.h>

class MoveSystem;

/// <summary>
/// Class MoveTree organizes database entities by position for efficient proximity
/// lookup. It is attached to the MoveSystem and provides logarithmic-time collection
/// of entities by position.
/// </summary>
class MoveTree {
    using index_t = uint16_t;
    inline static const index_t null = -1;
public:
    MoveTree() = delete;

    /// <summary>
    /// Value constructor.
    /// </summary>
    /// <param name="move_system">The move system owner of the tree.</param>
    /// <param name="area">The area to be managed by the tree.</param>
    MoveTree(const MoveSystem& move_system, const BoundingBox& area);

    /// <summary>
    /// Finds the move ID of all entities in the tree within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A vector containing the move ID of all entities within the bounding
    /// box. There is no guarantee about the order of items in the vector.</returns>
    std::vector<moveID> query(const BoundingBox& bbox) const;

    /// <summary>
    /// Finds the move ID of all entities in the tree within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <param name="vec">The vector to add the entities' move IDs to.
    /// There is no guarantee about the order of elements in the vector.</param>
    void query(const BoundingBox& bbox, std::vector<moveID>& vec) const;

    /// <summary>
    /// Attaches an entity to the tree. Its position will be fetched for
    /// internal operations automatically using the provided move ID.
    /// </summary>
    /// <param name="id">The entity's move ID.</param>
    void attach(moveID id);

    /// <summary>
    /// Detaches an entity from the tree.
    /// </summary>
    /// <param name="id">The entity's move ID.</param>
    void detach(moveID id);

    /// <summary>
    /// Updates the tree. This function should be called after items have
    /// been attached to or detached from the tree. This function should be
    /// called after any item in the tree has change position.
    /// </summary>
    void update();

    // temp function to render the tree's bounding boxes
    void render(SDL_Renderer* r, index_t n) {
        const tree_node& node = _nodes[n];
        const BoundingBox& bbox = node.bbox;
        std::array<vec2, 4> corners = { bbox.get_corner(bbox.TL),
                                        bbox.get_corner(bbox.TR),
                                        bbox.get_corner(bbox.BR),
                                        bbox.get_corner(bbox.BL) };
        SDL_RenderLine(r, corners[0].x, corners[0].y, corners[1].x, corners[1].y);
        SDL_RenderLine(r, corners[1].x, corners[1].y, corners[2].x, corners[2].y);
        SDL_RenderLine(r, corners[2].x, corners[2].y, corners[3].x, corners[3].y);
        SDL_RenderLine(r, corners[3].x, corners[3].y, corners[0].x, corners[0].y);
        if (!node.is_leaf()) for (int i = 0; i < 4; i++) { render(r, node.children + i); }
    }

private:
    const MoveSystem& _move_system;

    // Internal structs
    struct item_node {
        gameID id = null_id;
        index_t node = null;
        index_t prev = null;
        index_t next = null;
    };
    struct tree_node {
        BoundingBox bbox;
        index_t parent = null;
        index_t children = null;
        index_t items = null;
        index_t num_items = null;

        /// <summary>
        /// Checks if the tree node is a leaf.
        /// </summary>
        /// <returns>true if the node is a leaf, else false.</returns>
        bool is_leaf() const;
    };

    // Data storage
    std::vector<tree_node> _nodes;
    std::vector<index_t> _recycle_nodes;
    recycle_array<item_node, index_t> _items;

    /// <summary>
    /// Moves an item to the leaf node whose bounding box contains it.
    /// The item should not be in a list upon this function call. This function
    /// does not make sure the old node's list is updated properly.
    /// </summary>
    /// <param name="i">The index of the item to percolate.</param>
    void percolate(index_t i);

    /// <summary>
    /// Removes an item from its node. This function only removes the item from
    /// the node's list. It does not modify the item data in any way.
    /// </summary>
    /// <param name="i">The index of the item to remove from its node.</param>
    void remove_from_node(index_t i);

    /// <summary>
    /// Rebalances a subtree with root node n.
    /// </summary>
    /// <param name="n">The root node of the subtree to balance.</param>
    /// <returns>The number of items in the subtree.</returns>
    index_t rebalance(index_t n);

    /// <summary>
    /// Splits a leaf node into its four quadrant subnodes.
    /// </summary>
    /// <param name="n">The node to partition.</param>
    void partition(index_t n);

    /// <summary>
    /// Splits an existing leaf node into four child leaf nodes.
    /// </summary>
    /// <param name="n">The node whose children to make.</param>
    void make_children(index_t n);

    /// <summary>
    /// Turns a node into a leaf by deleting its entire subtree.
    /// This function can result in MoveTree-level memory leaks if
    /// any node in the subtree had a non-empty item list.
    /// </summary>
    /// <param name="n"></param>
    void destroy_children(index_t n);

    /// <summary>
    /// Finds the leaf node whose bounding box contains the given point.
    /// </summary>
    /// <param name="pt">The point.</param>
    /// <param name="n">The index of the node to begin searching from.
    /// The function will start searching from the root by default.</param>
    /// <returns>The index of the leaf node that contains the point.</returns>
    index_t find_leaf(const vec2& pt, index_t n = 0) const;

    // revisit maybe
    void collect_items(const BoundingBox& bbox,
                       std::vector<ID>& vec, index_t n) const;
};

#endif
