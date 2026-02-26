#ifndef __QUADTREE_H
#define __QUADTREE_H

#include <exl/rect.h>

namespace ds {

    class quadtree {
    private: // ==================================================================
        // PRIVATE MEMBERS

        static constexpr u32 INIT_CAP = 8;
        static constexpr u32 NODE_CAP = 32; // max # of items per node

        struct treenode {
            u32 children = exl::U32_MAX;
            u32 items = exl::U32_MAX;
            u32 num_items = 0;
        };

        struct listnode {
            exl::vec2d pos;
            u64 id = exl::U32_MAX;
            u32 next = exl::U32_MAX;
        };

        using quad = u32;
        static constexpr quad TL = 0;
        static constexpr quad TR = 1;
        static constexpr quad BR = 2;
        static constexpr quad BL = 3;

    public: // ===================================================================
        // CONSTRUCTORS AND DESTRUCTOR

        // Default constructor
        quadtree():
            _list_pool(nullptr), _alloc(0), _size(0) {
            _nodes.emplace_back();
        }

        // Delete copy constructor
        quadtree(const quadtree&) = delete;

        // Move constructor
        quadtree(quadtree&& qt) noexcept:
            _area(qt._area), _nodes(std::move(qt._nodes)),
            _list_pool(qt._list_pool), _alloc(qt._alloc), _size(qt._size) {

            // Reset other quadtree to empty state
            qt._list_pool = nullptr;
            qt._alloc = qt._size = 0;
        }

        // Value constructor
        quadtree(const exl::rectd area):
            _area(area), _list_pool(nullptr), _alloc(0), _size(0) {
            _nodes.emplace_back();
        }

        // Destructor
        ~quadtree();

        // =======================================================================
        // TREE EDITING

        /// <summary>
        /// Initializes the quadtree over the specified area. The quadtree should
        /// be empty.
        /// </summary>
        /// <param name="area">The area.</param>
        void init(const exl::rectd area) {
            assert(_nodes.size() == 1 && _size == 0);
            _area = area;
        }

        /// <summary>
        /// Clears all items from the quadtree. 
        /// </summary>
        void clear() {
            _nodes.clear();
            _nodes.emplace_back();
            _size = 0;
        }

        /// <summary>
        /// Inserts an item into the quadtree.
        /// </summary>
        /// <param name="id">The ID of the item.</param>
        /// <param name="pos">The position of the item.</param>
        void insert(const u64 id, const exl::vec2d pos) {
            assert(exl::contains(_area, pos));

            // Allocate node on list pool
            if (_size == _alloc) {
                const u32 cap = _alloc == 0 ? INIT_CAP : _alloc + (_alloc >> 1);
                lp_expand(cap);
            }
            const u32 i = _size++;
            _list_pool[i].pos = pos;
            _list_pool[i].id = id;
            _list_pool[i].next = exl::U32_MAX;

            // Find tree node to insert at
            exl::rectd bounds = _area;
            exl::vec2d c = exl::rect_center(bounds);
            u32 n = 0;
            while (_nodes[n].children != exl::U32_MAX) {
                const quad q = choose_quad(c, pos);
                bounds = exl::rect_split4(bounds)[q];
                c = exl::rect_center(bounds);
                n = _nodes[n].children + q;
            }

            // Insert to node
            _nodes[n].items = lp_prepend(_nodes[n].items, i);
            _nodes[n].num_items++;
            if (_nodes[n].num_items > NODE_CAP) {
                split_leaf(n, c);
            }
        }

        // =======================================================================
        // TREE QUERYING

        /// <summary>
        /// Returns the area organized by the quadtree.
        /// </summary>
        /// <returns>The area.</returns>
        exl::rectd area() const {
            return _area;
        }

