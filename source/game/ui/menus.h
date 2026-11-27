#pragma once
#include "simulation/core.h"
#include "engine/ui/ui.h"

namespace ui {

// ================================================================================================
// menu_manager CLASS DEFINITION

    class menu_manager {
    private: // =========================================================================
        // MENU TYPES

        struct base_menu {
            ui::window win;
            mat::vec2f init_pos;

            virtual ~base_menu() = default;
            virtual void open(const sim::state& sim) = 0;
            virtual void cleanup(menu_manager* man) { }
        };

        struct planet_menu: public base_menu {
            entt::entity entity = entt::null;

            void open(const sim::state& sim) final;
            void cleanup(menu_manager* man) final;
        };

    public: // ==========================================================================

        ~menu_manager() {
            close_all();
        }

        // ==============================================================================
        // MENU REGISTRATION

        void add_planet_menu(entt::entity e, mat::vec2f pos) {
            if (_already_open.contains(e)) { return; }

            planet_menu* menu = new planet_menu;
            menu->init_pos = pos;
            menu->entity = e;
            _menus.push_back(menu);
            _already_open.insert(e);
        }

        // ==============================================================================
        // RUNTIME FUNCTIONALITY

        void open_all(const sim::state& sim) {
            u32 i = 0;
            while (i < _menus.size()) {
                base_menu* menu = _menus[i];
                menu->open(sim);
                if (!menu->win.is_open) {
                    menu->cleanup(this);
                    delete menu;
                    _menus[i] = _menus.back();
                    _menus.pop_back();
                } else i++;
            }
        }

        void close_all() {
            for (base_menu* menu: _menus) {
                menu->cleanup(this);
                delete menu;
            }
            _menus.clear();
            assert(_already_open.empty());
        }

    private: // =========================================================================

        std::vector<base_menu*> _menus;
        std::set<entt::entity> _already_open;

    };

}

// ================================================================================================
