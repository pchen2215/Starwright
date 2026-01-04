#ifndef __INSPECTOR_H
#define __INSPECTOR_H

// Higher-level headers
#include "common/math/rect.h"
#include "common/math/vec2.h"
#include "statedata/timestamp.h"

// Forward declarations
class Simulation;

// TEMP
enum class obj_type {
    STAR, PLANET, MOON
};
// TEMP

/// <summary>
/// Inspector provides the sole public interface for querying data
/// from the simulation.
/// </summary>
class Inspector {
public:
    Inspector();
    Inspector(const Simulation& simulation);

    /// <summary>
    /// Attaches the inspector to a simulation.
    /// If the inspector is already attached to another simulation,
    /// it will be detached from that simulation first.
    /// </summary>
    /// <param name="simulation">The simulation.</param>
    void attach(const Simulation& simulation);

    /// <summary>
    /// Detaches the inspector from its current simulation.
    /// </summary>
    void detach();

    /// <summary>
    /// Queries the simulation map
    /// </summary>
    /// <param name="bounds">The bounding box to query.</param>
    /// <returns>A vector of map objects within the bounding box.</returns>
    std::vector<id_t>& query_map(rect bounds) const;

    /// <summary>
    /// Queries the position of a map object in the galaxy.
    /// Results in undefined behavior if the provided ID does not
    /// refer to a map object.
    /// </summary>
    /// <param name="obj">The ID of the map object.</param>
    /// <returns>The current position of the object in
    /// the simulation.</returns>
    vec2 query_position(id_t obj) const;

    /// <summary>
    /// Queries for the type of a simulation object.
    /// </summary>
    /// <param name="obj">The ID of the object.</param>
    /// <returns>The type of the object.</returns>
    obj_type query_object_type(id_t obj) const;

    /// <summary>
    /// Queries for the name of a simulation object.
    /// </summary>
    /// <param name="obj">The ID of the object.</param>
    /// <returns>The type of the object.</returns>
    std::string query_object_name(id_t obj) const;

    // TEMP
    double query_object_size(id_t obj) const;
    // TEMP

    sd::Timestamp query_timestamp() const;

private:
    const Simulation* _simulation;

    // Mutable buffers
    mutable std::vector<id_t> _map_query_result;
};

#endif
