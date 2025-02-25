#ifndef SYSTEM_H
#define SYSTEM_H

#include "map_object.h"

class System: public MapObject {
    friend class SystemGenerator;
public:
    /**
     * @brief Getter for radius of gravity well
     *
     * The gravity well is the area in which objects can
     * remain gravitationally bound to the system.
     */
    long double gravity_well() const;
private:
    /**
     * @brief Private default constructor.
     *
     * System objects should only ever be constructed by a SystemGenerator object.
     */
    System();

    // @brief The central body to which this system is gravitationally bound.
    const MapObject* c_primary;
    // @brief System members that orbit the primary.
    std::vector<MapObject*> m_satellites;
    // @brief System members that move with the primary but do not orbit it.
    std::vector<MapObject*> m_dependents;
    // @brief Size of gravity well in light-years
    long double m_gravity_well = 1.0L;
};

#endif
