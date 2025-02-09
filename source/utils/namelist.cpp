#include "namelist.h"
#include <random>

// ================================================================================================
// CLASS NAMELIST DEFINITION

Namelist::Namelist():
    m_total_weight(0), m_name("NULL NAMELIST") { }
Namelist::Namelist(std::ifstream& file): Namelist() {
    std::string buffer = "";
    // Read namelist name
    file >> m_name >> buffer;
    while (buffer != "{") {
        m_name += " " + buffer;
        file >> buffer;
    }
    // Read names
    file >> buffer;
    while (buffer != "}") {
        std::string new_item = buffer;
        file >> buffer;
        while (!('1' <= buffer[0] && buffer[0] <= '9')) {
            new_item += " " + buffer;
            file >> buffer;
        }
        add_item(new_item, std::stoi(buffer));
        file >> buffer;
    }
}

const std::string& Namelist::name() const {
    return m_name;
}
size_t Namelist::size() const {
    return m_items.size();
}
bool Namelist::contains(const std::string& item) const {
    return m_items.contains(item);
}

const std::string Namelist::generate() const {
    // get random value
    std::random_device rd;
    std::mt19937 mt(rd());
    std::uniform_int_distribution<uint32_t> distribution(1, m_total_weight);
    uint32_t roll = distribution(mt);
    // match generated value to item
    uint32_t prev = 0;
    for (size_t i = 0; i < m_weighted.size(); i++) {
        if (prev < roll && roll <= prev + m_weighted[i].second) {
            return m_weighted[i].first;
        }
        prev += m_weighted[i].second;
    }
    assert(false); // function should never get here
    return "ERROR";
}

void Namelist::add_item(const std::string& new_item, uint32_t weight) {
    m_items[new_item] = m_weighted.size();
    m_weighted.push_back(std::make_pair(new_item, weight));
    m_total_weight += weight;
}

const std::string UniqueNamelist::generate() {
    assert(!m_items.empty());
    std::string item = Namelist::generate();
    disable(item);
    return item;
}

// ================================================================================================
// CLASS UNIQUENAMELIST DEFINITION

UniqueNamelist::UniqueNamelist(std::ifstream& file): Namelist(file) { }
size_t UniqueNamelist::remaining_items() const {
    return m_weighted.size();
}
void UniqueNamelist::disable(const std::string& item) {
    assert(contains(item));
    assert(m_weighted[m_items[item]].first == item);
    size_t i = m_items[item];
    uint32_t item_weight = m_weighted[i].second;
    m_disabled.insert(m_weighted[i]);
    // remove name from active weights
    m_weighted[i] = m_weighted.back();
    m_items[m_weighted[i].first] = i;
    m_weighted.pop_back();
    m_total_weight -= m_disabled[item];
}

void UniqueNamelist::enable(const std::string& item) {
    assert(contains(item));
    add_item(item, m_disabled[item]);
    m_disabled.erase(item);
}

// ================================================================================================
