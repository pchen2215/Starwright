#ifndef INVENTORY_H
#define INVENTORY_H

class Inventory {
public: // ========================================================================================
    // Class Item handles storage of a specific Asset
    class Item {
        friend class Inventory;
    public:
        c_amount reserved() const;
        c_amount quantity() const;
        c_amount avaliable() const;
        c_amount frozen() const;
    private:
        c_amount m_reserved = 0;
        c_amount m_avaliable = 0;
        c_amount m_frozen = 0;
    };
    // ============================================================================================
    c_amount max_capacity() const;
    c_amount remaining_capacity() const;
    c_amount occupied_capacity() const;

    bool contains(asset_id_t asset_id, bool consider_reservations = false) const;

    Item& operator[](asset_id_t asset_id);
    const Item& operator[](asset_id_t asset_id) const;
// ============================================================================================
    void reserve(asset_id_t asset_id, c_amount quantity);
    void unreserve(asset_id_t asset_id, c_amount quantity);

    // add items that have been reserved
    void add(asset_id_t asset_id, c_amount quantity);
    // add items without reservation
    void direct_add(asset_id_t asset_id, c_amount quantity);
    void remove(asset_id_t asset_id, c_amount quantity);

    void freeze(asset_id_t asset_id, c_amount quantity);
    void unfreeze(asset_id_t asset_id, c_amount quantity);

    void set_max_capacity(c_amount new_capacity);
private: // =======================================================================================
    std::unordered_map<asset_id_t, Item> m_items;
    c_amount m_max_capacity = 0;
    c_amount m_remaining_capacity = 0;
};

#endif
