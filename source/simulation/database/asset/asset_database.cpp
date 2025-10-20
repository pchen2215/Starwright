#include "asset_database.h"

size_t db::AssetDatabase::asset_count() const { return _assets.size(); }
size_t db::AssetDatabase::asset_tag_count() const { return _tags.size(); }

id_t db::AssetDatabase::make_asset(const std::string& name, const std::string& description,
                                   uint64 size) {
    asset& asset = _assets.emplace_back(name, description, size);
    std::fill(asset.tags.begin(), asset.tags.end(), ID_NULL);
    return _assets.size() - 1;
}

id_t db::AssetDatabase::make_asset(const std::string& name, const std::string& description,
                                   uint64 size, const std::vector<std::string>& tags) {
    id_t id = make_asset(name, description, size);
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

id_t db::AssetDatabase::make_asset_tag(const std::string& name) {
    _tags.emplace_back(name);
    return _tags.size() - 1;
}

const db::asset& db::AssetDatabase::get_asset(id_t id) const { return _assets[id]; }
const std::string& db::AssetDatabase::get_tag(id_t id) const { return _tags[id]; }
