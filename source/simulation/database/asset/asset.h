#ifndef __ASSET_H
#define __ASSET_H

namespace db {

    // The maximum number of tags that can be associated with an asset.
    constexpr int MAX_ASSET_TAGS = 32;

    /// <summary>
    /// Struct db::asset contains information about an asset class.
    /// </summary>
    struct asset {
        std::string name;
        std::string description;
        uint64 size = 0; // volume in m^3
        std::array<id_t, MAX_ASSET_TAGS> tags;
    };

}

#endif
