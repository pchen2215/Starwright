#include "locate_tree.h"
#include "common/constants/async_constants.h"
#include "common/constants/space_constants.h"
#include "simulation/packages/move_package.h"

using namespace sim::util;

// =======================================================================================

void locate_tree::node::reconstruct(const move_package& pkg) {
    qtree.clear();
    for (const u64 e: entities) {
        qtree.insert(e, pkg[e].pos);
    }
}

// =======================================================================================

void locate_tree::init_node(const u64 id, const exl::vec2d pos) {
    assert(!_id_to_node.contains(id));

    // Register ID-node association
    _id_to_node[id] = _nodes.size();

    // Create node
    _nodes.emplace_back(id);
    const exl::rectd area = { pos.x - SYSTEM_RADIUS, pos.y - SYSTEM_RADIUS,
                              SYSTEM_DIAMETER, SYSTEM_DIAMETER };
    _nodes.back().qtree.init(area);
}

// =======================================================================================

void locate_tree::update(const move_package& pkg, exl::thread_pool* const tp) {
    if (_nodes.empty()) { return; }

    // Process on thread pool if one was provided
    if (tp) {
        const u32 c_count = tp->num_workers() * TH_FACTOR_LOCATE_TREE_UPDATE;
        const u32 c_size = _nodes.size() / c_count;
        exl::parallel_for_each(*tp, _nodes, c_size, [&pkg](node& n) {
            n.reconstruct(pkg);
        });

    // Process on single thread if no thread pool was provided
    } else for (node& n: _nodes) {
        n.reconstruct(pkg);
    }
}

// =======================================================================================

u64 locate_tree::locate(const exl::vec2d pos) const {
    thread_local std::vector<u64> buf = { exl::U64_MAX };
    buf.resize(1);
    const exl::rectd area = { pos.x - SYSTEM_RADIUS, pos.y - SYSTEM_RADIUS,
                              SYSTEM_DIAMETER, SYSTEM_DIAMETER };
    query_nodes(area, buf);
    return buf.back();
}

// =======================================================================================

void locate_tree::query_nodes(exl::rectd bbox, std::vector<u64>& buf) const {
    bbox.x -= SYSTEM_RADIUS;
    bbox.y -= SYSTEM_RADIUS;
    bbox.w += SYSTEM_RADIUS;
    bbox.h += SYSTEM_RADIUS;
    _node_tree.query(bbox, buf);
}

// =======================================================================================
