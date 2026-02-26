#ifndef __LOCATE_TREE_H
#define __LOCATE_TREE_H

// =======================================================================================

#include "common/data_structures/quadtree.h"
#include <exl/rect.h>
#include <exl/thread_pool.h>

namespace sim { class move_package; }

namespace sim::util {

// =======================================================================================
// locate_tree CLASS DEFINITION
// =======================================================================================

    class locate_tree {
    private: // ==================================================================
        // PRIVATE MEMBER TYPES

        struct node {
            ds::quadtree qtree;
            std::vector<u64> entities;

            /// <summary>
            /// Reconstructs the locate_tree node.
            /// </summary>
            /// <param name="pkg">The move package to use.</param>
            void reconstruct(const move_package& pkg);
        };

    public: // ===================================================================
        // PUBLIC MEMBER TYPES

        // An alert used by the locate_tree to move entities in and out of nodes.
        struct alert {
            u64 id; // the ID of the entity moving in/out of the system
            u64 sys_id; // the ID of the system the entity entered/exited
        };

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the locate_tree system on the specified area.
        /// </summary>
        /// <param name="area">The area.</param>
        void init(const exl::rectd area) {
            _node_tree.init(area);
            _nodes.emplace_back();
            _nodes.back().qtree.init(area);
        }

        // =======================================================================
        // NODE INITIALIZATION

        /// <summary>
        /// Adds a node to the locate_tree. Each node organizes entities in a
        /// single star system. Nodes must be initialized before attempting to use
        /// them to organize entities.
        /// </summary>
        /// <param name="id">The ID of the system.</param>
        /// <param name="pos">The position of the system.</param>
        void add_node(const u64 id, const exl::vec2d pos) {
            _node_tree.insert(id, pos);
        }

        /// <summary>
        /// Initializes a node. Nodes must be initialized before attempting to use
        /// them to organize entities. The node should have already been added to
        /// the locate_tree, or else querying the locate_tree will not function
        /// correctly.
        /// </summary>
        /// <param name="id">The ID of the system.</param>
        /// <param name="pos">The position of the system.</param>
        void init_node(const u64 id, const exl::vec2d pos);

        // =======================================================================
        // UPDATE FUNCTIONALITY

        /// <summary>
        /// Adds an entity to the locate_tree. If no system is provided, the
        /// locate_tree will consider the entity as being located in deep space.
        /// </summary>
        /// <param name="id">The ID of the entity.</param>
        void add_entity(const u64 id) {
            _nodes[0].entities.push_back(id);
            _entity_to_node[id] = 0;
        }

        /// <summary>
        /// Adds an entity to the locate_tree. If no system is provided, the
        /// locate_tree will consider the entity as being located in deep space.
        /// </summary>
        /// <param name="id">The ID of the entity.</param>
        /// <param name="sys">The ID of the system that the entity is currently
        /// located in.</param>
        void add_entity(const u64 id, const u64 sys) {
            assert(_id_to_node.contains(sys));
            const u32 n = _id_to_node[sys];
            _nodes[n].entities.push_back(id);
            _entity_to_node[id] = n;
        }

        /// <summary>
        /// Removes an entity from the locate_tree.
        /// </summary>
        /// <param name="id">The ID of the entity.</param>
        void remove_entity(const u64 id) {
            std::vector<u64>& entities = _nodes[_id_to_node[id]].entities;
            for (u32 i = 0; i < entities.size(); i++) {
                if (entities[i] == id) {
                    entities[i] = entities.back();
                    entities.pop_back();
                    break;
                }
            }
            _id_to_node.erase(id);
        }

        /// <summary>
        /// Notifies the locate_tree about an entity that left or entered a system
        /// since the last update cycle. The entity and system must already be
        /// added and initialized in the locate_tree.
        /// </summary>
        /// <param name="a">The alert.</param>
        void notify(const alert a) {
            const u32 n = _id_to_node[a.sys_id];

            // Update internals
            const u32 n_old = _entity_to_node[a.id];
            const u32 n_new = n_old == n ? 0 : n;
            {
                std::vector<u64>& entities = _nodes[n_old].entities;
                for (u32 i = 0; i < entities.size(); i++) {
                    if (entities[i] == a.id) {
                        entities[i] = entities.back();
                        entities.pop_back();
                        break;
                    }
                }
            }
            _nodes[n_new].entities.push_back(a.id);
            _entity_to_node[a.id] = n_new;
        }

        /// <summary>
        /// Updates the internal state of the locate_tree to match the current
        /// simulation state.
        /// </summary>
        /// <param name="pkg">The move package to use.</param>
        /// <param name="tp">A pointer to the thread pool to use for processing,
        /// or nullptr if all processing should be single-threaded.</param>
        void update(const move_package& pkg, exl::thread_pool* const tp);

        // =======================================================================
        // QUERY FUNCTIONALITY

        /// <summary>
        /// Queries the locate_tree for all entities within the specified box.
        /// </summary>
        /// <param name="bbox">The bounding box.</param>
        /// <param name="buffer">A buffer to store the results into. The buffer
        /// must be empty upon calling this function.</param>
        void query(const exl::rectd bbox, std::vector<u64>& buffer) const {
            assert(buffer.empty());

            // Collect entities in nodes
            query_shallow(bbox, buffer);
            {
                const u64 size = buffer.size();
                for (u64 i = 0; i < size; i++) {
                    auto it = _id_to_node.find(buffer[i]);
                    if (it != _id_to_node.cend()) {
                        _nodes[it->second].qtree.query(bbox, buffer);
                        buffer[i] = buffer.back();
                        buffer.pop_back();
                    }
                }
            }

            // Collect entities in deep space
            _nodes[0].qtree.query(bbox, buffer);
        }

        /// <summary>
        /// Queries the locate_tree for all systems within the specified box.
        /// </summary>
        /// <param name="bbox">The bounding box.</param>
        /// <param name="buffer">A buffer to store the results into.</param>
        void query_shallow(const exl::rectd bbox, std::vector<u64>& buffer) const {
            _node_tree.query(bbox, buffer);
        }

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
