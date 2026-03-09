#include "view.h"
#include "core.h"

// =======================================================================================

const sdat::move& sim::view::query_move(const u64 id) const {
    return _inst._move_pkg[id];
}

// =======================================================================================

const std::vector<u64>& sim::view::query_map(const exl::rectd area) const {
    static std::vector<u64> buf;
    buf.clear();
    _inst._loc_tree.query(area, buf);
    return buf;
}

// =======================================================================================

const std::vector<u64>& sim::view::query_map_shallow(exl::rectd bounds) const {
    static std::vector<u64> buf;
    buf.clear();
    _inst._loc_tree.query_nodes(bounds, buf);
    _inst._loc_tree.query_node(exl::U64_MAX, bounds, buf);
    return buf;
}

obj_type sim::view::query_object_type(u64 obj) const {
    // TEMP this entire logic is hardcoded for the demo galaxy
    obj %= 27;
    if (obj == 0) { return obj_type::STAR; }
    if (obj == 1 || obj == 2 || obj == 3 ||
        obj == 5 || obj == 6 || obj == 11 ||
        obj == 19 || obj == 25) { return obj_type::PLANET; }
    return obj_type::MOON;
    // TEMP
}

std::string sim::view::query_object_name(u64 obj) const {
    // TEMP this entire logic is hardcoded for the demo galaxy
    static std::vector<std::string> NAMES = {
        "Sol",
        "Mercury",
        "Venus",
        "Earth", "Luna",
        "Mars",
        "Jupiter", "Io", "Europa", "Ganymede", "Callisto",
        "Saturn", "Mimas", "Enceladus", "Tethys", "Dione", "Rhea", "Titan", "Iapetus",
        "Uranus", "Miranda", "Ariel", "Umbriel", "Titania", "Oberon",
        "Neptune", "Triton"
    };
    return NAMES[obj % 27];
    // TEMP
}

// TEMP
f64 sim::view::query_object_size(u64 obj) const {
    static std::vector<f64> SIZES = {
        // Sol
        695700,
        // Mercury
        2439.7,
        // Venus
        6051.8,
        // Earth system
        6378.1, 1737.4,
        // Mars
        3389.5,
        // Jupiter system
        69911.0, 1821.6, 1560.8, 2634.1, 2410.3,
        // Saturn system
        58232.0, 198.2, 252.1, 531.0, 563.0, 764.0, 2574.7, 734.5,
        // Uranus system
        25559.0, 235.8, 578.9, 584.7, 788.9, 761.4,
        // Neptune system
        24622.0, 1353.4
    };
    static bool ADJUSTED = false;
    if (!ADJUSTED) {
        for (f64& size: SIZES) { size = units::km_to_au(size); }
        ADJUSTED = true;
    }
    return SIZES[obj % 27];
}
// TEMP

sd::Timestamp sim::view::query_timestamp() const { return sd::Timestamp(_inst._ticks); }
