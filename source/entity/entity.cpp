#include "entity.h"

int32_t EntityUtil::m_count = 0;
std::queue<Entity> EntityUtil::m_avaliable = std::queue<Entity>();
std::array<std::bitset<COMPONENT_LIMIT>, ENTITY_LIMIT> EntityUtil::m_taken = std::array<std::bitset<COMPONENT_LIMIT>, ENTITY_LIMIT>();

void EntityUtil::initialize() {
	m_count = 0;
	m_avaliable = std::queue<Entity>();
	for (Entity e = 0; e < ENTITY_LIMIT; e++) {
		m_avaliable.push(e);
		m_taken[e] = 0;
	}
}

int32_t EntityUtil::count() {
	return m_count;
}

Entity EntityUtil::create() {
	Entity e = m_avaliable.front();
	m_avaliable.pop();
	return e;
}

void EntityUtil::destroy(Entity e) {
	m_taken[e] = 0;
	m_avaliable.push(e);
}

void EntityUtil::destroy_all() {
	initialize();
}

void EntityUtil::add_component(Component c) {
    // TODO: implement
}
