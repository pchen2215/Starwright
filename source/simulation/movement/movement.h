#ifndef __MOVEMENT_H
#define __MOVEMENT_H
#include <entt/entity/registry.hpp>

/// <summary>
/// Applies velocity onto position for each entity.
/// </summary>
/// <param name="r">The registry to update.</param>
void update_position(entt::registry& r);

/// <summary>
/// Updates all changes in velocity due to gravity.
/// </summary>
/// <param name="r">The registry to update.</param>
void update_orbit(entt::registry& r);

#endif
