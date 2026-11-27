#pragma once

namespace cmp {

    struct name {
        std::string val;
    };

    struct radius {
        f64 val = 0;
    };

    struct star_system {
        std::vector<entt::entity> stars;
        std::vector<entt::entity> bodies;
        std::vector<entt::entity> spacecraft;
    };

    // not used yet
    struct attract {
        entt::entity attractor = entt::null;
    };

}