        /// <summary>
        /// Queries the quadtree for all contained items in the specified bounding
        /// box.
        /// </summary>
        /// <param name="bbox">The bounding box.</param>
        /// <param name="buffer">A buffer to store the results into.</param>
        void query(const exl::rectd bbox, std::vector<u64>& buffer) const {
            _to_visit.clear();

            // Traverse tree
            _to_visit.emplace_back(0, _area);
            while (!_to_visit.empty()) {
                const treenode& node = _nodes[_to_visit.back().first];
                const exl::rectd bounds = _to_visit.back().second;
                _to_visit.pop_back();

                // Descend tree until reaching appropriate leaf node
                if (node.children != exl::U32_MAX) {
                    const auto quads = exl::rect_split4(bounds);
                    for (u8 i = 0; i < 4; i++) {
                        if (exl::contains(quads[i], bbox) ||
                            exl::contains(bbox, quads[i]) ||
                            exl::intersects(bbox, quads[i])) {
                            _to_visit.emplace_back(node.children + i, quads[i]);
                        }
                    }

                } else { // Check leaf node item list linearly
                    u32 i = node.items;
                    while (i != exl::U32_MAX) {
                        if (exl::contains(bbox, _list_pool[i].pos)) {
                            buffer.push_back(_list_pool[i].id);
                        }
                        i = _list_pool[i].next;
                    }
                }
            }
        }

        // =======================================================================
        // ASSIGNMENT OPERATORS

        // Delete copy assignment operator
        quadtree& operator=(const quadtree&) = delete;

        // Delete move assignment operator
        quadtree& operator=(quadtree&&) = delete;

    private: // ==================================================================
        // PRIVATE DATA MEMBERS
        
        // Tree structure
        exl::rectd _area;
        std::vector<treenode> _nodes;

        // List pool
        listnode* _list_pool;
        u32 _alloc;
        u32 _size;

        // Mutable buffer
        mutable std::vector<std::pair<u64, exl::rectd>> _to_visit;

        // =======================================================================
        // TREE OPERATIONS

        /// <summary>
        /// Choose which quad to descend into while traversing the tree.
        /// </summary>
        /// <param name="c">The center of the parent quad.</param>
        /// <param name="pos">The position.</param>
        /// <returns>Which child quad the point belongs to.</returns>
        static quad choose_quad(const exl::vec2d c, const exl::vec2d pos) {
            if (pos.x <= c.x) {
                return pos.y < c.y ? BL : TL;
            } else return pos.y < c.y ? BR : TR;
        }

        /// <summary>
        /// Splits a leaf node into four child nodes. The child nodes will inherit
        /// all items contained by the parent node.
        /// </summary>
        /// <param name="n">The index of the node to split.</param>
        /// <param name="c">The center point of the node's bounding rect.</param>
        void split_leaf(const u32 n, const exl::vec2d c) {
            assert(_nodes[n].children == exl::U32_MAX);

            // Allocate children
            _nodes[n].children = _nodes.size();
            for (u8 i = 0; i < 4; i++) {
                _nodes.emplace_back();
            }

            // Redistribute items to children
            u32 i = _nodes[n].items;
            while (i != exl::U32_MAX) {
                const u32 next = _list_pool[i].next;
                const quad q = choose_quad(c, _list_pool[i].pos);
                treenode& child = _nodes[_nodes[n].children + q];
                child.items = lp_prepend(child.items, i);
                child.num_items++;
                i = next;
            }

            // Finalize
            _nodes[n].items = exl::U32_MAX;
            _nodes[n].num_items = 0;
        }

        // =======================================================================
        // LIST POOL OPERATIONS

        /// <summary>
        /// Reallocates the list pool to a larger memory block.
        /// </summary>
        /// <param name="cap">The new capacity of the list pool.</param>
        void lp_expand(const u32 cap);

        /// <summary>
        /// Prepends a node to a list in the list pool.
        /// </summary>
        /// <param name="list">The list.</param>
        /// <param name="n">The index of the node to prepend.</param>
        /// <returns>The new head of the list.</returns>
        u32 lp_prepend(const u32 list, const u32 n) {
            _list_pool[n].next = list;
            return n;
        }

    };

}

// =======================================================================================
#endif
