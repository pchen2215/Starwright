#ifndef SYSTEM_H
#define SYSTEM_H

#include "../galaxy_obj.h"
#include "../motion/orbit.h"

class SystemObj;

class System: public GalaxyObj {
    friend class Galaxy;
public: // ========================================================================================
    System(bool has_primary = false);
    ~System();

    const Vec2& position() const;

    void advance();

    Orbit* orbit();

    SystemObj* primary_body();

    void add_member(System* new_member);

    Vec2 future_position(const Time& interval) const;
private: // =======================================================================================
    size_t m_id;
    SystemObj* const m_primary;
    std::vector<System*> m_members;
    // TODO: temporary members of the system (ships/stations)
    // std::vector<GalaxyObj*> m_satellites;
    Orbit m_orbit;
    Vec2& m_barycenter;
    long double m_radius; // radius around barycenter that is considered part of this system
}; // =============================================================================================



#endif
