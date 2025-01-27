#ifndef NAMELIST_H
#define NAMELIST_H

#include <fstream>

class Namelist {
protected: // =====================================================================================
	typedef uint32_t weight_t;
	typedef std::string item_t;
public: // ========================================================================================
	inline Namelist(): total_weight_(0) { }
	Namelist(std::ifstream& file);

	inline const item_t& name() const { return name_; }
	inline size_t size() const { return items_.size(); }
	inline bool contains(const item_t& item) const { return items_.contains(item); }
	virtual const item_t generate() const;
protected: // =====================================================================================
	weight_t total_weight_;
	std::vector<std::pair<item_t, weight_t>> weighted_;
	std::unordered_map<item_t, size_t> items_; // maps item to index of item in weighted_

	void add_item(const item_t& new_item, weight_t weight);
private: // =======================================================================================
	std::string name_;
}; // =============================================================================================

class UniqueNamelist: public Namelist {
public: // ========================================================================================
	inline UniqueNamelist(std::ifstream& file): Namelist(file) { }
	inline size_t remaining_items() const { return weighted_.size(); }
	const item_t generate();
	void disable(const item_t& name);
	void enable(const item_t& name);
private: // =======================================================================================
	std::unordered_map<item_t, weight_t> disabled_;
}; // =============================================================================================

#endif
