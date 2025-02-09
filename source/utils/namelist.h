#ifndef NAMELIST_H
#define NAMELIST_H

#include <fstream>

class Namelist {
public: // ========================================================================================
    Namelist();
    Namelist(std::ifstream& file);

    const std::string& name() const;
    size_t size() const;
    bool contains(const std::string& item) const;
    virtual const std::string generate() const;
protected: // =====================================================================================
    uint32_t m_total_weight;
    std::vector<std::pair<std::string, uint32_t>> m_weighted;
    std::unordered_map<std::string, size_t> m_items; // maps item to index of item in m_weighted

    void add_item(const std::string& new_item, uint32_t weight);
private: // =======================================================================================
    std::string m_name;
}; // =============================================================================================

class UniqueNamelist: public Namelist {
public: // ========================================================================================
    UniqueNamelist(std::ifstream& file);
    size_t remaining_items() const;
    const std::string generate();
    void disable(const std::string& item);
    void enable(const std::string& item);
private: // =======================================================================================
    std::unordered_map<std::string, uint32_t> m_disabled;
}; // =============================================================================================

#endif
