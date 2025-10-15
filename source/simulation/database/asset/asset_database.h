#ifndef __ASSET_DATABASE_H
#define __ASSET_DATABASE_H

// Same-directory headers
#include "asset.h"

namespace db {

    class AssetDatabase {
    public:
        AssetDatabase() = default;

        // Subscript operator
        asset& operator[](asset_ID id);
        const asset& operator[](asset_ID id) const;

    private:
        std::vector<asset> _assets;

    };

}

#endif
