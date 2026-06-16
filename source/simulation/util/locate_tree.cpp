#include "locate_tree.h"
#include "common/constants/async_constants.h"
#include "common/constants/space_constants.h"
#include "simulation/packages/move_package.h"
#include <execution>

using namespace sim::util;

// =======================================================================================

void locate_tree::node::reconstruct(const move_package& pkg) {
    qtree.clear();
    for (const u64 e: entities) {
        qtree.insert(e, pkg[e].pos);
    }
}

// =======================================================================================

void locate_tree::init_node(const u64 id, const mat::vec2d pos) {
    assert(!_id_to_node.contains(id));

    // Register ID-node association
    _id_to_node[id] = _nodes.size();

    // Create node
    _nodes.emplace_back(id);
    const mat::rectd area = { pos.x - SYSTEM_RADIUS, pos.y - SYSTEM_RADIUS,
                              SYSTEM_DIAMETER, SYSTEM_DIAMETER };
    _nodes.back().qtree.init(area);
}

// =======================================================================================

void locate_tree::update(const move_package& pkg) {
    auto func = [&pkg](node& n) {
        n.reconstruct(pkg);
    };
    std::for_each(std::execution::par, _nodes.begin(), _nodes.end(), func);
}

// =======================================================================================

u64 locate_tree::locate(const mat::vec2d pos) const {
    thread_local std::vector<u64> buf = { U64_MAX };
    buf.resize(1);
    const mat::rectd area = { pos.x - SYSTEM_RADIUS, pos.y - SYSTEM_RADIUS,
                              SYSTEM_DIAMETER, SYSTEM_DIAMETER };
    query_nodes(area, buf);
    return buf.back();
}

// =======================================================================================

void locate_tree::query_nodes(mat::rectd bbox, std::vector<u64>& buf) const {
    static constexpr mat::vec2d offset = { SYSTEM_RADIUS, SYSTEM_RADIUS };
    bbox = mat::rectd(bbox.bl() - offset, bbox.tr() + offset);
    _node_tree.query(bbox, buf);
}

// =======================================================================================
