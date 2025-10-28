#include "gui.h"
#include "console/console.h"
#include "game/input/input.h"

gui::GUI::GUI(): _game_window(nullptr), _simulation(nullptr), _cmd_queue(nullptr) { }

bool gui::GUI::initialize(GameWindow& window, simulation& simulation, cmd::queue& cmd_queue) {
    // Record references
    _game_window = &window;
    _simulation = &simulation;
    _cmd_queue = &cmd_queue;

    // Attach GUI to game window
    _gui.setWindow(window.base());
    
    // Set theme
    tgui::Theme theme("resources/themes/dark.txt");
    theme.setDefault("resources/themes/dark.txt");
    _gui.setFont(tgui::Font("resources/fonts/OutfitMedium.ttf"));
    _gui.setTextSize(TEXT_SIZE);

    // Set DPI
    update_dpi();

    // Create main panel
    _main_panel = tgui::Panel::create(); {
        // Layout
        _main_panel->setSize("100%", "100%");
        _main_panel->setAutoLayout(tgui::AutoLayout::Fill);
        // Display
        auto renderer = _main_panel->getRenderer();
        renderer->setBorders(1);
        // Add to GUI
        _gui.add(_main_panel, widget::MAIN_PANEL);
    }

    // Create topbar
    _topbar = tgui::Panel::create(); {
        // Display
        auto renderer = _topbar->getRenderer();
        renderer->setPadding(2);
        renderer->setBorders(1);
        renderer->setBackgroundColor({ 30, 30, 30, 255 });

        // Make wrapper
        auto topbar_wrapper = tgui::Group::create(); {
            // Layout
            topbar_wrapper->setHeight(34);
            topbar_wrapper->setAutoLayout(tgui::AutoLayout::Top);
            // Display
            auto renderer = topbar_wrapper->getRenderer();
            renderer->setPadding(2);
            // Add to GUI
            topbar_wrapper->add(_topbar, widget::TOPBAR);
            _main_panel->add(topbar_wrapper, widget::TOPBAR_WRAPPER);
        }

        // Make clock wrapper
        auto clock_wrapper = tgui::Panel::create(); {
            // Layout
            clock_wrapper->setWidth(190);
            clock_wrapper->setAutoLayout(tgui::AutoLayout::Rightmost);
            // Display
            auto renderer = clock_wrapper->getRenderer();
            renderer->setPadding(1);
            renderer->setBorders(1);
            // Add to GUI
            _topbar->add(clock_wrapper);

            // Clock date label
            _clock_date = tgui::Label::create(); {
                // Layout
                _clock_date->setWidth("75%");
                _clock_date->setAutoLayout(tgui::AutoLayout::Left);
                _clock_date->setHorizontalAlignment(tgui::HorizontalAlignment::Left);
                _clock_date->setVerticalAlignment(tgui::VerticalAlignment::Center);
                // Disable scrollbar
                auto scrollbar = _clock_date->getScrollbar();
                scrollbar->setPolicy(tgui::Scrollbar::Policy::Never);
                _clock_date->setIgnoreMouseEvents(true);
                // Display
                auto renderer = _clock_date->getRenderer();
                renderer->setPadding({ 2, 0, 0, 0 });
                // Add to GUI
                clock_wrapper->add(_clock_date);
            }

            // Clock time label
            _clock_time = tgui::Label::create(); {
                // Layout
                _clock_time->setWidth("25%");
                _clock_time->setAutoLayout(tgui::AutoLayout::Right);
                _clock_time->setHorizontalAlignment(tgui::HorizontalAlignment::Center);
                _clock_time->setVerticalAlignment(tgui::VerticalAlignment::Center);
                // Disable scrollbar
                auto scrollbar = _clock_time->getScrollbar();
                scrollbar->setPolicy(tgui::Scrollbar::Policy::Never);
                _clock_time->setIgnoreMouseEvents(true);
                // Add to GUI
                clock_wrapper->add(_clock_time);
            }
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
        renderer->setPadding(2);
        // Add to GUI
        _main_panel->add(_window_bar, widget::WINDOW_BAR);
    }

    // Return
    return true;
}

void gui::GUI::update_dpi() {
    float dpi = _game_window->dpi();
    _gui.setRelativeView({ 0, 0, 1 / dpi, 1 / dpi });
    tgui::getBackend()->setFontScale(dpi);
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
    if (is_key_press(event, key::GRAVE)) { new_window = new Console(*_cmd_queue); }

    // Focus new window
    if (new_window != nullptr) {
        bind_window(new_window);
        new_window->_window->setFocused(true);
    }
}

void gui::GUI::display() {
    // Update clock
    const db::Timestamp& time = _simulation->dbase.time; {
        // Update date
        std::string st = std::to_string(time.day()) + " ";
        st += db::MONTH_TO_STRING[time.month()];
        st += " " + std::to_string(time.year());
        _clock_date->setText(st);

        // Update time
        st.clear();
        if (time.hour() < 10) { st += "0"; }
        st += std::to_string(time.hour()) + ":";
        if (time.minute() < 10) { st += "0"; }
        st += std::to_string(time.minute());
        _clock_time->setText(st);
    }

    // Display GUI
    _gui.draw();
}

bool gui::GUI::cursor_on_map() const {
    // If a window is maximized and visible the cursor is never on map
    if (_maximize.window != nullptr) {
        if (_maximize.window->_window->isVisible()) { return false; }
    }

    // Check if there is widget beneath cursor
    vec2 cursor = _game_window->to_actual(input::get_mouse_position());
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
    if (window->isVisible()) {
        cb_window_minimize(id);
    } else cb_window_unminimize(id);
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
    window->moveToFront();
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
