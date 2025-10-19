#ifndef __ASSET_DATABASE_H
#define __ASSET_DATABASE_H

// Same-directory headers
#include "asset.h"

namespace db {

    class AssetDatabase {
    public:
        AssetDatabase() = default;

        /// <summary>
        /// Creates a new asset.
        /// </summary>
        /// <param name="name">The name of the asset.</param>
        /// <param name="description">The description of the asset.</param>
        /// <param name="size">The unit size of the asset, in m^3.</param>
        /// <param name="tags">Any tags to associate with the asset.</param>
        /// <returns>The ID of the new asset.</returns>
        id_t make_asset(const std::string& name, const std::string& description,
                        uint64 size, const std::vector<std::string>& tags);

        /// <summary>
        /// Creates a new asset tag.
        /// </summary>
        /// <param name="name">The name of the tag.</param>
        /// <returns>The ID of the new tag.</returns>
        id_t make_asset_tag(const std::string& name);

        /// <summary>
        /// Retrieves the data for an asset class.
        /// </summary>
        /// <param name="id">The ID of the asset.</param>
        /// <returns>The asset.</returns>
        const asset& get_asset(id_t id) const;

    private:
        std::vector<asset> _assets;
        std::vector<std::string> _tags;
    };

}

#endif
