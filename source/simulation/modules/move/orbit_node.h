#ifndef __ORBIT_NODE_H
#define __ORBIT_NODE_H

// Same-directory headers
#include "include.h"

/// <summary>
/// Class OrbitNode holds move state for all move objects in a single orbital
/// system (all stars, planets, moons, and spacecraft in either a single-star
/// system or a P-type multiple-star system). It is optimized to process and
/// apply gravitational acceleration for all controlled objects.
/// </summary>
class OrbitNode {
public:
    using idx_t = uint16;
    static constexpr idx_t null = -1;

    // Construction
    OrbitNode() = delete;
    OrbitNode(const vec2& pos);

    /// <summary>
    /// Processes movement updates for the node.
    /// </summary>
    void process();

    /// <summary>
    /// Retrieves the move state of the node.
    /// </summary>
    /// <returns>The move state of the node.</returns>
    const move_state& state() const;

    /// <summary>
    /// Adds a star to the node. All stars must be added before any
    /// planets or moons are added.
    /// </summary>
    /// <param name="pos">The position of the star.</param>
    /// <param name="mass">The mass of the star.</param>
    /// <returns>The internal index of the star's move state.</returns>
    idx_t add_star(const vec2& pos, float mass);

    /// <summary>
    /// Adds a planet to the node. All planets must be added before any
    /// moons are added. All planets will orbit the central point of the node.
    /// </summary>
    /// <param name="focus">The internal index of the focus that the
    /// planet orbits.</param>
    /// <param name="pos">The initial position of the planet.</param>
    /// <param name="vel">The initial velocity of the planet.</param>
    /// <param name="mass">The mass of the planet.</param>
    /// <returns>The internal index of the planet's move state.</returns>
    idx_t add_planet(const vec2& pos, const vec2& vel, float mass);

    /// <summary>
    /// Adds a moon to the node. Moons must be added after all foci and planets
    /// have been added. Moons orbiting the same planet must be added consecutively
    /// without interruption.
    /// </summary>
    /// <param name="planet">The internal index of the planet that the
    /// moon orbits.</param>
    /// <param name="pos">The initial position of the moon.</param>
    /// <param name="vel">The initial velocity of the moon.</param>
    /// <param name="mass">The mass of the moon.</param>
    /// <returns>The internal index of the moon's move state.</returns>
    idx_t add_moon(idx_t planet, const vec2& pos, const vec2& vel, float mass);

    /// <summary>
    /// Retrieves the most recent delta-v tick of a planet or moon.
    /// </summary>
    /// <param name="i">The index of the body.</param>
    /// <returns>The move recent delta-v vector of the body.</returns>
    const vec2& get_delta_v(idx_t idx) const;

    // Subscript Operator
    move_state& operator[](idx_t idx);
    const move_state& operator[](idx_t idx) const;

private:
    // Node data
    move_state _state;
    idx_t _stars_end;
    idx_t _planets_end;
    float _mass;

    // Data storage
    struct body_data {
        move_state state;
        vec2 delta_v;
        float mass = -1.0f;
        idx_t children_begin = null;
        idx_t children_end = null;
    };
    std::vector<body_data> _data;
};

#endif
