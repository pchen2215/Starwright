#include "entity_manager.h"

EntityManager::EntityManager(): m_count(0), m_next(0) { }

size_t EntityManager::count() const {
    return m_count;
}

Entity EntityManager::create() {
    Entity e = -1;
    if (!m_avaliable.empty()) {
        e = m_avaliable.back();
        m_avaliable.pop_back();
    } else e = m_next++;
    m_count++;
    return e;
}

void EntityManager::destroy(Entity e) {
    m_signatures.erase(e);
    m_avaliable.push_back(e);
    m_count--;
}

void EntityManager::clear() {
    m_count = m_next = 0;
    m_signatures.clear();
    m_avaliable.clear();
}

ComponentSignature& EntityManager::get_signature(Entity e) {
    assert(0 <= e && e < ENTITY_LIMIT);
    return m_signatures[e];
}
