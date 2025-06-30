#include "window.h"
#include "gui/constants.h"

constexpr tgui::Vector2f DEFAULT_WINDOW_POSITION = { 10, 10 };

gui::Window::Window(const std::string& title): _id(-1) {
    _window = tgui::ChildWindow::create(title);
    // Text
    _window->setTitleTextSize(WINDOW_TITLE_TEXT_SIZE);
    _window->setTitleAlignment(tgui::HorizontalAlignment::Left);
    // Layout
    _window->setPosition(DEFAULT_WINDOW_POSITION);
    _window->setResizable(true);
    _window->setPositionLocked(false);
    _window->setKeepInParent(true);
    _window->setTitleButtons(tgui::ChildWindow::TitleButton::Minimize |
                             tgui::ChildWindow::TitleButton::Maximize |
                             tgui::ChildWindow::TitleButton::Close);
}

void gui::Window::handle_event(const sf::Event& event) { }
