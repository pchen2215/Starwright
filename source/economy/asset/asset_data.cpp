#include "asset_data.h"

// ================================================================================================
// CLASS ASSETDATA DEFINITION

std::vector<Asset> AssetData::m_assets = std::vector<Asset>();
std::unordered_map<std::string, std::unordered_set<asset_id_t>> AssetData::m_assets_by_tags
= std::unordered_map<std::string, std::unordered_set<asset_id_t>>();

void AssetData::load(std::istream& file) {
    // create null asset
    m_assets.push_back(Asset());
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

void AssetData::clear() {
    m_assets.clear();
    m_assets_by_tags.clear();
}

void AssetData::add_asset(const Asset& new_asset) {
    m_assets.push_back(new_asset);
    m_assets.back().m_id = m_assets.size() - 1;
    for (const std::string& tag : new_asset.m_tags) {
        m_assets_by_tags[tag].insert(new_asset.m_id);
    }
}

size_t AssetData::num_assets() const {
    return m_assets.size();
}

const std::unordered_set<asset_id_t>& AssetData::assets_with_tag(const std::string& tag) const {
    return m_assets_by_tags[tag];
}

Asset& AssetData::operator[](asset_id_t id) {
    return m_assets[id];
}
const Asset& AssetData::operator[](asset_id_t id) const {
    return m_assets[id];
}

// ================================================================================================

void AssetData::debug_print() const {
    for (const Asset& asset : m_assets) {
        std::cout << asset.m_name << ": " << asset.m_description << "\n";
        std::cout << "Unit volume " << asset.m_volume << "\n";
        std::cout << "Tags:";
        for (const std::string& tag : asset.m_tags) {
            std::cout << " " << tag;
        }
        std::cout << "\n\n";
    }
}

// ================================================================================================
