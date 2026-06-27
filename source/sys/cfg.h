#ifndef __CFG_H
#define __CFG_H

#include <variant>

namespace sys::cfg {

    struct ref {
        std::string label;
    };

    using val = std::variant<ref, std::string, bool, f64, u64, i64>;

// ================================================================================================
// sys::cfg::entry CLASS DEFINITION

    class entry {
    public: // ==========================================================================

        void init(const std::string& type, const std::string& label) {
            _type = type;
            _label = label;
        }

        void populate(const std::string& field, const val& val) {
            _fields[field] = val;
        }

        // ==============================================================================
        // ACCESS

        const std::string& type() const { return _type; }
        const std::string& label() const { return _label; }

        template <typename T>
        T& get(const std::string& field) {
            return std::get<T>(_fields[field]);
        }

        template <typename T>
        const T& get(const std::string& field) const {
            return std::get<T>(_fields.at(field));
        }

    private: // =========================================================================

        std::string _type;
        std::string _label;
        std::unordered_map<std::string, val> _fields;

    };

    struct document {
    public:
        std::vector<entry> entries;
        std::unordered_map<std::string, u32> by_label;
    };

// ================================================================================================
// RUNTIME FUNCTIONALITY

    document parse(const std::string& path);

}

#endif
