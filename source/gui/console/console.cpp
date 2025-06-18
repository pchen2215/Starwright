#include "console.h"
#include "gui/gui.h"
#include "gui/widgets.h"
#include "utils/spatial/bounding_box.h"
#include "utils/color.h"

gui::Console::Console(): _history_limit(100) { }

tgui::ChildWindow::Ptr gui::Console::create() {
    // Main console window
    _window = tgui::ChildWindow::create("Console"); {
        // Text
        _window->setTitleTextSize(gui::WINDOW_TITLE_TEXT_SIZE);
        _window->setTitleAlignment(tgui::HorizontalAlignment::Left);
        // Layout
        _window->setPosition(DEFAULT_WINDOW_POSITION);
        _window->setTitleButtons(tgui::ChildWindow::TitleButton::Close);
        _window->setResizable(true);
        _window->setPositionLocked(false);
        _window->setKeepInParent(true);
        // Close button behavior
        _window->setCloseBehavior(tgui::ChildWindow::CloseBehavior::None);
        _window->onClose(&Console::on_close, this);
    }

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
        _window->add(_text_field, gui::widget::console::TEXT_FIELD);
    }

    // Console input field
    _input_field = tgui::EditBox::create(); {
        // Layout
        _input_field->setSize("100%", TEXT_SIZE + 6);
        _input_field->setAutoLayout(tgui::AutoLayout::Bottom);
        // Display
        auto input_field_renderer = _input_field->getRenderer();
        input_field_renderer->setBorders({ 0, 0, 0, 0 });
        // Input behavior
        _input_field->onReturnKeyPress(&Console::on_input, this);
        // Add to console
        _window->add(_input_field, gui::widget::console::INPUT_FIELD);
    }

    // Return
    return _window;
}

void gui::Console::toggle() {
    _window->setVisible(!_window->isVisible());
    _window->setFocused(true);
}

std::string gui::Console::get_command() {
    if (!_queue.empty()) {
        std::string command = _queue.front();
        _queue.pop();
        assert(is_valid_command(command));
        return command;
    } else return "";
}

void gui::Console::handle_event(const sf::Event& event) {
    if (!_window->isVisible()) { return; }

    // Input field focusing
    if (_window->isFocused()) { _input_field->setFocused(true); }

    // Input history scrolling
    if (_input_field->isFocused()) {
        if (const auto* e = event.getIf<sf::Event::KeyPressed>()) {
            switch (e->scancode) {
                case sf::Keyboard::Scancode::Up:
                    if (_history_it != _history.cbegin()) { _history_it--; }
                    _input_field->setText(*_history_it);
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

// TODO: actually implement this
bool gui::Console::is_valid_command(const std::string& st) {
    return false;

    // WIP implementation

    // Check command validity

    // Check argument validity
    std::vector<std::string> args;
}

void gui::Console::on_close() { _window->setVisible(false); }

void gui::Console::on_input() {
    if (_input_field->getText() != "") {
        _history.emplace_back(_input_field->getText());
        if (_history.size() > _history_limit) { _history.pop_front(); }
        if (is_valid_command(_history.back())) { _queue.push(_history.back()); }
        _input_field->setText("");
        _text_field->addLine(_history.back());

        // auto it = _history.cbegin();
        // tgui::String text(*it);
        // while (++it != _history.cend()) { text += "\n" + *it; }
        // _text_field->setText(text);
        // _text_field->setScrollbarValue(_text_field->getScrollbarMaxValue());
    }
    _history_it = _history.cend();
}
