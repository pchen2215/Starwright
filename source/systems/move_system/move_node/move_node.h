#ifndef __MOVE_NODE_H
#define __MOVE_NODE_H

#include "components/move.h"
#include "systems/id.h"
#include "utils/spatial/vec2.h"

static inline constexpr int MAX_KEPLER_BODIES = 50;

class MoveNode {
public:
    using index_t = uint32_t;
    MoveNode();

    /// <summary>
    /// Processes movement updates for the node.
    /// </summary>
    void process();

    // Subscript Operator
    component::move& operator[](index_t i);
    const component::move& operator[](index_t i) const;

private:
    // Data storage
    std::vector<component::move> _data;
    std::vector<ID> _to_id;
    
    // Kepler body movement control
    struct kepler_data {
        vec2 delta_v;
        float mass = 0.0f;
        uint16_t children_begin = 0;
        uint16_t children_end = 0;
    };
    std::array<kepler_data, MAX_KEPLER_BODIES> _kepler_data;
    uint16_t _l0_end, _l1_end, _l2_end;
};

#endif
