#include "population.h"

Population::Population():
    m_total_size(0) { }

void Population::iterate() {
    uint64_t newborn = m_population[MAX_AGE].size * m_population[MAX_AGE].fertility;
    m_population[MAX_AGE].size *= m_population[MAX_AGE].survival_rate;
    for (size_t age = MAX_AGE; age > 0; age--) {
        newborn += m_population[age - 1].size * m_population[age - 1].fertility;
        m_population[age].size += m_population[age - 1].size * m_population[age - 1].survival_rate;
        m_population[age - 1].size = 0;
    }
    m_population[0].size = newborn;
}

uint64_t Population::size() const {
    return m_total_size;
}

uint64_t Population::size(size_t age) const {
    assert(age < m_population.size());
    return m_population[age].size;
}

void Population::add(size_t age, uint64_t amount) {
    assert(age < m_population.size());
    m_population[age].size += amount;
}

void Population::remove(size_t age, uint64_t amount) {
    assert(age < m_population.size());
    assert(amount <= m_population[age].size);
    m_population[age].size -= amount;
}

void Population::set_fertility(size_t age, float fertility) {
    assert(age < m_population.size());
    m_population[age].fertility = fertility;
}

void Population::set_survival_rate(size_t age, float survival_rate) {
    assert(age < m_population.size());
    m_population[age].survival_rate = survival_rate;
}

Population::AgeClass::AgeClass(uint64_t size, float fertility, float survival_rate):
    size(size), fertility(fertility), survival_rate(survival_rate) { }
