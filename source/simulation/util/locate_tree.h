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
            u64 id = exl::U64_MAX;
            ds::quadtree qtree;
            std::vector<u64> entities;

            /// <summary>
            /// Reconstructs the locate_tree node.
            /// </summary>
            /// <param name="pkg">The move package to use.</param>
            void reconstruct(const move_package& pkg);
        };

    public: // ===================================================================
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
        /// Updates the internal state of the locate_tree to match the current
        /// simulation state.
        /// </summary>
        /// <param name="pkg">The move package to use.</param>
        /// <param name="tp">A pointer to the thread pool to use for processing,
        /// or nullptr if all processing should be single-threaded.</param>
        void update(const move_package& pkg, exl::thread_pool* const tp);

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
            auto it = std::find(entities.begin(), entities.end(), id);
            *it = entities.back();
            entities.pop_back();
            _id_to_node.erase(id);
        }

        /// <summary>
        /// Notifies the locate_tree about an entity starting a FTL jump from the
        /// specified system.
        /// </summary>
        /// <param name="id">The move package ID of the entity.</param>
        void notify_ftl_depart(const u64 id) {
            assert(_entity_to_node.contains(id) && _entity_to_node[id] != 0);
            const u32 n = _entity_to_node[id];
            {
                std::vector<u64>& entities = _nodes[n].entities;
                auto it = std::find(entities.begin(), entities.end(), id);
                *it = entities.back();
                entities.pop_back();
            }
            _nodes[0].entities.push_back(id);
            _entity_to_node[id] = 0;
        }

        /// <summary>
        /// Notifies the locate_tree about an entity exiting a FTL jump to the
        /// specified system.
        /// </summary>
        /// <param name="id">The move package ID of the entity.</param>
        /// <param name="sys">The move package ID of the system.</param>
        void notify_ftl_arrive(const u64 id, const u64 sys) {
            assert(_entity_to_node.contains(id) && _entity_to_node[id] == 0);
            {
                std::vector<u64>& entities = _nodes[0].entities;
                auto it = std::find(entities.begin(), entities.end(), id);
                *it = entities.back();
                entities.pop_back();
            }
            const u32 n = _id_to_node[sys];
            _nodes[n].entities.push_back(id);
            _entity_to_node[id] = n;
        }

        // =======================================================================
        // QUERY FUNCTIONALITY

        /// <summary>
        /// Returns the system that contains the given position, or exl::U64_MAX
        /// if the position is in deep space.
        /// </summary>
        /// <param name="pos">The position.</param>
        /// <returns>The move package ID of the system, or exl::U64_MAX.</returns>
        u64 locate(const exl::vec2d pos) const;

        /// <summary>
        /// Returns the system that contains the given entity, or exl::U64_MAX if
        /// the entity is in deep space.
        /// </summary>
        /// <param name="id">The move package ID of the entity.</param>
        /// <returns>The move package ID of the system, or exl::U64_MAX.</returns>
        u64 locate(const u64 id) const {
            const u64 n = _entity_to_node.at(id);
            return n == 0 ? exl::U64_MAX : _nodes[n].id;
        }

        /// <summary>
        /// Queries the locate_tree for all entities within the specified box.
        /// </summary>
        /// <param name="bbox">The bounding box.</param>
        /// <param name="buf">A buffer to store the results into.</param>
        void query(const exl::rectd bbox, std::vector<u64>& buf) const {
            u64 i = buf.size();

            // Collect entities in nodes
            query_nodes(bbox, buf);
            const u64 size = buf.size();
            while (i < size) {
                auto it = _id_to_node.find(buf[i]);
                if (it != _id_to_node.cend()) {
                    _nodes[it->second].qtree.query(bbox, buf);
                    buf[i] = buf.back();
                    buf.pop_back();
                }
                i++;
            }

            // Collect entities in deep space
            _nodes[0].qtree.query(bbox, buf);
        }

        /// <summary>
        /// Queries the locate_tree for all systems within the specified box.
        /// </summary>
        /// <param name="bbox">The bounding box.</param>
        /// <param name="buf">A buffer to store the results into.</param>
        void query_nodes(const exl::rectd bbox, std::vector<u64>& buf) const;

        /// <summary>
        /// Queries for all entities in the specified system.
        /// </summary>
        /// <param name="sys">The move package ID of the system, or exl::U64_MAX
        /// to query for entities in deep space.</param>
        /// <param name="buf">A buffer to store the results into.</param>
        void query_node(const u64 sys, std::vector<u64>& buf) const {
            const u64 n = sys == exl::U64_MAX ? 0 : _id_to_node.at(sys);
            for (const u64 id: _nodes[n].entities) {
                buf.push_back(id);
            }
        }

        /// <summary>
        /// Queries for all entities in the specified system within the specified
        /// box.
        /// </summary>
        /// <param name="sys">The move package ID of the system, or exl::U64_MAX
        /// to query for entities in deep space.</param>
        /// <param name="bbox">The bounding box.</param>
        /// <param name="buf">A buffer to store the results into.</param>
        void query_node(const u64 sys, const exl::rectd bbox,
                        std::vector<u64>& buf) const {
            const u64 n = sys == exl::U64_MAX ? 0 : _id_to_node.at(sys);
            _nodes[n].qtree.query(bbox, buf);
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
