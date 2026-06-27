#include "cfg.h"
#include <fstream>

// ================================================================================================

static constexpr std::pair<std::string_view, bool> VALID_BOOLEANS[] = {
    { "true", true },   { "false", false },
    { "t", true },      { "f", false },
    { "yes", true },    { "no", false },
    { "y", true },      { "n", false },
};

// ================================================================================================

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

static void extract_header(const std::string& line, std::string& type, std::string& label) {
    const char* ch = line.data();

    while (is_space(*ch) || *ch == '[') { ch++; }
    while (!is_space(*ch) && *ch != ']') {
        type.push_back(*ch);
        ch++;
    }

    while (is_space(*ch) && *ch != ']') { ch++; }
    while (!is_space(*ch) && *ch != ']') {
        label.push_back(*ch);
        ch++;
    }
}

static void extract_field(const std::string& line, std::string& field, std::string& value) {
    u32 i = 0;

    while (is_space(line[i])) { i++; }
    while (!is_space(line[i]) && line[i] != '=') {
        field.push_back(line[i]);
        i++;
    }

    while (is_space(line[i]) || line[i] == '=') { i++; }
    if (line[i] == '"') {
        value = line.substr(i, line.find_last_of('"') - i + 1);
    } else while (!is_space(line[i]) && i < line.size()) {
        value.push_back(line[i]);
        i++;
    }
}

static sys::cfg::val extract_value(const std::string& value) {
    switch (value.front()) {
        case '&':
            return sys::cfg::ref(value.substr(1));
        case '"':
            return value.substr(1, value.size() - 2);
        default: break;
    }

    for (const auto& [st, val]: VALID_BOOLEANS) {
        if (value == st) { return val; }
    }

    if (value.contains('.')) { return (f64)std::stod(value); }
    if (value.front() == '-') { return (i64)std::stoll(value); }
    return (u64)std::stoull(value);
}

// ================================================================================================

sys::cfg::document sys::cfg::parse(const std::string& path) {
    document doc;

    std::ifstream file(path);
    std::string buf;

    entry* curr = nullptr;
    while (std::getline(file, buf)) {

        // Discard comments
        {
            const auto pos = buf.find('#');
            if (pos != std::string::npos) { buf.erase(pos); }
        }

        if (std::all_of(buf.begin(), buf.end(), &is_space)) { continue; }

        if (buf.contains('[')) { // parse header

            std::string type;
            std::string label;
            extract_header(buf, type, label);

            if (!label.empty()) { doc.by_label[label] = doc.entries.size(); }
            curr = &doc.entries.emplace_back();
            curr->init(type, label);

        } else { // parse field

            std::string field;
            std::string value;
            extract_field(buf, field, value);
            curr->populate(field, extract_value(value));

        }
    }

    return doc;
}

// ================================================================================================
