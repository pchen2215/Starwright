#ifndef INVENTORY_H
#define INVENTORY_H

class Inventory {
public: // ========================================================================================
	// Class Item handles storage of a specific Asset
	class Item {
		friend class Inventory;
	public:
		inline c_amount reserved() const
			{ return reserved_; }
		inline c_amount quantity() const
			{ return avaliable_ + frozen_; }
		inline c_amount avaliable() const
			{ return avaliable_; }
		inline c_amount frozen() const
			{ return frozen_; }
	private:
		c_amount reserved_ = 0;
		c_amount avaliable_ = 0;
		c_amount frozen_ = 0;
	};
	// ============================================================================================
	inline c_amount max_capacity() const
		{ return m_max_capacity; }
	inline c_amount remaining_capacity() const
		{ return m_remaining_capacity; }
	inline c_amount occupied_capacity() const
		{ return m_max_capacity - m_remaining_capacity; }
	
	bool contains(asset_id_t asset_id, bool consider_reservations = false) const;

	inline Item& operator[](asset_id_t asset_id)
		{ return m_items[asset_id]; }
	inline const Item& operator[](asset_id_t asset_id) const
		{ return m_items.at(asset_id); }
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
