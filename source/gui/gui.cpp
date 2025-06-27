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

    // Finalize
    _main_panel->add(_main_viewport, gui::widget::MAIN_VIEWPORT);
    _gui.add(_main_panel, gui::widget::MAIN_PANEL);
    return true;
}

void gui::GUI::handle_event(const sf::Event& event) {
    _gui.handleEvent(event);

    // Feed event to windows
    bool text_field_focused = false;
    for (Window* window: _windows) {
        window->handle_event(event);
        text_field_focused = std::max(text_field_focused, window->text_field_focused());
    }

    // If not typing in edit box, check if new window hotkey was pressed
    if (text_field_focused) { return; }
    if (const auto e = event.getIf<sf::Event::KeyPressed>()) {
        _gui.stopTextInput();
        switch (e->scancode) {
            case sf::Keyboard::Scancode::Grave:
                _windows.push_back(new Console);
                _main_viewport->add(_windows.back()->_window);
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
