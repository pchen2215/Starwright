#ifndef ASSET_H
#define ASSET_H

class Asset {
	friend class AssetData;
public:
	Asset(const std::string& name = "NULL ASSET", 
		const std::string& description = "NULL ASSET", c_amount volume = 0):
		id_(0), name_(name), description_(description), volume_(volume) { }

	inline const std::string& name() const				{ return name_; }
	inline const std::string& description() const		{ return description_; }
	inline c_amount volume() const						{ return volume_; }
	inline bool has_tag(const std::string& tag) const	{ return tags_.contains(tag); }

	inline void add_tag(const std::string& new_tag)		{ tags_.insert(new_tag); }
private:
	asset_id_t id_;
	std::string name_;
	std::string description_;
	c_amount volume_;
	std::set<std::string> tags_;
};

#endif
