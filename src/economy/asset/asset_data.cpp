#include "asset_data.h"

std::vector<Asset> AssetData::assets_ = std::vector<Asset>();

void AssetData::load(std::istream& istr) {
	std::string st;
	// read # total assets
	istr >> st; if (st != "#") exit(1);
	istr >> st; if (st != "TOTAL") exit(1);
	istr >> st; if (st != "ASSETS:") exit(1);
	istr >> st;
	// read asset data
	while (istr.peek() != EOF) {
		assets_.push_back(Asset());
		istr >> st; if (st != "{") exit(1);
		// read name
		istr >> st; if (st != "Name:") exit(1);
		std::getline(istr, assets_.back().name_);
		assets_.back().name_.erase(0, 1);
		// read description
		istr >> st; if (st != "Description:") exit(1);
		std::getline(istr, assets_.back().description_);
		assets_.back().description_.erase(0, 1);
		// read volume
		istr >> st; if (st != "Volume:") exit(1);
		istr >> st; assets_.back().volume_ = std::stoi(st);
		// read tags
		istr >> st; if (st != "Tags:") exit(1);
		while (istr >> st) {
			if (st == ",") continue;
			if (st == "}") break;
			assets_.back().add_tag(st);
		}
		assets_.back().id_ = assets_.size() - 1;
	}
}
void AssetData::clear() { assets_.clear(); }

void AssetData::add_asset(const Asset& new_asset) {
	assets_.push_back(new_asset);
	assets_.back().id_ = assets_.size() - 1;
}

size_t AssetData::num_assets() const { return assets_.size(); }

void AssetData::debug_print() const {
	for (size_t i = 0; i < num_assets(); i++) {
		std::cout << assets_[i].name_ << ": " << assets_[i].description_ << "\n";
		std::cout << "Unit volume " << assets_[i].volume_ << "\n";
		std::cout << "Tags:";
		std::set<std::string>::const_iterator it = assets_[i].tags_.cbegin();
		while (it != assets_[i].tags_.cend()) std::cout << " " << *it++;
		std::cout << "\n\n";
	}
}

Asset& AssetData::operator[](unsigned int id) { return assets_[id]; }
const Asset& AssetData::operator[](unsigned int id) const { return assets_[id]; }
