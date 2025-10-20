#include "database.h"
#include <fstream>
#include <sstream>

/// <summary>
/// Loads asset tags from the provided file into a database.
/// </summary>
/// <param name="dbase">The database.</param>
/// <param name="file">The file.</param>
static void load_asset_tags(database& dbase, const std::string& file);

/// <summary>
/// Saves asset tags from the provided database into a file.
/// </summary>
/// <param name="dbase">The database.</param>
/// <param name="file">The file.</param>
static void save_asset_tags(const database& dbase, const std::string& file);

/// <summary>
/// Loads assets from the provided file into a database.
/// </summary>
/// <param name="dbase">The database.</param>
/// <param name="file">The file.</param>
static void load_assets(database& dbase, const std::string& file);

/// <summary>
/// Saves assets from the provided database into a file.
/// </summary>
/// <param name="dbase">The database.</param>
/// <param name="file">The file.</param>
static void save_assets(const database& dbase, const std::string& file);

void db::load(database& dbase, const std::filesystem::path& dir) {
    assert(std::filesystem::exists(dir));
    assert(std::filesystem::is_directory(dir));
    std::string file;

    // Load asset tags
    file = dir.string() + "/asset_tags.txt";
    load_asset_tags(dbase, file);

    // Load assets
    file = dir.string() + "/assets.txt";
    load_assets(dbase, file);
}

void db::save(const database& dbase, const std::filesystem::path& dir) {
    // Create directory if it does not exist
    if (!std::filesystem::exists(dir)) { std::filesystem::create_directory(dir); }
    assert(std::filesystem::is_directory(dir));
    std::string file;

    // Save asset tags
    file = dir.string() + "/asset_tags.txt";
    save_asset_tags(dbase, file);

    // Save asserts
    file = dir.string() + "/assets.txt";
    save_assets(dbase, file);
}

void load_asset_tags(database& dbase, const std::string& file) {
    std::ifstream istr;
    std::string line;

    // Read file
    istr.open(file);
    while (std::getline(istr, line)) { dbase.assets.make_asset_tag(line); }
    istr.close();
}

void save_asset_tags(const database& dbase, const std::string& file) {
    std::ofstream ostr;
    ostr.open(file + "~");

    // Write file
    for (id_t id = 0; id < dbase.assets.asset_tag_count(); id++) {
        ostr << dbase.assets.get_tag(id) << "\n";
    }
    ostr.close();

    // Move file to final location
    std::filesystem::rename(file + "~", file);
}

void load_assets(database& dbase, const std::string& file) {
    std::ifstream istr;
    std::string line;

    // Read file
    istr.open(file);
    while (std::getline(istr, line)) if (!line.empty()) {
        assert(line == "{");

        // Read asset data
        std::string name;
        std::string description;
        std::string size;
        std::getline(istr, name);
        std::getline(istr, description);
        std::getline(istr, size);

        // Read tags
        std::vector<std::string> tags;
        std::string tag;
        std::getline(istr, line);
        std::stringstream sstr(line);
        while (std::getline(sstr, tag, ',')) { tags.push_back(tag); }

        // Create asset
        dbase.assets.make_asset(name, description, std::stoi(size), tags);
        std::getline(istr, line);
        assert (line == "}");
    }

    // Close file
    istr.close();
}

void save_assets(const database& dbase, const std::string& file) {
    std::ofstream ostr;
    ostr.open(file + "~");

    // Write file
    for (size_t i = 0; i < dbase.assets.asset_count(); i++) {
        const db::asset& asset = dbase.assets.get_asset(i);
        if (i != 0) { ostr << "\n"; }
        ostr << "{\n";
        ostr << asset.name << "\n";
        ostr << asset.description << "\n";
        ostr << asset.size << "\n";

        // Write tags
        for (size_t j = 0; asset.tags[j] != ID_NULL; j++) {
            if (j != 0) { ostr << ","; }
            ostr << dbase.assets.get_tag(asset.tags[j]);
        }
        ostr << "\n}\n";
    }
    ostr.close();

    // Move file to final location;
    std::filesystem::rename(file + "~", file);
}
