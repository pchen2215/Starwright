#ifndef ASSET_H
#define ASSET_H

class Asset {
	friend class AssetData;
public:
	Asset(const std::string& name = "NULL ASSET", 
		const std::string& description = "NULL ASSET", c_amount volume = 0):
		m_id(0), m_name(name), m_description(description), m_volume(volume) { }

	inline const std::string& name() const
		{ return m_name; }
	inline const std::string& description() const
		{ return m_description; }
	inline c_amount volume() const
		{ return m_volume; }
	inline bool has_tag(const std::string& tag) const
		{ return m_tags.contains(tag); }

	inline void add_tag(const std::string& new_tag)
		{ m_tags.insert(new_tag); }
private:
	asset_id_t m_id;
	std::string m_name;
	std::string m_description;
	c_amount m_volume;
	std::set<std::string> m_tags;
};

#endif
