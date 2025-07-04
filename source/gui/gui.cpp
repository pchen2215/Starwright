#include "gui.h"
#include "constants.h"
#include "console/console.h"
#include "game/input/input.h"

gui::GUI::GUI(): _simulation(nullptr) { }

bool gui::GUI::initialize(sf::RenderWindow& window, simulation::state& simulation) {
    _gui.setWindow(window);
    _simulation = &simulation;

    // Set theme
    tgui::Theme theme("resources/themes/dark.txt");
    theme.setDefault("resources/themes/dark.txt");
    _gui.setFont(tgui::Font("resources/fonts/OutfitMedium.ttf"));
    _gui.setTextSize(gui::TEXT_SIZE);

    // Create main panel
    _main_panel = tgui::Panel::create(); {
        // Layout
        _main_panel->setSize("100%", "100%");
        _main_panel->setAutoLayout(tgui::AutoLayout::Fill);
        // Display
        auto renderer = _main_panel->getRenderer();
        renderer->setBorders({ 1, 1, 1, 1 });
        // Add to GUI
        _gui.add(_main_panel, widget::MAIN_PANEL);
    }

    // Create topbar
    _topbar = tgui::Panel::create(); {
        // Display
        auto renderer = _topbar->getRenderer();
        renderer->setBorders({ 1, 1, 1, 1 });
        renderer->setBackgroundColor({ 30, 30, 30, 255 });

        // Make wrapper
        auto wrapper = tgui::Group::create(); {
            // Layout
            wrapper->setHeight(30);
            wrapper->setAutoLayout(tgui::AutoLayout::Top);
            // Display
            auto renderer = wrapper->getRenderer();
            renderer->setPadding({ 2, 2, 2, 2 });
            // Add to GUI
            wrapper->add(_topbar, widget::TOPBAR);
            _main_panel->add(wrapper, widget::TOPBAR_WRAPPER);
        }

        // TODO:
        // - make timer widget
        // - should display the time
        // - should be able to press - and + buttons to increase simulation speed
    }

    // Create main viewport
    _window_port = tgui::Panel::create(); {
        // Layout
        _window_port->setPosition(2, tgui::String(widget::TOPBAR_WRAPPER) + ".h");
        _window_port->setSize("100% - 4", "100% - 52");
        // Add to GUI
        _main_panel->add(_window_port, widget::WINDOW_PORT);
    }

    // Create window bar
    _window_bar = tgui::GrowHorizontalLayout::create(); {
        // Layout
        _window_bar->setHeight(22);
        _window_bar->setAutoLayout(tgui::AutoLayout::Bottom);
        // Display
        auto renderer = _window_bar->getRenderer();
        renderer->setPadding({ 2, 2, 2, 2 });
        // Add to GUI
        _main_panel->add(_window_bar, widget::WINDOW_BAR);
    }

    // Return
    return true;
}

void gui::GUI::set_dpi_scaling(float dpi_scaling) {
    _gui.setRelativeView({ 0, 0, 1 / dpi_scaling, 1 / dpi_scaling });
    tgui::getBackend()->setFontScale(dpi_scaling);
}

void gui::GUI::handle_event(const sf::Event& event) {
    using namespace input;
    _gui.handleEvent(event);
    for (Window* window: _windows) { window->handle_event(event); }

    // Check for window close key
    if (is_key_press(event, key::ESC)) for (Window* window: _windows) {
        if (window->_window->isFocused()) { cb_window_close(window->_id); return; }
    }

    // Check if user is currently focused on an editable text field
    if (textbox_focused()) { return; }

    // Check for window opening signals
    _gui.stopTextInput();
    Window* new_window = nullptr;
    if (is_key_press(event, key::GRAVE)) { new_window = new Console; }

    // Focus new window
    if (new_window != nullptr) {
        bind_window(new_window);
        new_window->_window->setFocused(true);
    }
}

void gui::GUI::render() { _gui.draw(); }

