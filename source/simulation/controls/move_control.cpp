#include "move_control.h"
#include "common/constants/simulation_constants.h"
#include "common/math/physics.h"
#include "simulation/packages/move_package.h"
#include "simulation/util/locate_tree.h"

using kmove_iterator = sim::move_package::const_kmove_iterator;

// =======================================================================================

/// <summary>
/// Finds the kbody whose gravitational influence dominates at the specified position.
/// </summary>
/// <param name="it">An iterator to the beginning of the kmove chunk.</param>
/// <param name="pos">The position.</param>
/// <returns>An iterator to the kbody.</returns>
static kmove_iterator find_soi(kmove_iterator it, const exl::vec2d pos) {
    const kmove_iterator it_star = it;
    const sdat::kmove& kmove_s = *it++;

    // Check if the position is within the radius of SOI of a planet
    for (u32 i = 0; i < kmove_s.num_satellites; i++) {
        const kmove_iterator it_planet = it;
        const sdat::kmove& kmove_p = *it++;

        // Find distance
        exl::vec2d offset = kmove_p.move.pos - kmove_s.move.pos;
        f64 dist = exl::magnitude(offset);

        // Calculate radius of SOI
        f64 rsoi = phys::laplace_rsoi(dist, kmove_p.mass, kmove_s.mass);
        if (rsoi < exl::distance(kmove_p.move.pos, pos)) {
            it += kmove_p.num_satellites;
            continue;
        }

        // Check if the position is within the radius of SOI of a moon
        for (u64 j = 0; j < kmove_p.num_satellites; j++) {
            const kmove_iterator it_moon = it;
            const sdat::kmove& kmove_m = *it++;

            // Find distance
            offset = kmove_m.move.pos - kmove_p.move.pos;
            dist = exl::magnitude(offset);

            // Calculate radius of SOI
            rsoi = phys::laplace_rsoi(dist, kmove_m.mass, kmove_p.mass);
            if (exl::distance(kmove_m.move.pos, pos) <= rsoi) {
                return it_moon;
            }
        }

        // The position is in the SOI of the planet if it is not in the SOI of a moon
        return it_planet;
    }

    // The position is in the SOI of the star if it is not in the SOI of a planet
    return it_star;
}

// =======================================================================================

void sim::ctl::move_control::run(move_package& pkg, util::locate_tree& ltree,
                                 const u64 t) {
    { // Handle FTL departures on current tick
        sch_ftl_d buf;
        while (_ftl_sch_d.pop_item(t, &buf)) {
            assert(ltree.locate(buf.id) == exl::U64_MAX);
            pkg[buf.id].vel = buf.vel;
        }
        _ftl_sch_d.deinit_tick(t);
    }

    // Apply delta-v from gravity on all entities in systems
    for (const u64 id: pkg.move_ids()) {
        const u64 sys = ltree.locate(id);
        if (sys == exl::U64_MAX) { continue; }

        // Find which kbody's SOI the entity belongs to and apply delta-v
        sdat::move& move = pkg[id];
        kmove_iterator it = find_soi(pkg.kmove_begin() + sys, move.pos);
        move.vel += it->dv;
        move.vel += MOVE_INTERVAL2 * phys::grav_accel(it->mass, move.pos - it->move.pos);
    }

    { // Handle FTL arrivals on current tick
        sch_ftl_a1 buf1;
        sch_ftl_a2 buf2;

        // Handle velocity truncation to avoid overshoot
        while (_ftl_sch_a1.pop_item(t, &buf1)) {
            assert(ltree.locate(buf1.id) == exl::U64_MAX);
            sdat::move& move = pkg[buf1.id];
            move.vel = buf1.pos - move.pos;
        }
        _ftl_sch_a1.deinit_tick(t);

        // Handle final arrival
        while (_ftl_sch_a2.pop_item(t, &buf2)) {
            assert(ltree.locate(buf2.id) == exl::U64_MAX);
            pkg[buf2.id].vel = { 0, 0 };
            ltree.notify_ftl_arrive(buf2.id, buf2.sys);
        }
        _ftl_sch_a2.deinit_tick(t);
    }
}

// =======================================================================================

void sim::ctl::move_control::schedule_ftl(const u64 id, const u64 t, const u64 spd,
                                          const exl::vec2d start, const exl::vec2d end,
                                          const u64 end_sys) {
    // Schedule departure
    const exl::vec2d offset = end - start;
    _ftl_sch_d.emplace_item(t, id, exl::normalize(offset) * spd);

    // Schedule arrival
    const u64 dist = exl::magnitude(offset);
    const u64 ticks = MOVE_INTERVAL * (u64)(dist / spd);
    _ftl_sch_a1.emplace_item(t + ticks, id, end);
    _ftl_sch_a2.emplace_item(t + ticks + MOVE_INTERVAL, id, end_sys);
}

// =======================================================================================
