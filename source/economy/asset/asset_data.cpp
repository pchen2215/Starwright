#include "asset_data.h"

// ================================================================================================
// CLASS ASSETDATA DEFINITION

std::vector<Asset> AssetData::assets_ = std::vector<Asset>();
std::unordered_map<std::string, std::unordered_set<asset_id_t>> AssetData::assets_by_tag_
	= std::unordered_map<std::string, std::unordered_set<asset_id_t>>();

void AssetData::load(std::istream& file) {
	// create null asset
	assets_.push_back(Asset());
	// begin read
	while (file.peek() != EOF) {
		std::string buffer;
		// read name
		std::string name;
		file >> name >> buffer;
		while (buffer != "{") {
			name += " " + buffer;
			file >> buffer;
		}
		// read description
		std::string description;
		file >> buffer >> description >> buffer;
		while (buffer != "Volume:") {
			description += " " + buffer;
			file >> buffer;
		}
		// read volume
		file >> buffer;
		c_amount volume = std::stoi(buffer);
		// create asset
		Asset new_asset(name, description, volume);
		// read tags
		std::string tag;
		file >> buffer >> buffer;
		while (buffer != "}") {
			if (buffer == ",") {
				new_asset.add_tag(tag);
				tag.clear();
			} else if (tag.empty()) {
				tag = buffer;
			} else tag += " " + buffer;
			file >> buffer;
		}
		if (!tag.empty()) {
			new_asset.add_tag(tag);
		}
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
