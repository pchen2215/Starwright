#include "entity.h"

int32_t EntityUtil::m_count = 0;
std::queue<Entity> EntityUtil::m_avaliable = std::queue<Entity>();
std::array<std::bitset<NUM_COMPONENTS>, ENTITY_LIMIT> EntityUtil::m_taken
= std::array<std::bitset<NUM_COMPONENTS>, ENTITY_LIMIT>();

void EntityUtil::initialize() {
    m_count = 0;
    m_avaliable = std::queue<Entity>();
    for (Entity e = 0; e < ENTITY_LIMIT; e++) {
        m_avaliable.push(e);
        if (e < NUM_COMPONENTS) {
            m_taken[e] = 0;
        }
    }
}

size_t EntityUtil::count() {
    return m_count;
}

Entity EntityUtil::create() {
    Entity e = m_avaliable.front();
    m_avaliable.pop();
    m_count++;
    return e;
}

void EntityUtil::destroy(Entity e) {
    m_taken[e] = 0;
    m_avaliable.push(e);
    m_count--;
}

void EntityUtil::destroy_all() {
    initialize();
}

void EntityUtil::add_component(Entity e, Component c) {
    // TODO: implement
}
