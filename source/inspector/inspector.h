#ifndef __INSPECTOR_H
#define __INSPECTOR_H

#include "statedata/timestamp.h"

#include <exl/rect.h>

// Forward declarations
namespace sim { class instance; }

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
    Inspector(const sim::instance& simulation);

    /// <summary>
    /// Attaches the inspector to a simulation.
    /// If the inspector is already attached to another simulation,
    /// it will be detached from that simulation first.
    /// </summary>
    /// <param name="simulation">The simulation.</param>
    void attach(const sim::instance& simulation);

    /// <summary>
    /// Detaches the inspector from its current simulation.
    /// </summary>
    void detach();

    /// <summary>
    /// Queries the simulation map
    /// </summary>
    /// <param name="bounds">The bounding box to query.</param>
    /// <returns>A vector of map objects within the bounding box.</returns>
    const std::vector<u64>& query_map(exl::rectd bounds) const;

    // TEMP
    const std::vector<u64>& query_map_shallow(exl::rectd bounds) const;
    // TEMP

    /// <summary>
    /// Queries the position of a map object in the galaxy.
    /// Results in undefined behavior if the provided ID does not
    /// refer to a map object.
    /// </summary>
    /// <param name="obj">The ID of the map object.</param>
    /// <returns>The current position of the object in
    /// the simulation.</returns>
    exl::vec2d query_position(u64 obj) const;

    /// <summary>
    /// Queries for the type of a simulation object.
    /// </summary>
    /// <param name="obj">The ID of the object.</param>
    /// <returns>The type of the object.</returns>
    obj_type query_object_type(u64 obj) const;

    /// <summary>
    /// Queries for the name of a simulation object.
    /// </summary>
    /// <param name="obj">The ID of the object.</param>
    /// <returns>The type of the object.</returns>
    std::string query_object_name(u64 obj) const;

    // TEMP
    f64 query_object_size(u64 obj) const;
    // TEMP

    sd::Timestamp query_timestamp() const;

private:
    const sim::instance* _simulation;
};

#endif
