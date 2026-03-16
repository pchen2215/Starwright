#ifndef __GUI_TAB_BAR_H
#define __GUI_TAB_BAR_H

// =======================================================================================

#include "base.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::widget {

// =======================================================================================
// tab_bar CLASS DEFINITION
// =======================================================================================

    class tab_bar: public base<tgui::Group> {
    private: // ==================================================================
        // PRIVATE MEMBERS

        // Weak pointer aliases
        using weak_ptr_button = std::weak_ptr<tgui::Button>;
        using weak_ptr_panel = std::weak_ptr<tgui::Panel>;

        // Tab types
        using tab = std::pair<tgui::Button::Ptr, tgui::Panel::Ptr>;
        using weak_tab = std::pair<weak_ptr_button, weak_ptr_panel>;

        /// <summary>
        /// Converts a weak tab to a strong tab.
        /// </summary>
        /// <param name="t">The weak tab.</param>
        /// <returns>The strong tab.</returns>
        static tab weak_to_strong(const weak_tab t) {
            return { t.first.lock(), t.second.lock() };
        }

        /// <summary>
        /// Converts a strong tab to a weak tab.
        /// </summary>
        /// <param name="t">The strong tab.</param>
        /// <returns>The weak tab.</returns>
        static weak_tab strong_to_weak(const tab t) {
            return { t.first, t.second };
        }

        // Constants
        static constexpr tgui::Borders TAB_DEFAULT_BORDERS = { 0, 1, 1, 1 };

    public: // ===================================================================
        // PUBLIC MEMBERS

        static constexpr f32 AUTO_WIDTH = -1;

        // =======================================================================
        // CONSTRUCTORS

        // Default constructor
        tab_bar():
            _left_border(0), _right_border(0), _tab_width(AUTO_WIDTH) { }

        // Delete copy constructor
        tab_bar(const tab_bar&) = delete;

        // Delete move constructor
        tab_bar(tab_bar&&) = delete;

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the tab_bar.
        /// </summary>
        void init() {
            assert(_tabs.empty());
            _base = tgui::Group::create();

            // Create tab level
            _tab_level = tgui::Panel::create();
            _tab_level->setAutoLayout(tgui::AutoLayout::Top);
            _base->add(_tab_level);

            // Create content group
            _content = tgui::Panel::create();
            _content->setAutoLayout(tgui::AutoLayout::Fill);
            _base->add(_content);

            // Create tab layout
            _tab_layout = tgui::HorizontalLayout::create();
            if (_tab_width == AUTO_WIDTH) {
                _tab_layout->setAutoLayout(tgui::AutoLayout::Fill);
            } else _tab_layout->setAutoLayout(tgui::AutoLayout::Left);

            // Create filling panel
            _filling = tgui::Panel::create();
            {
                _filling->setAutoLayout(tgui::AutoLayout::Fill);
                _filling->getRenderer()->setBorders({ 0, 0, 0, 1 });
            }
            _tab_level->add(_filling);
        }

        // =======================================================================
        // WIDGET MODIFIERS

        /// <summary>
        /// Sets the size of the widget.
        /// </summary>
        /// <param name="size">The size.</param>
        void set_size(const tgui::Layout2d& size) {
            _base->setSize(size);
        }

        /// <summary>
        /// Sets the size of the widget.
        /// </summary>
        /// <param name="w">The width.</param>
        /// <param name="h">The height.</param>
        void set_size(const tgui::Layout& w, const tgui::Layout& h) {
            _base->setSize(w, h);
        }

        /// <summary>
        /// Sets the height of the tab buttons.
        /// </summary>
        /// <param name="h">The height.</param>
        void set_tabs_height(const f32 h) {
            _tab_level->setHeight(h);
        }

        /// <summary>
        /// Sets the width of the tab buttons.
        /// </summary>
        /// <param name="w">The width, or tab_bar::AUTO_WIDTH to evenly space tabs
        /// across the horizontal space.</param>
        void set_tabs_width(const f32 w) {
            // Set tab layout
            if (w == AUTO_WIDTH) {
                _tab_layout->setAutoLayout(tgui::AutoLayout::Fill);
            } else _tab_layout->setAutoLayout(tgui::AutoLayout::Left);

            // Case for switching from auto width to fixed width
            if (_tab_width == AUTO_WIDTH) {
                assert(_tab_layout->getAutoLayout() == tgui::AutoLayout::Left);
                _tab_level->removeAllWidgets();
                if (!_tabs.empty()) {
                    _tab_layout->setWidth(w * _tabs.size());
                    _tab_level->add(_tab_layout);
                }
                _tab_level->add(_filling);

            // Case for switching from fixed width to auto width
            } else if (w == AUTO_WIDTH) {
                assert(_tab_layout->getAutoLayout() == tgui::AutoLayout::Fill);
                _tab_level->removeAllWidgets();
                if (_tabs.empty()) {
                    _tab_level->add(_filling);
                } _tab_level->add(_tab_layout);

            // Case for switching from fixed width to fixed width 
            } else if (!_tabs.empty()) {
                assert(_tab_layout->getAutoLayout() == tgui::AutoLayout::Left);
                _tab_layout->setWidth(w * _tabs.size());
            }

            // Update state
            _tab_width = w;
            reapply_borders();
        }

        /// <summary>
        /// Sets the borders of the widget. The top border will be ignored.
        /// </summary>
        /// <param name="b">The borders.</param>
        void set_borders(const tgui::Borders& b) {
            _left_border = b.getLeft();
            _right_border = b.getRight();
            auto r = _content->getRenderer();
            r->setBorders({ _left_border, 0, _right_border, b.getBottom() });
            reapply_borders();
        }

        // =======================================================================
        // TAB MANAGEMENT

        /// <summary>
        /// Adds a tab to the tab bar.
        /// </summary>
        /// <param name="text">The text of the tab.</param>
        /// <returns>The panel associated with the tab.</returns>
        tgui::Panel::Ptr add_tab(const std::string& text) {
            // Create button
            tgui::Button::Ptr button = tgui::Button::create(text);
            {
                button->setMouseCursor(tgui::Cursor::Type::Hand);
                button->getRenderer()->setBorders(TAB_DEFAULT_BORDERS);
            }
            _tab_layout->add(button);

            // Create panel
            tgui::Panel::Ptr panel = tgui::Panel::create();
            panel->setVisible(false);
            _content->add(panel);

            // Set callback
            weak_tab new_tab = { button, panel };
            button->onClick([tb = this, new_tab]() {
                tab old_tab = weak_to_strong(tb->_selected);
                tb->select_tab(weak_to_strong(new_tab), old_tab);
            });

            // Add to tab bar
            if (_tabs.empty()) {
                if (_tab_width == AUTO_WIDTH) {
                    _tab_level->removeAllWidgets();
                }
                _tab_level->add(_tab_layout);
            }
            _tabs.push_back(new_tab);
            _tab_layout->setWidth(_tab_width * _tabs.size());
            reapply_borders();
            return panel;
        }

        /// <summary>
        /// Removes a tab from the tab bar.
        /// </summary>
        /// <param name="idx">The index of the tab. Tabs are indexed from left to
        /// right.</param>
        void remove_tab(u32 idx) {
            // Remove tab from tab bar
            tab to_remove = weak_to_strong(_tabs[idx]);
            if (weak_to_strong(_selected) == to_remove) {
                _selected = { };
            }
            _tab_layout->remove(to_remove.first);
            _content->remove(to_remove.second);

            // Handle remaining tabs
            _tabs.erase(_tabs.begin() + idx);
            if (_tabs.empty()) {
                _tab_level->removeAllWidgets();
                _tab_level->add(_filling);
            }
            reapply_borders();
        }

        // =======================================================================
        // TAB OPERATIONS

        /// <summary>
        /// Returns the number of tabs.
        /// </summary>
        /// <returns>The number of tabs.</returns>
        constexpr u32 num_tabs() const {
            return _tabs.size();
        }

        /// <summary>
        /// Selects a tab and displays its panel.
        /// </summary>
        /// <param name="idx">The index of the tab.</param>
        void select_tab(const u32 idx) {
            select_tab(weak_to_strong(_tabs[idx]), weak_to_strong(_selected));
        }

        /// <summary>
        /// Enables or disables a tab.
        /// </summary>
        /// <param name="idx">The index of the tab.</param>
        /// <param name="e">true for enabled, false for disabled.</param>
        void set_tab_enabled(const u32 idx, const bool e) {
            _tabs[idx].first.lock()->setEnabled(e);
        }

        // =======================================================================
        // ACCESS FUNCTIONS

        /// <summary>
        /// Returns the specified panel.
        /// </summary>
        /// <param name="idx">The index of the panel.</param>
        /// <returns>The panel.</returns>
        tgui::Panel::Ptr get_panel(const u32 idx) {
            return _tabs[idx].second.lock();
        }

        /// <summary>
        /// Returns the specified panel.
        /// </summary>
        /// <param name="idx">The index of the panel.</param>
        /// <returns>The panel.</returns>
        tgui::Panel::ConstPtr get_panel(const u32 idx) const {
            return _tabs[idx].second.lock();
        }

        // =======================================================================
        // ASSIGNMENT OPERATORS

        // Delete copy assignment operator
        tab_bar& operator=(const tab_bar&) = delete;

        // Delete move assignment operator
        tab_bar& operator=(tab_bar&&) = delete;

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // Widgets
        tgui::Panel::Ptr _tab_level;
        tgui::Panel::Ptr _content;
        tgui::Panel::Ptr _filling;
        tgui::HorizontalLayout::Ptr _tab_layout;

        // Tab management
        std::vector<weak_tab> _tabs;
        weak_tab _selected;
        f32 _left_border;
        f32 _right_border;
        f32 _tab_width;

        // =======================================================================
        // PRIVATE FUNCTIONS

        /// <summary>
        /// Index-agnostic backend tab selection.
        /// </summary>
        /// <param name="new_tab">The tab to select.</param>
        /// <param name="old_tab">The current selected tab.</param>
        void select_tab(const tab new_tab, const tab old_tab);

        /// <summary>
        /// Reapplies the horizontal borders of tab buttons.
        /// </summary>
        void reapply_borders();

    };

}

// =======================================================================================
#endif
