#include "asset_database.h"
#include <filesystem>
#include <fstream>

void db::AssetDatabase::load(const std::string& file) {
    std::ifstream istr;
    istr.open(file);

    // Read asset tags
    std::string line;
    std::getline(istr, line);
    assert(line == "{");
    while (std::getline(istr, line)) {
        if (line != "}") {
            make_asset_tag(line);
        } else break;
    }

    // Read assets
    while (std::getline(istr, line)) if (!line.empty()) {
        assert(line == "{");

        // Read asset data
        std::string name;
        std::string description;
        std::string size;
        std::getline(istr, name);
        std::getline(istr, description);
        std::getline(istr, size);

        // Read tags
        std::vector<std::string> tags;
        std::string tag;
        std::getline(istr, line);
        std::stringstream sstr(line);
        while (std::getline(sstr, tag, ',')) { tags.push_back(tag); }

        // Create asset
        make_asset(name, description, std::stoi(size), tags);
        std::getline(istr, line);
        assert (line == "}");
    }

    // Close file
    istr.close();
}

void db::AssetDatabase::save(const std::string& file) const {
    std::ofstream ostr;
    ostr.open(file + "~");

    // Write asset tags
    ostr << "{\n";
    for (const std::string& tag: _tags) { ostr << tag << "\n"; }
    ostr << "}\n";

    // Write assets
    for (size_t i = 0; i < _assets.size(); i++) {
        const db::asset& asset = _assets[i];
        ostr << "\n{\n";
        ostr << asset.name << "\n";
        ostr << asset.description << "\n";
        ostr << asset.size << "\n";

        // Write tags
        for (size_t j = 0; asset.tags[j] != ID_NULL; j++) {
            if (j != 0) { ostr << ","; }
            ostr << _tags[j];
        }
        ostr << "\n}\n";
    }

    // Move file to final location
    ostr.close();
    std::filesystem::rename(file + "~", file);
}

size_t db::AssetDatabase::asset_count() const { return _assets.size(); }
size_t db::AssetDatabase::asset_tag_count() const { return _tags.size(); }

uint32 db::AssetDatabase::make_asset(const std::string& name, const std::string& description,
                                   uint64 size) {
    asset& asset = _assets.emplace_back(name, description, size);
    std::fill(asset.tags.begin(), asset.tags.end(), ID_NULL);
    return _assets.size() - 1;
}

uint32 db::AssetDatabase::make_asset(const std::string& name, const std::string& description,
                                   uint64 size, const std::vector<std::string>& tags) {
    uint32 id = make_asset(name, description, size);
    asset& asset = _assets[id];

    // Generate asset tag array
    assert(tags.size() <= MAX_ASSET_TAGS);
    auto it = asset.tags.begin();
    for (const std::string& tag: tags) for (size_t i = 0; i < _tags.size(); i++) {
        if (_tags[i] == tag) { *(it++) = i; }
    }
    std::sort(asset.tags.begin(), asset.tags.end());

    // Return
    return id;
}

uint32 db::AssetDatabase::make_asset_tag(const std::string& name) {
    _tags.push_back(name);
    return _tags.size() - 1;
}

const db::asset& db::AssetDatabase::get_asset(uint32 id) const { return _assets[id]; }
const std::string& db::AssetDatabase::get_tag(uint32 id) const { return _tags[id]; }
