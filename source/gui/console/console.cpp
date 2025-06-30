#include "console.h"
#include "gui/constants.h"
#include "utils/spatial/bounding_box.h"
#include "utils/color.h"

constexpr tgui::Vector2f CONSOLE_DEFAULT_WINDOW_SIZE = { 500, 350 };
constexpr int CONSOLE_HISTORY_LIMIT = 100;

gui::Console::Console(): Window("Console"),
    _history_limit(CONSOLE_HISTORY_LIMIT),
    _history_it(_history.cbegin()) {
    _window->setSize(CONSOLE_DEFAULT_WINDOW_SIZE);

    // Console text field
    _text_field = tgui::ChatBox::create(); {
        // Text
        _text_field->setTextColor({ color::TEXT_WHITE.r, color::TEXT_WHITE.g,
                                  color::TEXT_WHITE.b, color::TEXT_WHITE.a });
        // Layout
        _text_field->setWidth("100%");
        _text_field->setAutoLayout(tgui::AutoLayout::Fill);
        _text_field->setLinesStartFromTop(true);
        _text_field->getScrollbar()->setPolicy(tgui::Scrollbar::Policy::Never);
        // Add to console
        _window->add(_text_field);
    }

    // Console input field
    _input_field = tgui::EditBox::create(); {
        // Layout
        _input_field->setSize("100%", TEXT_SIZE + 6);
        _input_field->setAutoLayout(tgui::AutoLayout::Bottom);
        // Display
        auto renderer = _input_field->getRenderer();
        renderer->setBorders({ 0, 0, 0, 0 });
        renderer->setBackgroundColorFocused(renderer->getBackgroundColor());
        renderer->setBackgroundColorHover(renderer->getBackgroundColor());
        // Input behavior
        _input_field->setReadOnly(true);
        _input_field->onReturnKeyPress(&Console::on_input, this);
        // Add to console
        _window->onFocus(&tgui::ChatBox::setFocused, _input_field, true);
        _window->onUnfocus(&tgui::ChatBox::setFocused, _input_field, false);
        _window->add(_input_field);
    }

    // Set cursor icon
    _text_field->setMouseCursor(tgui::Cursor::Type::Text);
    _input_field->setMouseCursor(tgui::Cursor::Type::Text);
}

void gui::Console::log(const std::string& message) { _text_field->addLine(message); }

std::string gui::Console::get_command() {
    if (!_queue.empty()) {
        std::string command = _queue.front();
        _queue.pop();
        // assert(is_valid_command(command));
        return command;
    } else return "";
}

void gui::Console::handle_event(const sf::Event& event) {
    if (!_window->isVisible()) { return; }
    _input_field->setFocused(_window->isFocused());

    // Input history scrolling
    if (_input_field->isFocused()) {
        _input_field->setReadOnly(false);
        if (const auto* e = event.getIf<sf::Event::KeyPressed>()) {
            switch (e->scancode) {
                case sf::Keyboard::Scancode::Up:
                    if (_history_it != _history.cbegin()) { _history_it--; }
                    if (!_history.empty()) { _input_field->setText(*_history_it); }
                    return;
                case sf::Keyboard::Scancode::Down:
                    if (_history_it != _history.cend()) { _history_it++; }
                    if (_history_it == _history.cend()) {
                        _input_field->setText("");
                    } else _input_field->setText(*_history_it);
                    return;
                default: return;
            }
        }
    }
}

void gui::Console::on_input() {
    std::string text(_input_field->getText());
    if (text != "") {
        if (_history.back() != text) { _history.emplace_back(text); }
        if (_history.size() > _history_limit) { _history.pop_front(); }
        // if (is_valid_command(_history.back())) { _queue.push(_history.back()); }
        _input_field->setText("");
        _text_field->addLine(_history.back());
    }
    _history_it = _history.cend();

    // TEMP
    std::string st = _history.back();
    std::stringstream sstream(st);
    std::string word;
    while (sstream >> word) {
        if (word == "set") {
            sstream >> word;
            if (word == "dpi") {
                sstream >> word;
                float dpi = std::stof(word);
                _window->getParentGui()->setRelativeView({ 0, 0, 1 / dpi, 1 / dpi });
                tgui::getBackend()->setFontScale(dpi);
                break;
            } else break;
        } else break;
    }
    // TEMP

}
