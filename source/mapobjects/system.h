#ifndef SYSTEM_H
#define SYSTEM_H


#include "system_object.h"

#include "map_object.h"

class SystemObject;
class System: public MapObject {
    friend class SystemGenerator;
public:
    /**
     * @brief Updates the position for the system barycenter and all system members
     *
     * Overriden from MapObject::update_position()
     */
    void update_position() override;

    // @brief Getter for barycenter
    const Vec2& barycenter() const;

    std::vector<Vec2> get_positions() const {
        std::vector<Vec2> positions;
        if (m_primary != nullptr) {
            positions.push_back(m_primary->position());
        }
        for (MapObject* dep : m_dependents) {
            auto pos = dep->get_positions();
            for (int i = 0; i < pos.size(); i++) {
                positions.push_back(pos[i]);
            }
        }
        return positions;
    }

private:
    /**
     * @brief Private default constructor.
     *
     * Systems should only ever be constructed by a SystemGenerator.
     */
    System();

    // @brief The central body to which this system is gravitationally bound.
    SystemObject* m_primary;
    // @brief MapObjects that are gravitationally bound in this system.
    std::vector<MapObject*> m_dependents;
};

#endif
