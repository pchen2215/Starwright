#include "asset_data.h"

// ================================================================================================
// CLASS ASSETDATA DEFINITION

std::vector<Asset> AssetData::assets_ = std::vector<Asset>();
std::unordered_map<std::string, std::unordered_set<asset_id_t>> AssetData::assets_by_tag_
	= std::unordered_map<std::string, std::unordered_set<asset_id_t>>();

void AssetData::load(std::istream& istr) {
	// create null asset
	assets_.push_back(Asset());

	std::string buffer;
	std::string name;
	std::string description;
	c_amount volume;
	std::string tag;

	// begin read
	while (istr.peek() != EOF) {
		assert(istr.peek() == '{');
		// read name
		istr >> buffer; assert(buffer == "Name:");
		name.clear();
		istr >> name;
		while (istr >> buffer) {
			if (buffer == "Description:") {
				break;
			} else name += " " + buffer;
		}
		// read description
		description.clear();
		istr >> description;
		while (istr >> buffer) {
			if (buffer == "Volume:") {
				break;
			}
			else description += " " + buffer;
		}
		// read volume
		istr >> buffer;
		volume = std::stoi(buffer);
		// create asset
		Asset new_asset(name, description, volume);
		// read tags
		while (istr.peek() != '}') {
			istr >> buffer >> tag;
			new_asset.add_tag(tag);
		}
		istr >> buffer;
		// add asset
		add_asset(new_asset);
	}
}

void AssetData::add_asset(const Asset& new_asset) {
	assets_.push_back(new_asset);
	assets_.back().id_ = assets_.size() - 1;
	for (const std::string& tag: new_asset.tags_) {
		assets_by_tag_[tag].insert(new_asset.id_);
	}
}

// ================================================================================================

void AssetData::debug_print() const {
	for (const Asset& asset: assets_) {
		std::cout << asset.name_ << ": " << asset.description_ << "\n";
		std::cout << "Unit volume " << asset.volume_ << "\n";
		std::cout << "Tags:";
		for (const std::string& tag: asset.tags_) {
			std::cout << " " << tag;
		}
		std::cout << "\n\n";
	}
}

// ================================================================================================
