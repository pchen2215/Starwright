#ifndef GALAXY_H
#define GALAXY_H

class GalaxyObj;

class System;
class Galaxy {
    friend class GalaxyGenerator;
public:
    /**
     * @brief Adds a new top-level system to the galaxy.
     * @param new_system The system to add to the galaxy.
     */
    void add_system(System& new_system);

    // @brief Getter for systems
    const std::vector<System*> systems() const;
private:
    /**
     * @brief Private default constructor.
     *
     * Galaxy objects should only ever be constructed by a GalaxyGenerator object.
     */
    Galaxy();

    std::vector<System*> m_systems;
};

#endif
