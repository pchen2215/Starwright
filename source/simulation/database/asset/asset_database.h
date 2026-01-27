#ifndef __ASSET_DATABASE_H
#define __ASSET_DATABASE_H

// Lower-level headers
#include "asset.h"

namespace db {

    class AssetDatabase {
    public:
        AssetDatabase() = default;

        /// <summary>
        /// Loads the asset database from a file.
        /// </summary>
        /// <param name="file">The file.</param>
        void load(const std::string& file);

        /// <summary>
        /// Saves the asset database to a file.
        /// </summary>
        /// <param name="file">The file.</param>
        void save(const std::string& file) const;

        /// <summary>
        /// Retrieves the number of assets in the database.
        /// </summary>
        /// <returns>The number of assets in the database.</returns>
        size_t asset_count() const;

        /// <summary>
        /// Retrieves the number of asset tags in the database.
        /// </summary>
        /// <returns>The number of asset tags in the database.</returns>
        size_t asset_tag_count() const;

        /// <summary>
        /// Creates a new asset.
        /// </summary>
        /// <param name="name">The name of the asset.</param>
        /// <param name="description">The description of the asset.</param>
        /// <param name="size">The unit size of the asset, in m^3.</param>
        /// <returns>The ID of the new asset.</returns>
        uint32 make_asset(const std::string& name, const std::string& description,
                        uint64 size);

        /// <summary>
        /// Creates a new asset.
        /// </summary>
        /// <param name="name">The name of the asset.</param>
        /// <param name="description">The description of the asset.</param>
        /// <param name="size">The unit size of the asset, in m^3.</param>
        /// <param name="tags">Any tags to associate with the asset.</param>
        /// <returns>The ID of the new asset.</returns>
        uint32 make_asset(const std::string& name, const std::string& description,
                        uint64 size, const std::vector<std::string>& tags);

        /// <summary>
        /// Creates a new asset tag.
        /// </summary>
        /// <param name="name">The name of the tag.</param>
        /// <returns>The ID of the new tag.</returns>
        uint32 make_asset_tag(const std::string& name);

        /// <summary>
        /// Retrieves the data for an asset class.
        /// </summary>
        /// <param name="id">The ID of the asset.</param>
        /// <returns>The asset.</returns>
        const asset& get_asset(uint32 id) const;

        /// <summary>
        /// Retrieves the name of an asset tag.
        /// </summary>
        /// <param name="id">The ID of the asset tag.</param>
        /// <returns>The name of the asset tag.</returns>
        const std::string& get_tag(uint32 id) const;

    private:
        std::vector<asset> _assets;
        std::vector<std::string> _tags;
    };

}

#endif
