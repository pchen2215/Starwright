#ifndef SYSTEM_H
#define SYSTEM_H

#include "system_object.h"

#include "map_object.h"

class SystemObject;
class System: public MapObject {
    friend class SystemGenerator;
public:
    // @brief Destructor.
    ~System();

    /**
     * @brief Updates the position for the system barycenter and all system members.
     *
     * Overriden from MapObject::update_position()
     */
    void update_position() override;

    // @brief Getter for barycenter
    const Vec2& barycenter() const;

    /**
     * @brief Collects all SystemObjects located within the system.
     *
     * Does not guarantee that the returned pointers will be in any particular order.
     * @returns A vector of pointers to SystemObjects located in the system.
     */
    std::vector<SystemObject*> get_objects() const;
private:
    /**
     * @brief Private default constructor.
     *
     * Systems should only ever be constructed by a SystemGenerator.
     */
    System();

    // @brief The central body to which this system is gravitationally bound, if one exists.
    SystemObject* m_primary;
    // @brief MapObjects that are gravitationally bound in this system.
    std::vector<MapObject*> m_dependents;
};

#endif
