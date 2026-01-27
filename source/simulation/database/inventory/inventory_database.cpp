#include "inventory_database.h"
#include <filesystem>
#include <fstream>

void db::InventoryDatabase::load(const std::string& file) {
    std::ifstream istr;
    istr.open(file);

    // Read file
    std::string line;
    while (std::getline(istr, line)) if (!line.empty()) {
        assert(line == "{");

        // Read inventory data
        std::getline(istr, line);
        uint32 id = std::stoi(line);
        std::getline(istr, line);
        uint64 capacity = std::stoi(line);
        std::getline(istr, line);
        uint64 occupied = std::stoi(line);

        // Read items
        std::unordered_map<uint32, uint64> items;
        std::getline(istr, line);
        std::stringstream sstr(line);
        while (std::getline(sstr, line, ' ')) {
            uint32 asset = std::stoi(line);
            std::getline(sstr, line, ' ');
            uint64 quantity = std::stoi(line);
            items[asset] = quantity;
        }

        // Create inventory
        _inventories.emplace_at(id, capacity, occupied);
        _inventories[id].items = std::move(items);
        std::getline(istr, line);
        assert(line == "}");
    }

    // Close file
    istr.close();
}

void db::InventoryDatabase::save(const std::string& file) const {
    std::ofstream ostr;
    ostr.open(file + "~");

    // Write inventories
    for (auto it = _inventories.begin(); it != _inventories.end(); it++) {
        const inventory& inv = *it;
        if (it != _inventories.begin()) { ostr << "\n"; }
        ostr << "{\n";
        ostr << it.key().idx() << "\n";
        ostr << inv.capacity << "\n";
        ostr << inv.occupied << "\n";

        // Write items
        for (auto it = inv.items.begin(); it != inv.items.end(); it++) {
            if (it != inv.items.begin()) { ostr << " "; }
            ostr << it->first << " " << it->second;
        }
        ostr << "\n}\n";
    }

    // Move file to final location
    ostr.close();
    std::filesystem::rename(file + "~", file);
}

uint32 db::InventoryDatabase::make_inventory(uint64 capacity) {
    return _inventories.emplace(capacity).idx();
}

void db::InventoryDatabase::destroy_inventory(uint32 id) {
    _inventories.erase(id);
}

db::inventory& db::InventoryDatabase::get_inventory(uint32 id) {
    return _inventories[id];
}

const db::inventory& db::InventoryDatabase::get_inventory(uint32 id) const {
    return _inventories[id];
}
