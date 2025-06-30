#include "gui.h"
#include "constants.h"
#include "console/console.h"

bool gui::GUI::initialize(sf::RenderWindow& window) {
    _gui.setWindow(window);

    // Set theme
    tgui::Theme theme("resources/themes/dark.txt");
    theme.setDefault("resources/themes/dark.txt");
    _gui.setFont(tgui::Font("resources/fonts/OutfitMedium.ttf"));
    _gui.setTextSize(gui::TEXT_SIZE);

    // Create main panel
    _main_panel = tgui::Panel::create();
    _main_panel->setSize("100%", "100%");
    _main_panel->setAutoLayout(tgui::AutoLayout::Fill);
    _main_panel->getRenderer()->setBorders({ 1, 1, 1, 1 });

    // Create main viewport
    _main_viewport = tgui::Panel::create();
    _main_viewport->setWidth("100%");
    _main_viewport->setAutoLayout(tgui::AutoLayout::Fill);

    // Create window bar
    _window_bar = tgui::GrowHorizontalLayout::create();
    _window_bar->setHeight(20);
    _window_bar->setAutoLayout(tgui::AutoLayout::Bottom);
    _window_bar->getRenderer()->setPadding({ 1, 1, 1, 1 });
    _main_viewport->add(_window_bar);

    // Finalize
    _main_panel->add(_main_viewport, gui::widget::MAIN_VIEWPORT);
    _gui.add(_main_panel, gui::widget::MAIN_PANEL);
    return true;
}

void gui::GUI::set_dpi_scaling(float dpi_scaling) {
    _gui.setRelativeView({ 0, 0, 1 / dpi_scaling, 1 / dpi_scaling });
    tgui::getBackend()->setFontScale(dpi_scaling);
}

void gui::GUI::handle_event(const sf::Event& event) {
    _gui.handleEvent(event);
    for (Window* window: _windows) { window->handle_event(event); }

    // Check if user is currently focused on an editable text field
    if (const auto widget = _gui.getFocusedLeaf()) {
        if (widget->getWidgetType() == "EditBox") { return; }
    }

    // Check for window opening signals
    if (const auto e = event.getIf<sf::Event::KeyPressed>()) {
        _gui.stopTextInput();

        tgui::Button::Ptr tab;
        switch (e->scancode) {
            case sf::Keyboard::Scancode::Grave:
                bind_window(*new Console);
                break;
            default: return;
        }
        _windows.back()->_window->setFocused(true);
    }
}

void gui::GUI::render() { _gui.draw(); }

bool gui::GUI::cursor_on_viewport(const vec2& cursor) const {
    tgui::Vector2i pos(cursor.x, cursor.y);
    return _gui.getWidgetBelowMouseCursor(pos) == _gui.get(widget::MAIN_VIEWPORT);
}

void gui::GUI::bind_window(Window& window) {
    // Add window to GUI
    window._id = _windows.size();
    _windows.emplace_back(&window);
    _main_viewport->add(window._window);

    // Create window bar tab
    auto tab = tgui::ToggleButton::create();
    tab->setText(window._window->getTitle());
    tab->setDown(true);
    _window_tabs.emplace_back(tab);
    _window_bar->add(tab);

    // Bind callbacks
    window._window->onMinimize(&GUI::on_window_minimize, this, std::ref(window._id));
    window._window->onMaximize(&GUI::on_window_maximize, this, std::ref(window._id));
    window._window->onClose(&GUI::on_window_close, this, std::ref(window._id));
    tab->onClick(&GUI::on_window_minimize, this, std::ref(window._id));
    tab->onRightClick(&GUI::on_window_close, this, std::ref(window._id));
}

void gui::GUI::on_window_minimize(windowID id) {
    tgui::ChildWindow::Ptr window = _windows[id]->_window;
    tgui::ToggleButton::Ptr tab = _window_tabs[id];

    // Display or hide window
    if (window->isVisible()) {
        window->setVisible(false);
        window->setFocused(false);
        tab->setDown(false);
    } else {
        window->setVisible(true);
        window->setFocused(true);
        window->moveToFront();
        tab->setDown(true);
    }
}

void gui::GUI::on_window_maximize(windowID id) {
    // TODO: implement
}

void gui::GUI::on_window_close(windowID id) {
    // Remove from GUI
    _main_viewport->remove(_windows[id]->_window);
    _window_bar->remove(_window_tabs[id]);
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
