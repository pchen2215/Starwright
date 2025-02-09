#ifndef ASSET_H
#define ASSET_H

class Asset {
    friend class AssetData;
public:
    Asset(const std::string& name = "NULL ASSET",
          const std::string& description = "NULL ASSET",
          c_amount volume = 0);

    const std::string& name() const;
    const std::string& description() const;
    c_amount volume() const;
    bool has_tag(const std::string& tag) const;

    void add_tag(const std::string& new_tag);
private:
    asset_id_t m_id;
    std::string m_name;
    std::string m_description;
    c_amount m_volume;
    std::set<std::string> m_tags;
};

#endif
