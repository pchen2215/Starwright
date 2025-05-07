#include "name.h"

Name::Name(const std::string& primary):
    m_primary(primary) { }

const std::string& Name::primary() const {
    return m_primary;
}

void Name::set_primary(const std::string& primary, bool preserve) {
    if (preserve) {
        add_alias(m_primary);
    }
    m_primary = primary;
    remove_alias(m_primary);
}

const std::set<std::string>& Name::aliases() const {
    return m_aliases;
}

void Name::add_alias(const std::string& alias) {
    m_aliases.insert(alias);
}

void Name::remove_alias(const std::string& alias) {
    m_aliases.erase(alias);
}
