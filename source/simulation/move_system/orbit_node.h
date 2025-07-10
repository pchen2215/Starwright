#ifndef __ORBIT_NODE_H
#define __ORBIT_NODE_H

// Same-directory headers
#include "include.h"

constexpr int ORBIT_NODE_FOCI_LIMIT = 8;

class OrbitNode {
public:
    using index_t = uint8;
    static inline const index_t null = -1;
    OrbitNode();

    /// <summary>
    /// Processes movement updates for the node.
    /// </summary>
    void process();

    /// <summary>
    /// Retrieves the move component of the node.
    /// </summary>
    /// <returns>The move component of the node.</returns>
    move_component& component();

    /// <summary>
    /// Retrieves the move component of the node.
    /// </summary>
    /// <returns>The move component of the node.</returns>
    const move_component& component() const;

    /// <summary>
    /// Setter for the move component of the node.
    /// </summary>
    /// <param name="move">The move component of the node.
    /// The velocity portion of the component should be (0, 0).</param>
    void set_component(const move_component& move);

    /// <summary>
    /// Retrieves the move ID of the node.
    /// </summary>
    /// <returns>The move ID of the node.</returns>
    moveID id() const;

    /// <summary>
    /// Setter for the move ID of the node.
    /// </summary>
    /// <param name="id">The move ID of the node.</param>
    void set_id(moveID id);

    /// <summary>
    /// Allocates internal space for a given set of orbit bodies.
    /// This function must be called before setting data for bodies handled
    /// by the node.
    /// </summary>
    /// <param name="planets">The number of planets in the node.</param>
    /// <param name="moons">The number of moons in the node.</param>
    void allocate(int planets, int moons);

    /// <summary>
    /// Sets data for a focus in the node.
    /// </summary>
    /// <param name="pos">The position of the focus.</param>
    /// <param name="mass">The mass of the focus.</param>
    /// <returns>The internal index of the focus in the node.</returns>
    index_t set_focus(const vec2& pos, float mass);

    /// <summary>
    /// Sets data for a planet in the node.
    /// Planets of the same focus must be set in immediate sequential order.
    /// For example, calling set_planet(1, ...), set_planet(2, ...), set_planet(1, ...)
    /// will result in an error. Calling this function after any function call of
    /// set_moon() is also an error.
    /// </summary>
    /// <param name="focus">The index of the focus that the planet orbits.</param>
    /// <param name="move">The move component of the planet.</param>
    /// <param name="mass">The mass of the planet.</param>
    /// <returns>The internal index of the planet in the node.</returns>
    index_t set_planet(index_t focus, const move_component& move, float mass);

    /// <summary>
    /// Sets data for a moon in the node.
    /// Moons of the same planet must be set in immediate sequential order.
    /// For example, calling set_moon(1, ...), set_moon(2, ...), set_moon(1, ...)
    /// will result in an error. Calling this function before any function call of
    /// set_planet() is also an error.
    /// </summary>
    /// <param name="planet">The index of the planet that the moon orbits.</param>
    /// <param name="move">The move component of the moon.</param>
    /// <returns>The internal index of the moon in the node.</returns>
    index_t set_moon(index_t planet, const move_component& move);

    /// <summary>
    /// Retrieves the most recent delta-v tick of a planet or moon.
    /// </summary>
    /// <param name="i">The index of the body.</param>
    /// <returns>The move recent delta-v vector of the body.</returns>
    const vec2& get_delta_v(index_t i) const;

    // Subscript Operator
    move_component& operator[](index_t i);
    const move_component& operator[](index_t i) const;

private:
    move_component _component;
    moveID _id;
    index_t _foci_end;
    index_t _planets_end;
    index_t _moons_end;

    struct foci_data {
        vec2 position;
        float mass = -1.0f;
        index_t children_begin = null;
        index_t children_end = null;
    };
    std::array<foci_data, ORBIT_NODE_FOCI_LIMIT> _foci;

    struct body_data {
        move_component move;
        vec2 delta_v;
        float mass = -1.0f;
        index_t children_begin = null;
        index_t children_end = null;
    };
    std::vector<body_data> _data;
};

#endif
