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
    /// <returns>The ID of the new asset.</returns>
    asset_ID create_asset();

    /// <summary>
    /// Retrieves asset data from the module.
    /// </summary>
    /// <param name="id">The ID of the asset.</param>
    /// <returns>The asset data.</returns>
    asset& get_asset(asset_ID id);

    /// <summary>
    /// Retrieves asset data from the module.
    /// </summary>
    /// <param name="id">The ID of the asset.</param>
    /// <returns>The asset data.</returns>
    const asset& get_asset(asset_ID id) const;

private:
    std::vector<asset> _assets;
};

#endif
