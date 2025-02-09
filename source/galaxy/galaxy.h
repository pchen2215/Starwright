#ifndef GALAXY_H
#define GALAXY_H

#include "system/system.h"

#include "../utils/time.h"

class GalaxyObj;

/**
 * @brief Static container for managing all GalaxyObjects in the simulation
 */
class Galaxy {
public:
    void create();
    void destroy();

    System& system(size_t id);
    const System& system(size_t id) const;

    SystemObj& system_object(size_t id);
    const SystemObj& system_object(size_t id) const;

    size_t num_star_systems() const;
    size_t num_systems() const;
    size_t num_system_objects() const;

    void advance();

    static void add(System& new_system);
    static void add(SystemObj& new_system_obj);
private:
    static System m_galaxy;
    static std::vector<System*> m_systems;
    static std::vector<SystemObj*> m_system_objects;
    void threaded_advance(size_t begin, size_t end);
};

#endif
