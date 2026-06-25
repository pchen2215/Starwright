#include "fx.h"
#include "ecs/registry.h"

#include "spawners.h" // TEMP

// ================================================================================================

void sim::fx::spawn_system::exec(ecs::registry& reg) {
    assert(lgrid != nullptr);

    const ecs::eid sys = reg.create_entity();
    reg.emplace_component<ecs::cmp::name>(sys, "Sol system");
    reg.emplace_component<ecs::cmp::stationary>(sys, pos);

    lgrid->insert(sys, pos);
    ecs::cmp::star_system& sys_cmp = reg.emplace_component<ecs::cmp::star_system>(sys);

    // TEMP: currently just makes sol system every time

    const ecs::eid sol = reg.create_entity();
    sys_cmp.stars.push_back(sol);
    reg.emplace_component<ecs::cmp::name>(sol, "Sol");
    reg.emplace_component<ecs::cmp::radius>(sol, 0.0046505);
    reg.emplace_component<ecs::cmp::movable>(sol, pos);
    reg.emplace_component<ecs::cmp::orbit_root>(sol, sol);

    ecs::cmp::orbit_node& orbit_node_sol = reg.emplace_component<ecs::cmp::orbit_node>(sol);
    orbit_node_sol.id = sol;
    orbit_node_sol.mass = 332946.0;

    const ecs::eid mercury = spawn_planet(reg, "Mercury", sys, sol, 0.205636, 0.387099, 1.351870, 0.05528, 0.000016308);
    spawn_planet(reg, "Venus", sys, sol, 0.006777, 0.723336, 2.296898, 0.81503, 0.000040454);

    const ecs::eid earth = spawn_planet(reg, "Earth", sys, sol, 0.016711, 1.0, 1.796601, 1.0, 0.000042588);
    spawn_planet(reg, "Luna", sys, earth, 0.054900, 0.0025696, 5.550000, 0.01230, 0.000011614);

    spawn_planet(reg, "Mars", sys, sol, 0.093394, 1.523710, 5.864817, 0.10745, 0.000022657);

    const ecs::eid jupiter = spawn_planet(reg, "Jupiter", sys, sol, 0.048386, 5.202887, 0.257064, 317.83, 0.00046733);
    spawn_planet(reg, "Io", sys, jupiter, 0.004100, 0.0028189, 1.470000, 0.014956, 0.000012177);
    spawn_planet(reg, "Europa", sys, jupiter, 0.009400, 0.0044856, 1.540000, 0.008037, 0.000010433);
    spawn_planet(reg, "Ganymede", sys, jupiter, 0.001300, 0.0071553, 3.360000, 0.024813, 0.000017608);
    spawn_planet(reg, "Callisto", sys, jupiter, 0.007400, 0.0125851, 0.920000, 0.018016, 0.000016112);

    const ecs::eid saturn = spawn_planet(reg, "Saturn", sys, sol, 0.053862, 9.536676, 1.616151, 95.161, 0.00038926);
    spawn_planet(reg, "Mimas", sys, saturn, 0.019600, 0.0012402, 0.250000, 0.000006281, 0.0000013249);
    spawn_planet(reg, "Enceladus", sys, saturn, 0.004700, 0.0015906, 1.590000, 0.00001809, 0.0000016852);
    spawn_planet(reg, "Tethys", sys, saturn, 0.000100, 0.0019694, 0.790000, 0.0001034, 0.0000035502);
    spawn_planet(reg, "Dione", sys, saturn, 0.002200, 0.0025227, 3.040000, 0.0001834, 0.0000037527);
    spawn_planet(reg, "Rhea", sys, saturn, 0.001300, 0.0035235, 0.770000, 0.0003862, 0.0000051057);
    spawn_planet(reg, "Titan", sys, saturn, 0.028800, 0.0081677, 1.370000, 0.022524, 0.000017211);
    spawn_planet(reg, "Iapetus", sys, saturn, 0.027600, 0.0238026, 4.740000, 0.0003024, 0.0000049098);

    const ecs::eid uranus = spawn_planet(reg, "Uranus", sys, sol, 0.047257, 19.189165, 2.983729, 14.535, 0.00016953);
    spawn_planet(reg, "Miranda", sys, uranus, 0.001300, 0.0008649, 2.720000, 0.0000107, 0.0000015762);
    spawn_planet(reg, "Ariel", sys, uranus, 0.001200, 0.0012769, 1.450000, 0.0002095, 0.0000038697);
    spawn_planet(reg, "Umbriel", sys, uranus, 0.003900, 0.0017781, 2.750000, 0.0002135, 0.0000039085);
    spawn_planet(reg, "Titania", sys, uranus, 0.001100, 0.0029139, 3.530000, 0.0005693, 0.0000052701);
    spawn_planet(reg, "Oberon", sys, uranus, 0.001400, 0.0039006, 3.180000, 0.0005151, 0.0000050896);

    const ecs::eid neptune = spawn_planet(reg, "Neptune", sys, sol, 0.008590, 30.069923, 0.784784, 17.147, 0.00016459);
    spawn_planet(reg, "Triton", sys, neptune, 0.000016, 0.0023714, 0.000000, 0.003582, 0.0000090469);

    const mat::vec2d mpos = reg.get_component<ecs::cmp::movable>(mercury).pos;
    const ellipse el = reg.get_component<ecs::cmp::kepler>(mercury).to_ellipse({ 0, 0 });

    const mat::vec2d p1 = { el.c.x + el.rx * cos(el.rot), el.c.y - el.rx * sin(el.rot) };
    const mat::vec2d p2 = { el.c.x - el.rx * cos(el.rot), el.c.y + el.rx * sin(el.rot) };

    // TEMP

}

// ================================================================================================
