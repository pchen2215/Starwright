#include "entity_manager.h"

EntityManager::EntityManager(): m_count(0) { }

void EntityManager::initialize() {
    for (Entity e = 0; e < ENTITY_LIMIT; e++) {
        m_avaliable.push(e);
        m_signatures[e] = 0;
    }
}

size_t EntityManager::count() const {
    return m_count;
}

Entity EntityManager::create() {
    Entity e = m_avaliable.front();
    m_avaliable.pop();
    m_count++;
    return e;
}

void EntityManager::destroy(Entity e) {
    m_signatures[e] = 0;
    m_avaliable.push(e);
    m_count--;
}

void EntityManager::clear() {
    // Clear data
    m_count = 0;
    while (!m_avaliable.empty()) {
        m_avaliable.pop();
    }

    // Reinitialize default values
    initialize();
}

ComponentSignature& EntityManager::get_signature(Entity e) {
    assert(0 <= e && e < ENTITY_LIMIT);
    return m_signatures[e];
}
