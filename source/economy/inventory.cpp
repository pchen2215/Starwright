#include "inventory.h"

// ================================================================================================
// CLASS INVENTORY DEFINITION

void Inventory::reserve(asset_id_t asset_id, c_amount quantity) {
	m_items[asset_id].reserved_ += quantity;
	// TODO: adjust capacity appropriately (use volume instead of absolute quantity)
	m_remaining_capacity -= quantity;
}
void Inventory::unreserve(asset_id_t asset_id, c_amount quantity) {
	m_items[asset_id].reserved_ -= quantity;
	// TODO: adjust capacity appropriately (use volume instead of absolute quantity)
	m_remaining_capacity += quantity;
}

void Inventory::add(asset_id_t asset_id, c_amount quantity) {
	m_items[asset_id].reserved_ -= quantity;
	m_items[asset_id].avaliable_ += quantity;
}
void Inventory::direct_add(asset_id_t asset_id, c_amount quantity) {
	m_items[asset_id].avaliable_ += quantity;
	// TODO: adjust capacity appropriately (use volume instead of absolute quantity)
	m_remaining_capacity -= quantity;
}
void Inventory::remove(asset_id_t asset_id, c_amount quantity) {
	m_items[asset_id].avaliable_ -= quantity;
	// TODO: adjust capacity appropriately (use volume instead of absolute quantity)
	m_remaining_capacity += quantity;
}

void Inventory::freeze(asset_id_t asset_id, c_amount quantity) {
	m_items[asset_id].avaliable_ -= quantity;
	m_items[asset_id].frozen_ += quantity;
}
void Inventory::unfreeze(asset_id_t asset_id, c_amount quantity) {
	m_items[asset_id].avaliable_ += quantity;
	m_items[asset_id].frozen_ -= quantity;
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

bool Inventory::contains(asset_id_t asset_id, bool consider_reservations) const {
	if (!m_items.contains(asset_id)) {
		return false;
	} else if (consider_reservations) {
		return m_items.at(asset_id).quantity() + m_items.at(asset_id).reserved_ != 0;
	} else return m_items.at(asset_id).quantity() != 0;
}

// ================================================================================================
