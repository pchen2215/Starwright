#include "window.h"
#include "gui/constants.h"

gui::Window::Window(const std::string& title) {
    _window = tgui::ChildWindow::create(title);
    // Text
    _window->setTitleTextSize(WINDOW_TITLE_TEXT_SIZE);
    _window->setTitleAlignment(tgui::HorizontalAlignment::Left);
    // Layout
    _window->setResizable(true);
    _window->setPositionLocked(false);
    _window->setKeepInParent(true);
    _window->setTitleButtons(tgui::ChildWindow::TitleButton::Minimize |
                             tgui::ChildWindow::TitleButton::Maximize |
                             tgui::ChildWindow::TitleButton::Close);
}

void gui::Window::handle_event(const sf::Event& event) { }
bool gui::Window::text_field_focused() const { return false; }
