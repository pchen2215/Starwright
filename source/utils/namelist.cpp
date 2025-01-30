#include "namelist.h"
#include <random>

// ================================================================================================
// CLASS NAMELIST DEFINITION

Namelist::Namelist(std::ifstream& file): Namelist() {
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
		add_item(new_item, std::stoi(buffer));
		file >> buffer;
	}
}

const std::string Namelist::generate() const {
	// get random value
	std::random_device rd;
	std::mt19937 mt(rd());
	std::uniform_int_distribution<uint32_t> distribution(1, total_weight_);
	uint32_t roll = distribution(mt);
	// match generated value to item
	uint32_t prev = 0;
	for (size_t i = 0; i < weighted_.size(); i++) {
		if (prev < roll && roll <= prev + weighted_[i].second) {
			return weighted_[i].first;
		}
		prev += weighted_[i].second;
	}
	assert(false); // function should never get here
	return "ERROR";
}

void Namelist::add_item(const std::string& new_item, uint32_t weight) {
	items_[new_item] = weighted_.size();
	weighted_.push_back(std::make_pair(new_item, weight));
	total_weight_ += weight;
}

const std::string UniqueNamelist::generate() {
	assert(!items_.empty());
	std::string item = Namelist::generate();
	disable(item);
	return item;
}

// ================================================================================================
// CLASS UNIQUENAMELIST DEFINITION

void UniqueNamelist::disable(const std::string& item) {
	assert(contains(item));
	assert(weighted_[items_[item]].first == item);
	size_t i = items_[item];
	uint32_t item_weight = weighted_[i].second;
	disabled_.insert(weighted_[i]);
	// remove name from active weights
	weighted_[i] = weighted_.back();
	items_[weighted_[i].first] = i;
	weighted_.pop_back();
	total_weight_ -= disabled_[item];
}

void UniqueNamelist::enable(const std::string& item) {
	assert(contains(item));
	add_item(item, disabled_[item]);
	disabled_.erase(item);
}

// ================================================================================================
