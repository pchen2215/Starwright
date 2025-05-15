#include "simulation.h"
#include "gravity/gravity.h"
#include "component/include.h"

/* REVISIT: these are temporary test functions, will need to remove once actual orbit/placement system is done */
void test_init(entt::registry& r);
void strong_init(entt::registry& r);
void demo_step(entt::registry& r);

Simulation::Simulation(Database& database): _database(database), _current_time(calendar::EPOCH) { }

void Simulation::initialize() {

    /// TODO: implement
    /// 
    /// Essentially, this function should initialize the Entity Component System
    /// and then translate all data stored in the database to entities and
    /// components in the ECS.
    /// 
    /// _current_time should be set to the time indicated in the database.

    test_init(_registry);
}

void Simulation::step() {
    /* Advance time */
    _current_time.step(1);

    /* Check which updates to run */
    enum Cycle {
        FIVE_MINUTE, HOUR, DAY, MONTH, YEAR
    };

    const std::array<bool, Cycle::YEAR + 1> update = {
        _current_time.minute() % 5 == 0,
        _current_time.minute() == 0,
        update[HOUR] && _current_time.hour() == 0,
        update[DAY] && _current_time.day() == 1,
        update[MONTH] && _current_time.month() == 1
    };

    /// TODO: implement
    ///
    /// The rest of this function should execute all systems on the registry while keeping in
    /// mind the order of execution of the systems. Some systems should only be executed on
    /// certain cycles (every 5 minutes, every month, etc).
    /// 
    /// Tentative system execution order:
    /// 1.  

    /* Movement updates */
    if (update[FIVE_MINUTE]) {
        demo_step(_registry);
    }

}

/* REVISIT: these are temporary test functions, will need to remove once actual orbit/placement system is done */

void test_init(entt::registry& r) {
    constexpr double star_mass = 332946.0;
    entt::entity star = r.create();
    r.emplace<component::move>(star, 0.0, 0.0);

    constexpr double planet1_mass = 1.0;
    constexpr double planet1_orbit_distance = 1.0;
    double planet1_velocity_init = -5 * gravity::compute_init_velocity_astronomical(star_mass, planet1_orbit_distance);
    entt::entity planet1 = r.create();
    r.emplace<component::move>(planet1);
    r.emplace<component::orbit>(planet1, planet1_orbit_distance, 0.0, 0.0, planet1_velocity_init, star, (float)star_mass);

    constexpr double moon1_orbit_distance = 384784000.0 * units::M_TO_AU;
    double moon1_velocity_init = -5 * gravity::compute_init_velocity_astronomical(planet1_mass, moon1_orbit_distance);
    entt::entity moon1 = r.create();
    r.emplace<component::move>(moon1);
    r.emplace<component::orbit>(moon1, moon1_orbit_distance, 0.0, 0.0, moon1_velocity_init, planet1, (float)planet1_mass);

    constexpr double planet2_mass = units::EARTH_MASS_TO_JUPITER_MASS;
    constexpr double planet2_orbit_distance = 5.2;
    double planet2_velocity_init = -5 * gravity::compute_init_velocity_astronomical(star_mass, planet2_orbit_distance);
    entt::entity planet2 = r.create();
    r.emplace<component::move>(planet2);
    r.emplace<component::orbit>(planet2, planet2_orbit_distance, 0.0, 0.0, planet2_velocity_init, star, (float)star_mass);
}

void strong_init(entt::registry& r) {
    for (int i = 0; i < 100000; i++) {
        test_init(r);
    }
}

void demo_step(entt::registry& r) {
    for (auto [entity, orbit] : r.view<component::orbit>().each()) {
        double dist = orbit.pos.magnitude();
        double force = -25 * gravity::compute_acceleration_astronomical(orbit.anchor_mass, dist);
        vec2 gravity = orbit.pos * (force / dist);
        orbit.vel += gravity;
        orbit.pos += orbit.vel;
    }

    for (auto [entity, move, orbit] : r.view<component::move, component::orbit>().each()) {
        vec2& anchor_pos = r.get<component::move>(orbit.anchor).pos;
        move.pos = anchor_pos + orbit.pos;
    }
}
