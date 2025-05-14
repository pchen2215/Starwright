#include "simulation.h"
#include "gravity/gravity.h"

/* REVISIT: these are temporary test functions, will need to remove once actual orbit/placement system is done */
void test_init(entt::registry& r);
void strong_init(entt::registry& r);
void demo_step(entt::registry& r);

Simulation::Simulation(Database& database):
    _database(database), _current_time(calendar::EPOCH) /* TODO: _current_time should be set according to database time. */ { }

void Simulation::initialize() {
    test_init(_registry);

    /// TODO: implement
    /// 
    /// Essentially, this function should initialize the Entity Component System
    /// and then translate all data stored in the database to entities and
    /// components in the ECS.

}

void Simulation::step() {

    /// TODO: implement
    ///
    /// This function advances the simulation by the base time unit (1 minute).

    /* Per-Minute Updates */
    _current_time.step(1);

    /* Per-5-Minute Updates */
    if (_current_time.minute() % 5 == 0) {
        demo_step(_registry);
    }

    /* Hourly Updates */
    if (_current_time.minute() == 0) {

    }

    /* Daily Updates */
    if (_current_time.hour() == 0) {

    }

    /* Monthly Updates */
    if (_current_time.day() == 1) {

    }

    /* Annual Updates */
    if (_current_time.month() == 1) {

    }
}

/* REVISIT: these are temporary test functions, will need to remove once actual orbit/placement system is done */

void test_init(entt::registry& r) {
    constexpr double star_mass = 332946.0;
    entt::entity star = r.create();
    r.emplace<MoveComponent>(star, 0.0, 0.0);

    constexpr double planet1_mass = 1.0;
    constexpr double planet1_orbit_distance = 1.0;
    double planet1_velocity_init = -5 * gravity::compute_init_velocity_astronomical(star_mass, planet1_orbit_distance);
    entt::entity planet1 = r.create();
    r.emplace<MoveComponent>(planet1);
    r.emplace<OrbitComponent>(planet1, planet1_orbit_distance, 0.0, 0.0, planet1_velocity_init, star, (float)star_mass);

    /*

    float planet2_orbit_distance = 500.0;
    float planet2_velocity_init = sqrt(gravity::G * star_mass / planet2_orbit_distance);
    entt::entity planet2 = r.create();
    r.emplace<MoveComponent>(planet2);
    r.emplace<OrbitComponent>(planet2, planet2_orbit_distance, 0.0, 0.0, planet2_velocity_init, star, star_mass);

    */

    constexpr double moon1_orbit_distance = 384784000.0 * units::M_TO_AU;
    double moon1_velocity_init = -5 * gravity::compute_init_velocity_astronomical(planet1_mass, moon1_orbit_distance);
    entt::entity moon1 = r.create();
    r.emplace<MoveComponent>(moon1);
    r.emplace<OrbitComponent>(moon1, moon1_orbit_distance, 0.0, 0.0, moon1_velocity_init, planet1, (float)planet1_mass);

    constexpr double planet2_mass = units::EARTH_MASS_TO_JUPITER_MASS;
    constexpr double planet2_orbit_distance = 5.2;
    double planet2_velocity_init = -5 * gravity::compute_init_velocity_astronomical(star_mass, planet2_orbit_distance);
    entt::entity planet2 = r.create();
    r.emplace<MoveComponent>(planet2);
    r.emplace<OrbitComponent>(planet2, planet2_orbit_distance, 0.0, 0.0, planet2_velocity_init, star, (float)star_mass);
}

void strong_init(entt::registry& r) {
    for (int i = 0; i < 100000; i++) {
        test_init(r);
    }
}

void demo_step(entt::registry& r) {
    for (auto [entity, orbit] : r.view<OrbitComponent>().each()) {
        double dist = orbit.pos.magnitude();
        double force = -25 * gravity::compute_acceleration_astronomical(orbit.anchor_mass, dist);
        vec2 gravity = orbit.pos * (force / dist);
        orbit.vel += gravity;
        orbit.pos += orbit.vel;
    }

    for (auto [entity, move, orbit] : r.view<MoveComponent, OrbitComponent>().each()) {
        vec2& anchor_pos = r.get<MoveComponent>(orbit.anchor).pos;
        move.pos = anchor_pos + orbit.pos;
    }
}
