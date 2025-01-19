#ifndef ASSET_H
#define ASSET_H

class Asset {
	friend class AssetManager;
public:
	const std::string& name() const;
	const std::string& description() const;
	c_amount volume() const;

	void set_name(const std::string& name);
	void set_description(const std::string& description);
	void set_volume(c_amount volume);
	void add_tag(const std::string& new_tag);
	void remove_tag(const std::string& tag);
private:
	asset_id_t id_ = 0;
	std::string name_ = "UNKNOWN_ASSET";
	std::string description_ = "UNKNOWN_ASSET";
	c_amount volume_ = 0; // volume of a single unit in hundredths of m^3
	std::set<std::string> tags_;
};

#endif
