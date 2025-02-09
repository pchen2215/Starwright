#ifndef GALAXY_OBJ_H
#define GALAXY_OBJ_H

#include "../utils/time.h"
#include "../utils/vec2.h"

/**
 * @brief This interface handles position management of objects in the galaxy, including
 * stars, planets, and ships/space stations.
 */
class GalaxyObj {
    friend class Galaxy;
public: // ========================================================================================
    GalaxyObj();

    const Vec2& position() const;
    virtual void advance();
    virtual Vec2 future_position(const Time& interval);
protected:
    Vec2 m_position;
}; // =============================================================================================

#endif
