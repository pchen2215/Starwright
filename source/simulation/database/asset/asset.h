#ifndef __ASSET_H
#define __ASSET_H

namespace db {

    // The maximum number of tags that can be associated with an asset.
    constexpr int MAX_ASSET_TAGS = 32;

    /// <summary>
    /// db::asset contains information about an asset class.
    /// </summary>
    struct asset {
        std::string name;
        std::string description;
        uint64 size = 0; // volume in m^3
        std::array<uint32, MAX_ASSET_TAGS> tags;
    };

}

#endif
