#ifndef __GUI_TAB_BAR_H
#define __GUI_TAB_BAR_H

// =======================================================================================

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::widget {

// =======================================================================================
// tab_bar CLASS DEFINITION
// =======================================================================================

    class tab_bar {
    private: // ==================================================================
        // PRIVATE MEMBERS

        using tab = std::pair<tgui::Button::Ptr, tgui::Panel::Ptr>;

        // Constants
        static constexpr tgui::Borders TAB_BORDER_UNSELECTED = { 0, 1, 1, 1 };
        static constexpr tgui::Borders TAB_BORDER_SELECTED = { 0, 1, 1, 0 };

    public: // ===================================================================
        // CONSTRUCTORS

        // Default constructor
        tab_bar():
            _left_border(0), _tab_width(0) { }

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
            _tab_layout = tgui::GrowHorizontalLayout::create();
            _tab_layout->setAutoLayout(tgui::AutoLayout::Left);
            _tab_level->add(_tab_layout);

            // Create filling panel
            tgui::Panel::Ptr filling = tgui::Panel::create();
            {
                filling->setAutoLayout(tgui::AutoLayout::Fill);
                filling->getRenderer()->setBorders({ 0, 0, 0, 1 });
            }
            _tab_level->add(filling);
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
        /// <param name="w">The width.</param>
        void set_tabs_width(const f32 w) {
            _tab_width = w;
            for (tab& t: _tabs) {
                t.first->setWidth(w);
            }
        }

        /// <summary>
        /// Sets the borders of the widget. The top border will be ignored.
        /// </summary>
        /// <param name="b">The borders.</param>
        void set_borders(const tgui::Borders& b) {
            _left_border = b.getLeft();
            if (!_tabs.empty()) {
                _tab_level->getRenderer()->setBorders({ _left_border, 0, 0, 0 });
            }
            auto r = _content->getRenderer();
            r->setBorders({ _left_border, 0, b.getRight(), b.getBottom() });
        }

        // =======================================================================
        // TAB MANAGEMENT

        /// <summary>
        /// Adds a tab to the tab bar.
        /// </summary>
        /// <param name="text">The text of the tab.</param>
        /// <returns>The panel associated with the tab.</returns>
        tgui::Panel::Ptr add_tab(const std::string& text) {
            _tab_level->getRenderer()->setBorders({ _left_border, 0, 0, 0 });

            // Create button
            tgui::Button::Ptr button = tgui::Button::create(text);
            {
                button->setMouseCursor(tgui::Cursor::Type::Hand);
                if (0 < _tab_width) {
                    button->setWidth(_tab_width);
                }
                button->getRenderer()->setBorders(TAB_BORDER_UNSELECTED);
            }
            _tab_layout->add(button);

            // Create panel
            tgui::Panel::Ptr panel = tgui::Panel::create();
            panel->setVisible(false);
            _content->add(panel);

            // Set callback
            tab new_tab = { button, panel };
            button->onClick([tb = this, new_tab]() {
                tb->select_tab(new_tab, tb->_selected);
            });

            // Add to tab bar
            _tabs.push_back(new_tab);
            return panel;
        }

        /// <summary>
        /// Removes a tab from the tab bar.
        /// </summary>
        /// <param name="idx">The index of the tab. Tabs are indexed from left to
        /// right.</param>
        void remove_tab(u32 idx) {
            // Remove tab from tab bar
            if (_selected == _tabs[idx]) {
                _selected = { };
            }
            _tab_layout->remove(_tabs[idx].first);
            _content->remove(_tabs[idx].second);

            // Shift all tabs to the right
            _tabs.erase(_tabs.begin() + idx);
            if (_tabs.empty()) {
                _tab_level->getRenderer()->setBorders(0);
            }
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
            select_tab(_tabs[idx], _selected);
        }

        /// <summary>
        /// Enables or disables a tab.
        /// </summary>
        /// <param name="idx">The index of the tab.</param>
        /// <param name="e">true for enabled, false for disabled.</param>
        void set_tab_enabled(const u32 idx, const bool e) {
            _tabs[idx].first->setEnabled(e);
        }

        // =======================================================================
        // ACCESS FUNCTIONS

        /// <summary>
        /// Returns the specified panel.
        /// </summary>
        /// <param name="idx">The index of the panel.</param>
        /// <returns>The panel.</returns>
        tgui::Panel::Ptr get_panel(const u32 idx) {
            return _tabs[idx].second;
        }

        /// <summary>
        /// Returns the specified panel.
        /// </summary>
        /// <param name="idx">The index of the panel.</param>
        /// <returns>The panel.</returns>
        tgui::Panel::ConstPtr get_panel(const u32 idx) const {
            return _tabs[idx].second;
        }

        // =======================================================================
        // ASSIGNMENT OPERATORS

        // Delete copy assignment operator
        tab_bar& operator=(const tab_bar&) = delete;

        // Delete move assignment operator
        tab_bar& operator=(tab_bar&&) = delete;

        // =======================================================================
        // ACCESS OPERATORS

        // Dereference operator
        tgui::Group& operator*() {
            return *_base;
        }

        // Dereference operator
        const tgui::Group& operator*() const {
            return *_base;
        }

        // Arrow operator
        tgui::Group* operator->() {
            return _base.get();
        }

        // Arrow operator
        const tgui::Group* operator->() const {
            return _base.get();
        }

        // =======================================================================
        // TYPE CAST OPERATORS

        // tgui::Widget::Ptr cast operator
        operator tgui::Widget::Ptr() const {
            return _base;
        }

        // tgui::Group::Ptr cast operator
        operator tgui::Group::Ptr() const {
            return _base;
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // Widgets
        tgui::Group::Ptr _base;
        tgui::Panel::Ptr _tab_level;
        tgui::Panel::Ptr _content;
        tgui::GrowHorizontalLayout::Ptr _tab_layout;

        // Tab management
        std::vector<tab> _tabs;
        tab _selected;
        f32 _left_border;
        f32 _tab_width;

        // =======================================================================
        // PRIVATE FUNCTIONS

        /// <summary>
        /// Index-agnostic backend tab selection.
        /// </summary>
        /// <param name="new_tab">The tab to select.</param>
        /// <param name="old_tab">The current selected tab.</param>
        void select_tab(const tab new_tab, const tab old_tab) {
            if (new_tab == old_tab) { return; }

            // Replace selected tab
            _selected = new_tab;
            if (old_tab.first != nullptr) {
                assert(old_tab.second != nullptr);
                old_tab.first->getRenderer()->setBorders(TAB_BORDER_UNSELECTED);
                old_tab.second->setVisible(false);
            }
            if (new_tab.first != nullptr) {
                assert(new_tab.second != nullptr);
                new_tab.first->getRenderer()->setBorders(TAB_BORDER_SELECTED);
                new_tab.second->setVisible(true);
            }
        }

    };

}

// =======================================================================================
#endif
