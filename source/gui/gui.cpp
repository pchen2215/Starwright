#include "gui.h"

bool gui::GUI::initialize(sf::RenderWindow& window) {
    _gui.setWindow(window);

    // Set theme
    tgui::Theme theme("resources/themes/dark.txt");
    theme.setDefault("resources/themes/dark.txt");
    _gui.setFont(tgui::Font("resources/fonts/OutfitMedium.ttf"));
    _gui.setTextSize(gui::TEXT_SIZE);

    // Create main panel
    auto main_panel = tgui::Panel::create();
    main_panel->setWidth("100%");
    main_panel->setAutoLayout(tgui::AutoLayout::Fill);
    main_panel->getRenderer()->setBorders({ 1, 1, 1, 1 });

    // Create main viewport
    auto main_viewport = tgui::Panel::create();
    main_viewport->setWidth("100%");
    main_viewport->setAutoLayout(tgui::AutoLayout::Fill);

    // Create window bar
    auto taskbar = tgui::Panel::create();
    taskbar->setHeight(30);
    taskbar->setAutoLayout(tgui::AutoLayout::Bottom);
    taskbar->getRenderer()->setBorders({ 0, 1, 0, 0 });

    // Add widgets to GUI
    main_panel->add(main_viewport, gui::widget::MAIN_VIEWPORT);
    main_panel->add(taskbar);
    _gui.add(main_panel, gui::widget::MAIN_PANEL);

    return true;
}

void gui::GUI::handle_event(const sf::Event& event) { _gui.handleEvent(event); }
void gui::GUI::render() { _gui.draw(); }

bool gui::GUI::cursor_on_viewport(const vec2& cursor) const {
    tgui::Vector2i pos(cursor.x, cursor.y);
    return _gui.getWidgetBelowMouseCursor(pos) == _gui.get(widget::MAIN_VIEWPORT);
}
