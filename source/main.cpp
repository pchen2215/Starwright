#include "database/database.h"
#include "simulation/simulation.h"

#include <entt/entity/registry.hpp>

#include <thread>
#include <future>
#include <iostream>

constexpr double G = 6.6743e-11;
constexpr double parent_mass = 100000000000000;

void entt_test();
void entt_simple_test();
void entt_orbit(entt::registry& r, size_t begin, size_t end);
void entt_move(entt::registry& r, size_t begin, size_t end);

int main() {
    Database db;
    db.initialize();
    Simulation sim(db);
    // sim.initialize();

    entt_simple_test();
    return 0;
}

void entt_test() {
    float velocity_init = -1 + sqrt(G * parent_mass / 200);

    entt::registry registry;
    entt::entity parent = registry.create();
    for (int i = 0; i < 300000; i++) {
        entt::entity child = registry.create();
        registry.emplace<MoveComponent>(child, 200.0f, 0.0f, 0.0f, velocity_init, parent);
    }

    auto view = registry.view<MoveComponent>();
    for (int i = 0; i < 60 * 24; i++) {
    // orbit system
        std::array<std::future<void>, 8> futures = {
            std::async(entt_orbit, std::ref(registry), 0, 37500),
            std::async(entt_orbit, std::ref(registry), 37500, 37500 * 2),
            std::async(entt_orbit, std::ref(registry), 37500 * 2, 37500 * 3),
            std::async(entt_orbit, std::ref(registry), 37500 * 3, 37500 * 4),
            std::async(entt_orbit, std::ref(registry), 37500 * 4, 37500 * 5),
            std::async(entt_orbit, std::ref(registry), 37500 * 5, 37500 * 6),
            std::async(entt_orbit, std::ref(registry), 37500 * 6, 37500 * 7),
            std::async(entt_orbit, std::ref(registry), 37500 * 7, 37500 * 8),
        };

        for (int i = 0; i < 8; i++) {
            futures[i].wait();
        }

        // move system
        futures = {
            std::async(entt_orbit, std::ref(registry), 0, 37500),
            std::async(entt_orbit, std::ref(registry), 37500, 37500 * 2),
            std::async(entt_orbit, std::ref(registry), 37500 * 2, 37500 * 3),
            std::async(entt_orbit, std::ref(registry), 37500 * 3, 37500 * 4),
            std::async(entt_orbit, std::ref(registry), 37500 * 4, 37500 * 5),
            std::async(entt_orbit, std::ref(registry), 37500 * 5, 37500 * 6),
            std::async(entt_orbit, std::ref(registry), 37500 * 6, 37500 * 7),
            std::async(entt_orbit, std::ref(registry), 37500 * 7, 37500 * 8),
        };

        for (int i = 0; i < 8; i++) {
            futures[i].wait();
        }
    }
}

void entt_orbit(entt::registry& r, size_t begin, size_t end) {
    auto it = r.view<MoveComponent>().begin() + begin;
    auto it_end = r.view<MoveComponent>().begin() + end;

    while (it != it_end) {
        MoveComponent& orbit_data = r.get<MoveComponent>(*it);
        vec2 anchor_pos = r.get<MoveComponent>(orbit_data.anchor).pos;

        double dist = vec2::distance(orbit_data.pos, anchor_pos);
        double g_force = -(G * parent_mass) / (dist * dist);
        vec2 offset = orbit_data.pos - anchor_pos;
        offset /= dist;
        offset *= g_force;
        orbit_data.vel += offset;
        it++;
    }
}

void entt_move(entt::registry& r, size_t begin, size_t end) {
    auto it = r.view<MoveComponent>().begin() + begin;
    auto it_end = r.view<MoveComponent>().begin() + end;

    while (it != it_end) {
        MoveComponent& mc = r.get<MoveComponent>(*it);
        mc.pos += mc.vel;
        it++;
    }
}

void entt_simple_test() {
    float velocity_init = -1 + sqrt(G * parent_mass / 200);

    entt::registry registry;
    entt::entity parent = registry.create();
    registry.emplace<MoveComponent>(parent, 200.0f, 0.0f, 0.0f, velocity_init, entt::null);
    for (int i = 0; i < 300000; i++) {
        entt::entity child = registry.create();
        registry.emplace<MoveComponent>(child, 200.0f, 0.0f, 0.0f, velocity_init, parent);
    }

    auto move_view = registry.view<MoveComponent>();
    for (int i = 0; i < 60; i++) {
        for (auto [entity, move] : move_view.each()) {
            if (move.anchor != entt::null) {
                vec2 anchor_pos(0, 0);
                double dist = vec2::distance(move.pos, anchor_pos);
                double g_force = -(G * parent_mass) / (dist * dist);
                vec2 offset = move.pos - anchor_pos;
                offset /= dist;
                offset *= g_force;
                move.vel += offset;
            }
        }

        for (auto [entity, move] : move_view.each()) {
            move.pos += move.vel;
        }
    }
}
