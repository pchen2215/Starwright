#ifndef NAMELIST_H
#define NAMELIST_H

#include <fstream>

class Namelist {
public: // ========================================================================================
	inline Namelist(): 
		m_total_weight(0) { }
	Namelist(std::ifstream& file);

	inline const std::string& name() const
		{ return m_name; }
	inline size_t size() const
		{ return m_items.size(); }
	inline bool contains(const std::string& item) const
		{ return m_items.contains(item); }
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
	inline UniqueNamelist(std::ifstream& file): Namelist(file) 
		{ }
	inline size_t remaining_items() const
		{ return m_weighted.size(); }
	const std::string generate();
	void disable(const std::string& item);
	void enable(const std::string& item);
private: // =======================================================================================
	std::unordered_map<std::string, uint32_t> m_disabled;
}; // =============================================================================================

#endif
