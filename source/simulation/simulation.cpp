#include "simulation.h"
#include "movement/movement.h"
#include "game/defines.h"

/* REVISIT: these are temporary includes for the dummy simulation, should be removed eventually */
#include "gravity/gravity.h"
#include "component/orbit.h"
#include "component/move.h"
#include "orbit_tree/orbit_tree.h"

/* REVISIT: these are temporary test functions, will need to remove once actual orbit/placement system is done */
static void test_init(entt::registry& r);
static void strong_init(entt::registry& r);

Simulation::Simulation(Database& database): _database(database), _current_time(calendar::EPOCH) { }

void Simulation::initialize() {

    /// TODO: implement
    /// 
    /// Essentially, this function should initialize the Entity Component System
    /// and then translate all data stored in the database to entities and
    /// components in the ECS.
    /// 
    /// _current_time should be set to the time indicated in the database.

    // test_init(_registry);
    strong_init(_registry);
}

void Simulation::step() {
    /* Advance time */
    _current_time.step(SIMULATION_INTERVAL);

    /* Check which updates to run */
    enum Interval {
        TEN_MINUTE, HOUR, DAY, MONTH, YEAR
    };

    const std::array<bool, Interval::YEAR + 1> update = {
        _current_time.minute() % 10 == 0,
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
    if (update[Interval::TEN_MINUTE]) {
        update_orbit(_registry);
        update_position(_registry);
    }
}

const calendar::Time& Simulation::time() const {
    return _current_time;
}

/* REVISIT: these are temporary test functions, will need to remove once actual orbit/placement system is done */

void test_init(entt::registry& r) {
    constexpr double star_mass = 332946.0;
    entt::entity star = r.create();
    r.emplace<component::move>(star, 0.0, 0.0, 0.0, 0.0);

    constexpr double planet1_mass = 1.0;
    constexpr double planet1_orbit_distance = 1.0;
    double planet1_velocity_init = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(star_mass, planet1_orbit_distance);
    entt::entity planet1 = r.create();
    r.emplace<component::move>(planet1, planet1_orbit_distance, 0.0, 0.0, planet1_velocity_init);
    r.emplace<component::t1_orbit>(planet1, star, (float)star_mass);

    constexpr double moon1_orbit_distance = 384784000.0 * units::M_TO_AU;
    double moon1_velocity_init = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(planet1_mass, moon1_orbit_distance);
    entt::entity moon1 = r.create();
    r.emplace<component::move>(moon1, planet1_orbit_distance + moon1_orbit_distance, 0.0, 0.0, moon1_velocity_init + planet1_velocity_init);
    r.emplace<component::t2_orbit>(moon1, planet1, (float)planet1_mass);

    constexpr double planet2_mass = units::EARTH_MASS_TO_JUPITER_MASS * 10000;
    constexpr double planet2_orbit_distance = 5.2;
    double planet2_velocity_init = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(star_mass, planet2_orbit_distance);
    entt::entity planet2 = r.create();
    r.emplace<component::move>(planet2, planet2_orbit_distance, 0.0, 0.0, planet2_velocity_init);
    r.emplace<component::t1_orbit>(planet2, star, (float)star_mass);

    /*
    constexpr double moon2_orbit_distance = 0.1;
    double moon2_velocity_init = -5 * gravity::compute_init_velocity_astronomical(planet2_mass, moon2_orbit_distance);
    entt::entity moon2 = r.create();
    r.emplace<component::move>(moon2, planet2_orbit_distance + moon2_orbit_distance, 0.0, 0.0, moon2_velocity_init + planet2_velocity_init);
    r.emplace<component::t2_orbit>(moon2, planet2, (float)planet2_mass);
    */
}

void strong_init(entt::registry& r) {
    while (r.view<component::move>().size() < 6000) {
        test_init(r);
    }
}

void tree_init(std::vector<OrbitTree>& trees) {
    static int count = 0;
    constexpr double star_mass = 332946.0;
    entity star = count++;
    trees.push_back(OrbitTree(star, { 0.0, 0.0, 0.0, 0.0 }, star_mass));

    constexpr double planet1_mass = 1.0;
    constexpr double planet1_orbit_distance = 1.0;
    double planet1_velocity_init = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(star_mass, planet1_orbit_distance);
    entity planet1 = count++;
    trees.back().add_l1(planet1, { 0.0, planet1_orbit_distance, 0.0, planet1_velocity_init }, planet1_mass);

    constexpr double moon1_orbit_distance = 384784000.0 * units::M_TO_AU;
    double moon1_velocity_init = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(planet1_mass, moon1_orbit_distance);
    entity moon1 = count++;
    trees.back().add_l2(moon1, { 0.0, planet1_orbit_distance + moon1_orbit_distance,
                        0.0, moon1_velocity_init + planet1_velocity_init }, 0.0);

    constexpr double planet2_mass = units::EARTH_MASS_TO_JUPITER_MASS * 10000;
    constexpr double planet2_orbit_distance = 5.2;
    double planet2_velocity_init = -MOVEMENT_INTERVAL * gravity::compute_init_velocity_astronomical(star_mass, planet2_orbit_distance);
    entity planet2 = count++;
    trees.back().add_l1(planet2, { 0.0, planet2_orbit_distance, 0.0, planet2_velocity_init }, planet2_mass);
}
