#include "asset.h"

const std::string& Asset::name() const { return name_; }
const std::string& Asset::description() const { return description_; }
c_amount Asset::volume() const { return volume_; }

void Asset::set_name(const std::string& name) { name_ = name; }
void Asset::set_description(const std::string& description) { description_ = description; }
void Asset::set_volume(c_amount volume) { volume_ = volume; }
void Asset::add_tag(const std::string& new_tag) { tags_.insert(new_tag); }
void Asset::remove_tag(const std::string& tag) { tags_.erase(tag); }
