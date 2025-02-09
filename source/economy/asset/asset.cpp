#include "asset.h"

Asset::Asset(const std::string& name,
             const std::string& description,
             c_amount volume):
    m_id(0), m_name(name), m_description(description), m_volume(volume) { }

const std::string& Asset::name() const {
    return m_name;
}

const std::string& Asset::description() const {
    return m_description;
}

c_amount Asset::volume() const {
    return m_volume;
}

bool Asset::has_tag(const std::string& tag) const {
    return m_tags.contains(tag);
}
void Asset::add_tag(const std::string& new_tag) {
    m_tags.insert(new_tag);
}