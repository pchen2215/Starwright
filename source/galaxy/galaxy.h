#ifndef GALAXY_H
#define GALAXY_H

class GalaxyObj;

class System;
class Galaxy {
    friend class GalaxyGenerator;
public:
    // @brief Destructor.
    ~Galaxy();

    /**
     * @brief Adds a new top-level system to the galaxy.
     * @param new_system The system to add to the galaxy.
     */
    void add_system(System& new_system);

    // @brief Getter for systems
    std::vector<System*>& systems();
private:
    /**
     * @brief Private default constructor.
     *
     * Galaxies should only ever be constructed by a GalaxyGenerator.
     */
    Galaxy();

    std::vector<System*> m_systems;
};

#endif
