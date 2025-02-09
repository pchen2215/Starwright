#include "inventory.h"

// ================================================================================================
// CLASS ITEM DEFINITION

c_amount Inventory::Item::reserved() const {
    return m_reserved;
}
c_amount Inventory::Item::quantity() const {
    return m_avaliable + m_frozen;
}
c_amount Inventory::Item::avaliable() const {
    return m_avaliable;
}
c_amount Inventory::Item::frozen() const {
    return m_frozen;
}

// ================================================================================================
// CLASS INVENTORY DEFINITION

c_amount Inventory::max_capacity() const {
    return m_max_capacity;
}
c_amount Inventory::remaining_capacity() const {
    return m_remaining_capacity;
}
c_amount Inventory::occupied_capacity() const {
    return m_max_capacity - m_remaining_capacity;
}

bool Inventory::contains(asset_id_t asset_id, bool consider_reservations) const {
    if (!m_items.contains(asset_id)) {
        return false;
    } else if (consider_reservations) {
        return m_items.at(asset_id).quantity() + m_items.at(asset_id).m_reserved != 0;
    } else return m_items.at(asset_id).quantity() != 0;
}

Inventory::Item& Inventory::operator[](asset_id_t asset_id) {
    return m_items[asset_id];
}
const Inventory::Item& Inventory::operator[](asset_id_t asset_id) const {
    return m_items.at(asset_id);
}

void Inventory::reserve(asset_id_t asset_id, c_amount quantity) {
    m_items[asset_id].m_reserved += quantity;
    // TODO: adjust capacity appropriately (use volume instead of absolute quantity)
    m_remaining_capacity -= quantity;
}
void Inventory::unreserve(asset_id_t asset_id, c_amount quantity) {
    m_items[asset_id].m_reserved -= quantity;
    // TODO: adjust capacity appropriately (use volume instead of absolute quantity)
    m_remaining_capacity += quantity;
}

void Inventory::add(asset_id_t asset_id, c_amount quantity) {
    m_items[asset_id].m_reserved -= quantity;
    m_items[asset_id].m_avaliable += quantity;
}
void Inventory::direct_add(asset_id_t asset_id, c_amount quantity) {
    m_items[asset_id].m_avaliable += quantity;
    // TODO: adjust capacity appropriately (use volume instead of absolute quantity)
    m_remaining_capacity -= quantity;
}
void Inventory::remove(asset_id_t asset_id, c_amount quantity) {
    m_items[asset_id].m_avaliable -= quantity;
    // TODO: adjust capacity appropriately (use volume instead of absolute quantity)
    m_remaining_capacity += quantity;
}

void Inventory::freeze(asset_id_t asset_id, c_amount quantity) {
    m_items[asset_id].m_avaliable -= quantity;
    m_items[asset_id].m_frozen += quantity;
}
void Inventory::unfreeze(asset_id_t asset_id, c_amount quantity) {
    m_items[asset_id].m_avaliable += quantity;
    m_items[asset_id].m_frozen -= quantity;
}

void Inventory::set_max_capacity(c_amount new_capacity) {
    c_amount diff = 0;
    if (new_capacity != m_max_capacity) {
        if (new_capacity > m_max_capacity) {
            diff = new_capacity - m_max_capacity;
            m_max_capacity += diff;
            m_remaining_capacity += diff;
        } else {
            diff = m_max_capacity - new_capacity;
            m_max_capacity -= diff;
            m_remaining_capacity -= diff;
        }
    }
}


// ================================================================================================
