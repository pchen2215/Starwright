#ifndef __ASSET_MODULE_H
#define __ASSET_MODULE_H

// Same-directory headers
#include "asset.h"
#include "include.h"

// Other-directory headers
#include "common/data_structures/index_map.h"

class AssetModule {
public:
    AssetModule() = default;

    /// <summary>
    /// Creates a new asset.
    /// </summary>
    /// <param name="name">The name of the asset.</param>
    /// <param name="size">The unit size of the asset.</param>
    /// <returns>The ID of the new asset.</returns>
    asset_ID create_asset(const std::string& name, uint64 size);

    /// <summary>
    /// Retrieves asset data from the module.
    /// </summary>
    /// <param name="id">The ID of the asset.</param>
    /// <returns>The asset data.</returns>
    const asset& get_asset(asset_ID id) const;

    /// <summary>
    /// Sets the name of an asset.
    /// </summary>
    /// <param name="id">The ID of the asset.</param>
    /// <param name="name">The new name of the asset.</param>
    void set_name(asset_ID id, const std::string& name);

    /// <summary>
    /// Sets the unit size of an asset.
    /// </summary>
    /// <param name="id">The ID of the asset.</param>
    /// <param name="size">The new unit size of the asset.</param>
    void set_size(asset_ID id, uint64 size);

private:
    std::vector<asset> _assets;
};

#endif
