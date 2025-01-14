#include "asset.h"
#include <iostream>
#include <cassert>

const std::string& Asset::name() const { return name_; }
const std::string& Asset::description() const { return description_; }
c_amount Asset::volume() const { return volume_; }

void Asset::set_name(const std::string& name) { name_ = name; }
void Asset::set_description(const std::string& description) { description_ = description; }
void Asset::set_volume(c_amount volume) { volume_ = volume; }
void Asset::add_tag(const std::string& new_tag) { tags_.insert(new_tag); }
void Asset::remove_tag(const std::string& tag) { tags_.erase(tag); }

size_t AssetManager::num_assets_ = 0;
Asset* AssetManager::assets_ = nullptr;

AssetManager::~AssetManager() { if (assets_ != nullptr) delete[] assets_; }

void AssetManager::load(std::istream& istr) {
	std::string st;
	// read # total assets
	istr >> st; if (st != "#") exit(1);
	istr >> st; if (st != "TOTAL") exit(1);
	istr >> st; if (st != "ASSETS:") exit(1);
	istr >> st;
	num_assets_ = std::stoi(st);
	assets_ = new Asset[num_assets_];
	// read asset data
	for (size_t i = 0; i < num_assets_; i++) {
		istr >> st; if (st != "{") exit(1);
		// read name
		istr >> st; if (st != "Name:") exit(1);
		std::getline(istr, assets_[i].name_);
		assets_[i].name_.erase(0, 1);
		// read description
		istr >> st; if (st != "Description:") exit(1);
		std::getline(istr, assets_[i].description_);
		assets_[i].description_.erase(0, 1);
		// read volume
		istr >> st; if (st != "Volume:") exit(1);
		istr >> st; assets_[i].volume_ = std::stoi(st);
		// read tags
		istr >> st; if (st != "Tags:") exit(1);
		while (istr >> st) {
			if (st == ",") continue;
			if (st == "}") break;
			assets_[i].add_tag(st);
		}
		assets_[i].id_ = i;
	}
}
void AssetManager::clear() {
	delete[] assets_;
	assets_ = nullptr;
	num_assets_ = 0;
}

void AssetManager::debug_print() const {
	for (size_t i = 0; i < num_assets_; i++) {
		std::cout << assets_[i].name_ << ": " << assets_[i].description_ << "\n";
		std::cout << "Unit volume " << assets_[i].volume_ << "\n";
		std::cout << "Tags:";
		std::set<std::string>::const_iterator it = assets_[i].tags_.cbegin();
		while (it != assets_[i].tags_.cend()) std::cout << " " << *it++;
		std::cout << "\n\n";
	}
}

Asset& AssetManager::operator[](unsigned int id) { return assets_[id]; }
const Asset& AssetManager::operator[](unsigned int id) const { return assets_[id]; }