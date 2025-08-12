#ifndef __MOVE_MODULE_H
#define __MOVE_MODULE_H

// Same-directory headers
#include "include.h"
#include "move_tree.h"
#include "orbit_node.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "utils/units.h"

/// <summary>
/// Class MoveModule handles movement behavior and collision detection for all
/// entities in the simulation world (the galaxy). The module operates on internal move
/// objects. The module operates solely on arguments passed into it through the public
/// member functions and requires no references to external modules to operate.
/// </summary>
class MoveModule {
    using idx_t = uint32;
    static constexpr idx_t null = -1;
    static constexpr idx_t FREE = -2;
    static constexpr idx_t NODE = -3;
public:
    MoveModule();

    /// <summary>
    /// Initializes the system.
    /// </summary>
    /// <param name="area">The area to be managed by the move module.</param>
    void initialize(const BoundingBox& area);

    /// <summary>
    /// Runs the system.
    /// </summary>
    void run();

    /// <summary>
    /// Retrieves a move object from the module. A move object contains what type of
    /// entity the object is and its ID in the external module that stores its data.
    /// </summary>
    /// <param name="id">The move ID of the object.</param>
    /// <returns>The move object.</returns>
    move_object get_object(move_ID id) const;

    /// <summary>
    /// Retrieves an object's move state from the module. A move state contains the
    /// current position and velocity of a move object.
    /// </summary>
    /// <param name="id">The ID of the object.</param>
    /// <returns>The move state.</returns>
    const move_state& get_state(move_ID id) const;

    /// <summary>
    /// Creates a new move state for a star system.
    /// </summary>
    /// <param name="id">The ID associated with the star system in the module that
    /// contains its data.</param>
    /// <param name="pos">The position of the system.</param>
    /// <returns>The ID of the new move object.</returns>
    move_ID create_system(ID id, const vec2& pos);

    /// <summary>
    /// Creates a new move state for a star or other static orbital focus.
    /// </summary>
    /// <param name="id">The ID associated with the star in the module that
    /// contains its data, or id::null if the focus is not a star.</param>
    /// <param name="system">The move ID of the star system to which the focus belongs.</param>
    /// <param name="pos">The position of the focus.</param>
    /// <param name="mass">The mass of the focus.</param>
    /// <returns>The ID of the new move object.</returns>
    move_ID create_focus(ID id, move_ID system, const vec2& pos, float mass);

    /// <summary>
    /// Creates a new move state for a planet.
    /// </summary>
    /// <param name="id">The ID associated with the planet in the module that
    /// contains its data.</param>
    /// <param name="system">The move ID of the focus which the planet orbits.</param>
    /// <param name="pos">The initial position of the planet.</param>
    /// <param name="vel">The initial velocity of the planet.</param>
    /// <param name="mass">The mass of the planet.</param>
    /// <returns>The ID of the new move object.</returns>
    move_ID create_planet(ID id, move_ID focus, const vec2& pos, const vec2& vel, float mass);

    /// <summary>
    /// Creates a new move state for a moon.
    /// </summary>
    /// <param name="id">The ID associated with the moon in the module that
    /// contains its data.</param>
    /// <param name="system">The move ID of the planet which the moon orbits.</param>
    /// <param name="pos">The initial position of the moon.</param>
    /// <param name="vel">The initial velocity of the moon.</param>
    /// <param name="mass">The mass of the moon.</param>
    /// <returns>The ID of the new move object.</returns>
    move_ID create_moon(ID id, move_ID planet, const vec2& pos, const vec2& vel, float mass);

    // TODO
    move_ID create_spacecraft();
    // TODO

    /// <summary>
    /// Destroys a move object.
    /// </summary>
    /// <param name="id">The ID of the move object.</param>
    void destroy_object(move_ID id);

    /// <summary>
    /// Retrieves a list of all move objects within a given bounding box.
    /// </summary>
    /// <param name="bbox">The bounding box.</param>
    /// <returns>A vector containing the IDs of all move objects within
    /// the bounding box.</returns>
    std::vector<move_ID> query(const BoundingBox& bbox) const;

    // TEMP
    void test_generate_node(const vec2& pos);
    // TEMP

private:
    // Object info
    struct object_info {
        move_object_type type = NONE;
        ID id = id::null;
        idx_t outer = null;
        idx_t inner = null;
    };
    ds::index_map<move_ID, object_info> _object_info_map;

    // Data storage
    MoveTree _tree;
    std::vector<OrbitNode> _nodes;
    ds::index_map<idx_t, move_state> _free_data;
};

#endif
