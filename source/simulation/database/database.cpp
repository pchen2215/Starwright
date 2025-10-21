#include "database.h"
#include <filesystem>

void db::load(database& dbase, const std::string& dir) {
    assert(std::filesystem::exists(dir));
    assert(std::filesystem::is_directory(dir));
    std::string file;

    // Load assets
    dbase.assets.load(dir + "/assets.txt");
}

void db::save(const database& dbase, const std::string& dir) {
    // Create directory if it does not exist
    if (!std::filesystem::exists(dir)) { std::filesystem::create_directory(dir); }
    assert(std::filesystem::is_directory(dir));

    // Save assets
    dbase.assets.save(dir + "/assets.txt");
}
