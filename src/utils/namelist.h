#ifndef NAMELIST_H
#define NAMELIST_H

#include <fstream>

class Namelist {
public: // ========================================================================================
	inline Namelist(): total_weight_(0) { }
	Namelist(std::ifstream& file);

	inline const std::string& name() const { return name_; }
	inline size_t size() const { return items_.size(); }
	inline bool contains(const std::string& item) const { return items_.contains(item); }
	virtual const std::string generate() const;
protected: // =====================================================================================
	uint32_t total_weight_;
	std::vector<std::pair<std::string, uint32_t>> weighted_;
	std::unordered_map<std::string, size_t> items_; // maps item to index of item in weighted_

	void add_item(const std::string& new_item, uint32_t weight);
private: // =======================================================================================
	std::string name_;
}; // =============================================================================================

class UniqueNamelist: public Namelist {
public: // ========================================================================================
	inline UniqueNamelist(std::ifstream& file): Namelist(file) { }
	inline size_t remaining_items() const { return weighted_.size(); }
	const std::string generate();
	void disable(const std::string& item);
	void enable(const std::string& item);
private: // =======================================================================================
	std::unordered_map<std::string, uint32_t> disabled_;
}; // =============================================================================================

#endif