bool gui::GUI::cursor_on_map() const {
    // If a window is maximized and visible the cursor is never on map
    if (_maximize.window != nullptr) {
        if (_maximize.window->_window->isVisible()) { return false; }
    }

    // Check if there is widget beneath cursor
    vec2 cursor = input::get_mouse_position();
    auto widget = _gui.getWidgetBelowMouseCursor(tgui::Vector2i(cursor.x, cursor.y));
    return widget == _main_panel || widget == _window_port;
}

bool gui::GUI::textbox_focused() const {
    const auto widget = _gui.getFocusedLeaf();
    if (widget != nullptr) {
        return widget->getWidgetType() == "EditBox";
    } else return false;
}

void gui::GUI::bind_window(Window* window) {
    assert(window != nullptr);

    // Add window to GUI
    window->_id = _windows.size();
    _windows.emplace_back(window);
    _window_port->add(window->_window);

    // Create window bar tab
    auto tab = tgui::ToggleButton::create();
    tab->setText(window->_window->getTitle());
    tab->setDown(true);
    _window_tabs.emplace_back(tab);
    _window_bar->add(tab);

    // Bind callbacks
    auto id = std::ref(window->_id);
    window->_window->onMinimize(&GUI::cb_window_minimize, this, id);
    window->_window->onMaximize(&GUI::cb_window_maximize, this, id);
    window->_window->onClose(&GUI::cb_window_close, this, id);
    tab->onClick(&GUI::cb_window_tab_lclick, this, id);
    tab->onRightClick(&GUI::cb_window_tab_rclick, this, id);
}

void gui::GUI::cb_window_tab_lclick(windowID id) {
    tgui::ChildWindow::Ptr window = _windows[id]->_window;
    if (!window->isVisible()) { cb_window_unminimize(id); }
    window->setFocused(true);
    window->moveToFront();
    _window_tabs[id]->setDown(true);
}

void gui::GUI::cb_window_tab_rclick(windowID id) { cb_window_close(id); }

void gui::GUI::cb_window_minimize(windowID id) {
    tgui::ChildWindow::Ptr window = _windows[id]->_window;
    tgui::ToggleButton::Ptr tab = _window_tabs[id];
    window->setVisible(false);
    window->setFocused(false);
    tab->setDown(false);
}

void gui::GUI::cb_window_unminimize(windowID id) {
    tgui::ChildWindow::Ptr window = _windows[id]->_window;
    tgui::ToggleButton::Ptr tab = _window_tabs[id];
    window->setVisible(true);
    window->setFocused(true);
    tab->setDown(true);
}

void gui::GUI::cb_window_maximize(windowID id) {
    tgui::ChildWindow::Ptr window = _windows[id]->_window;

    // Only maximize if the window wasn't already maximized
    if (cb_window_unmaximize() != id) {
        _maximize.window = _windows[id];

        // Save layout
        _maximize.size = window->getSize();
        _maximize.position = window->getPosition();

        // Maximize
        window->setPosition(0, 0);
        window->setSize("100%", "100%");

        // Set window properties
        window->setPositionLocked(true);
        window->setResizable(false);
    }
}

gui::windowID gui::GUI::cb_window_unmaximize() {
    if (_maximize.window == nullptr) { return -1; }
    tgui::ChildWindow::Ptr window = _maximize.window->_window;
    windowID id = _maximize.window->_id;

    // Restore layout
    window->setSize(_maximize.size);
    window->setPosition(_maximize.position);

    // Set window properties
    window->setPositionLocked(false);
    window->setResizable(true);

    // Return
    _maximize.window = nullptr;
    return id;
}

void gui::GUI::cb_window_close(windowID id) {
    // Remove from GUI
    _window_port->remove(_windows[id]->_window);
    _window_bar->remove(_window_tabs[id]);
    if (_maximize.window == _windows[id]) { _maximize.window = nullptr; }
    delete _windows[id];

    // Reorganize vectors
    if (id != _windows.size() - 1) {
        _windows[id] = _windows.back();
        _window_tabs[id] = _window_tabs.back();
        _windows[id]->_id = id;
    }

    // Memory cleanup
    _windows.pop_back();
    _window_tabs.pop_back();
}
