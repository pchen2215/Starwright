#ifndef NAMELIST_H
#define NAMELIST_H

#include <fstream>
#include <random>

class Namelist {
public:
	inline Namelist(): total_weight_(0) { }
	inline Namelist(std::ifstream& file): Namelist() {
		std::string buffer = "";
		// Read namelist name
		file >> name_ >> buffer;
		while (buffer != "{") {
			name_ += " " + buffer;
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
			assert(!contains(new_item)); // namelists should not include duplicates
			add_item(new_item, std::stoi(buffer));
			file >> buffer;
		}
	}
	inline const std::string& name() const { return name_; }
	inline size_t size() const { return items_.size(); }
	inline bool contains(const std::string& name) const { return items_.contains(name); }
	inline virtual const std::string generate() const {
		// get random weight value
		std::random_device rd;
		std::mt19937 mt(rd());
		std::uniform_int_distribution<> distribution(1, total_weight_);
		weight_t roll = distribution(mt);
		// match generated value to name
		weight_t prev = 0;
		for (size_t i = 0; i < weighted_items_.size(); i++) {
			if (prev < roll && roll <= prev + weighted_items_[i].second) {
				return weighted_items_[i].first;
			}
			prev += weighted_items_[i].second;
		}
		assert(false); // function should never get here
		return "ERROR";
	}
protected:
	typedef uint32_t weight_t;
	typedef std::string name_t;
	weight_t total_weight_;
	std::vector<std::pair<name_t, weight_t>> weighted_items_;
	std::unordered_map<name_t, size_t> items_; // maps name to index of name in weighted_items_

	inline void add_item(const std::string& new_item, weight_t weight) {
		items_[new_item] = weighted_items_.size();
		weighted_items_.push_back(std::make_pair(new_item, weight));
		total_weight_ += weight;
	}
private:
	std::string name_;
};

class UniqueNamelist: public Namelist {
public:
	inline UniqueNamelist(std::ifstream& file): Namelist(file) { }
	inline size_t remaining_names() const { return weighted_items_.size(); }
	inline const name_t generate() {
		assert(!items_.empty());
		std::string name = Namelist::generate();
		disable_name(name);
		return name;
	}
	inline void disable_name(const name_t& name) {
		assert(this->contains(name));
		assert(weighted_items_[items_[name]].first == name);
		size_t i = items_[name];
		weight_t item_weight = weighted_items_[i].second;
		disabled_items_.insert(weighted_items_[i]);
		// remove name from active weights
		weighted_items_[i] = weighted_items_.back();
		items_[weighted_items_[i].first] = i;
		weighted_items_.pop_back();
		total_weight_ -= disabled_items_[name];
	}
	inline void enable_name(const name_t& name) {
		assert(this->contains(name));
		add_item(name, disabled_items_[name]);
		disabled_items_.erase(name);
	}
private:
	std::unordered_map<name_t, weight_t> disabled_items_;
};

#endif
