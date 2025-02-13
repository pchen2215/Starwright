#include "galaxy.h"

#include "system/system_obj.h"

#include <thread>

System Galaxy::m_galaxy = System(false);
std::vector<System*> Galaxy::m_systems;
std::vector<SystemObj*> Galaxy::m_system_objects;

void Galaxy::create() {
    int num_star_systems = 3000;
    int planets_per_system = 5;
    int planetoids_per_system = 50;
    int moons_per_planet = 3;
    for (int i = 0; i < num_star_systems; i++) {
        System* new_star = new System(true);
        new_star->m_orbit.set_radius(10000000.0);
        new_star->m_orbit.set_speed(0.0000001);
        m_galaxy.add_member(new_star);
        for (int j = 0; j < planets_per_system + planetoids_per_system; j++) {
            System* new_planet = new System(true);
            new_planet->m_orbit.set_radius(100000.0);
            new_planet->m_orbit.set_speed(0.00001);
            new_star->add_member(new_planet);
            if (j < planets_per_system) for (int k = 0; k < moons_per_planet; k++) {
                System* new_moon = new System(true);
                new_moon->m_orbit.set_radius(1000.0);
                new_moon->m_orbit.set_speed(0.001);
                new_planet->add_member(new_moon);
            }
        }
    }
}
void Galaxy::destroy() {
    for (System* sys : m_systems) {
        delete sys;
    }
    m_systems.clear();
    for (SystemObj* obj : m_system_objects) {
        delete obj;
    }
    m_system_objects.clear();
    m_galaxy.m_members.clear();
}

System& Galaxy::system(size_t id) {
    return *m_systems[id];
}
const System& Galaxy::system(size_t id) const {
    return *m_systems[id];
}

SystemObj& Galaxy::system_object(size_t id) {
    return *m_system_objects[id];
}
const SystemObj& Galaxy::system_object(size_t id) const {
    return *m_system_objects[id];
}

size_t Galaxy::num_star_systems() const {
    return m_galaxy.m_members.size();
}
size_t Galaxy::num_systems() const {
    return m_systems.size();
}
size_t Galaxy::num_system_objects() const {
    return m_system_objects.size();
}

void Galaxy::advance() {
    size_t work_per_thread[ORBITAL_CALC_THREADS + 1] = { };
    size_t work_allocated = 0;
    // distribute GalaxyObjects across threads
    work_per_thread[ORBITAL_CALC_THREADS] = m_galaxy.m_members.size();
    for (int i = 1; i < ORBITAL_CALC_THREADS; i++) {
        work_allocated += m_galaxy.m_members.size() / ORBITAL_CALC_THREADS;
        work_per_thread[i] = work_allocated;
    }
    // multithreaded orbit calculations
    std::thread* threads[ORBITAL_CALC_THREADS - 1] = { };
    for (int i = 0; i < ORBITAL_CALC_THREADS - 1; i++) {
        threads[i] = new std::thread(&Galaxy::threaded_advance, this,
                                     work_per_thread[i], work_per_thread[i + 1]);
    }
    threaded_advance(work_per_thread[ORBITAL_CALC_THREADS - 1], m_galaxy.m_members.size());
    for (int i = 0; i < ORBITAL_CALC_THREADS - 1; i++) {
        threads[i]->join();
        delete threads[i];
    }
}

void Galaxy::add(System& new_system) {
    new_system.m_id = m_systems.size();
    m_systems.push_back(&new_system);
}
void Galaxy::add(SystemObj& new_system_obj) {
    new_system_obj.m_id = m_system_objects.size();
    m_system_objects.push_back(&new_system_obj);
}

void Galaxy::threaded_advance(size_t begin, size_t end) {
    for (; begin < end; begin++) m_galaxy.m_members[begin]->advance();
}
