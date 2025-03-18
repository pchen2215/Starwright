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

    // @brief Getter for barycenter.
    const Vec2& barycenter() const;

    // @brief Getter for primary.
    SystemObject* primary() const;

    // @brief Getter for system members.
    const std::vector<System*>& members() const;
private:
    /**
     * @brief Private default constructor.
     *
     * Systems should only ever be constructed by a SystemGenerator.
     */
    System();

    // @brief The central body to which this system is gravitationally bound, if one exists.
    SystemObject* m_primary;
    // @brief Celestial bodies that orbit the barycenter of this system.
    std::vector<System*> m_members;
};

#endif
