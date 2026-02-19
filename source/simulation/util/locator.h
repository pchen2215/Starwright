#ifndef __LOCATOR_H
#define __LOCATOR_H

// =======================================================================================

#include "common/data_structures/quadtree.h"
#include <ezlib/rect.h>
#include <ezlib/thread_pool.h>

namespace sim { class move_packet; }

namespace sim::util {

// =======================================================================================
// locator CLASS DEFINITION
// =======================================================================================

    class locator {
    private: // ==================================================================
        // PRIVATE MEMBER TYPES

        struct node {
            ds::quadtree qtree;
            std::unordered_set<u64> entities;

            /// <summary>
            /// Reconstructs the locator node.
            /// </summary>
            /// <param name="pkt">The move packet to use.</param>
            void reconstruct(const move_packet& pkt);
        };

    public: // ===================================================================
        // PUBLIC MEMBER TYPES

        // An alert used by the locator to move entities in and out of nodes.
        struct alert {
            u64 id; // the ID of the entity moving in/out of the system
            u64 sys_id; // the ID of the system the entity entered/exited
        };

        // =======================================================================
        // CONSTRUCTORS

        // Default constructor
        locator() = default;

        // Delete copy constructor
        locator(const locator&) = delete;

        // Delete move constructor
        locator(locator&&) = delete;

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the locator system on the specified area.
        /// </summary>
        /// <param name="area">The area.</param>
        void init(const ez::rectd area) {
            _node_tree.init(area);
            _nodes.emplace_back();
            _nodes.back().qtree.init(area);
        }

        // =======================================================================
        // NODE INITIALIZATION

        /// <summary>
        /// Adds a node to the locator. Each node organizes entities in a single
        /// star system. Nodes must be initialized before attempting to use them
        /// to organize entities.
        /// </summary>
        /// <param name="id">The ID of the system.</param>
        /// <param name="pos">The position of the system.</param>
        void add_node(const u64 id, const ez::vec2d pos) {
            _node_tree.insert(id, pos);
        }

        /// <summary>
        /// Initializes a node. Nodes must be initialized before attempting to use
        /// them to organize entities. The node should have already been added to
        /// the locator, or else querying the locator will not function correctly.
        /// </summary>
        /// <param name="id">The ID of the system.</param>
        /// <param name="pos">The position of the system.</param>
        void init_node(const u64 id, const ez::vec2d pos) {
            assert(!_id_to_node.contains(id));

            // Register ID-node association
            _id_to_node[id] = _nodes.size();

            // Create node
            const ez::rectd area = { pos.x - 100, pos.y - 100, 200, 200 };
            _nodes.emplace_back();
            _nodes.back().qtree.init(area);
        }

        // =======================================================================
        // UPDATE FUNCTIONALITY

        /// <summary>
        /// Adds an entity to the locator. If no system is provided, the locator
        /// will consider the entity as being located in deep space.
        /// </summary>
        /// <param name="id">The ID of the entity.</param>
        void add_entity(const u64 id) {
            _nodes[0].entities.insert(id);
            _entity_to_node[id] = 0;
        }

        /// <summary>
        /// Adds an entity to the locator. If no system is provided, the locator
        /// will consider the entity as being located in deep space.
        /// </summary>
        /// <param name="id">The ID of the entity.</param>
        /// <param name="sys">The ID of the system that the entity is currently
        /// located in.</param>
        void add_entity(const u64 id, const u64 sys) {
            assert(_id_to_node.contains(sys));
            const u32 n = _id_to_node[sys];
            _nodes[n].entities.insert(id);
            _entity_to_node[id] = n;
        }

        /// <summary>
        /// Removes an entity from the locator.
        /// </summary>
        /// <param name="id">The ID of the entity.</param>
        void remove_entity(const u64 id) {
            _nodes[_id_to_node[id]].entities.erase(id);
            _id_to_node.erase(id);
        }

        /// <summary>
        /// Notifies the locator about an entity that left or entered a system
        /// since the last update cycle.
        /// </summary>
        /// <param name="a">The alert.</param>
        void notify(const alert a) {
            assert(_entity_to_node.contains(a.id));
            assert(_id_to_node.contains(a.sys_id));
            node& indicated = _nodes[_entity_to_node[a.id]];

            // Leaving system
            if (indicated.entities.contains(a.id)) {
                indicated.entities.erase(a.id);
                _nodes[0].entities.insert(a.id);

            // Entering system
            } else {
                assert(_nodes[0].entities.contains(a.id));
                indicated.entities.insert(a.id);
                _nodes[0].entities.erase(a.id);
            }
        }

        /// <summary>
        /// Updates the internal state of the locator to the current simulation
        /// state.
        /// </summary>
        /// <param name="pkt">The move packet to use.</param>
        /// <param name="tp">A pointer to the thread pool to use for processing,
        /// or nullptr if all processing should be single-threaded.</param>
        void update(const move_packet& pkt, ez::thread_pool* const tp);

        // =======================================================================
        // QUERY FUNCTIONALITY

        /// <summary>
        /// Queries the locator for all entities within the specified box.
        /// </summary>
        /// <param name="bbox">The bounding box.</param>
        /// <returns>A reference to a vector containing the ID of all systems
        /// inside the bounding box. The contents are not guarantee to remain
        /// stable after the locator is queried again.</returns>
        const std::vector<u64>& query(const ez::rectd bbox) const {
            static std::vector<u64> buffer;
            buffer.clear();

            // Collect entities in deep space
            _nodes[0].qtree.query(bbox, buffer);

            // Collect entities in nodes
            for (const u64 id: query_shallow(bbox)) {
                const auto it = _id_to_node.find(id);
                if (it != _id_to_node.cend()) {
                    _nodes[it->second].qtree.query(bbox, buffer);
                } else buffer.push_back(id);
            }

            // Return
            return buffer;
        }

        /// <summary>
        /// Queries the locator for all systems within the specified box.
        /// </summary>
        /// <param name="bbox">The bounding box.</param>
        /// <returns>A reference to a vector containing the ID of all systems
        /// inside the bounding box. The contents are not guarantee to remain
        /// stable after the locator is queried again.</returns>
        const std::vector<u64>& query_shallow(const ez::rectd bbox) const {
            static std::vector<u64> buffer;
            buffer.clear();
            _node_tree.query(bbox, buffer);
            return buffer;
        }

        // =======================================================================
        // ASSIGNMENT OPERATORS

        // Delete copy assignment operator
        locator& operator=(const locator&) = delete;

        // Delete move assignment operator
        locator& operator=(locator&&) = delete;

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // Data structures
        ds::quadtree _node_tree;
        std::vector<node> _nodes;

        // Utility maps
        std::unordered_map<u64, u32> _id_to_node;
        std::unordered_map<u64, u32> _entity_to_node;

    };

}

// =======================================================================================
#endif
