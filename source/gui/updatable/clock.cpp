#include "clock.h"
#include "game.h"
#include "gui/theme.h"
#include "inspector/inspector.h"

gui::Clock::Clock():
    _date_format(DATE_FORMAT_EXTENDED), _time_format(TIME_FORMAT_12_HR) { }

void gui::Clock::create() {
    set_date_format(_date_format);

    // Create wrapper
    wrapper = tgui::Panel::create(); {
        wrapper->setWidth(230);
        auto r = wrapper->getRenderer();
        r->setBorders(1);
        r->setPadding(2);
    }

    // Create vertical layout
    auto layout_v = tgui::VerticalLayout::create();
    layout_v->getRenderer()->setSpaceBetweenWidgets(2);

    // Create top row
    _date_label = tgui::Label::create(); {
        _date_label->setScrollbarPolicy(tgui::Scrollbar::Policy::Never);
        _date_label->setEnabled(false);
        _date_label->getRenderer()->setTextSize(TEXT_SIZE);
        layout_v->add(_date_label);
    }

    // Create middle row
    auto layout_wrapper = tgui::HorizontalLayout::create(); {
        // Create time label
        _time_label = tgui::Label::create();
        _time_label->setVerticalAlignment(tgui::VerticalAlignment::Center);
        _time_label->setScrollbarPolicy(tgui::Scrollbar::Policy::Never);
        _time_label->setEnabled(false);
        _time_label->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_time_label);

        // Create TPS widget
        auto tps_widget = tgui::Group::create();
        tps_widget->getRenderer()->setPadding({ 0, 0, 2, 0 });

        // Create TPS label
        auto tps_label = tgui::Label::create("TPS:");
        tps_label->setAutoLayout(tgui::AutoLayout::Left);
        tps_label->setWidth(37);
        tps_label->setVerticalAlignment(tgui::VerticalAlignment::Center);
        tps_label->setScrollbarPolicy(tgui::Scrollbar::Policy::Never);
        tps_label->setEnabled(false);
        tps_label->getRenderer()->setTextSize(TEXT_SIZE);
        tps_widget->add(tps_label, "TPS_LABEL");

        // Create TPS control
        _ctl_tps = tgui::EditBox::create();
        _ctl_tps->setOrigin(0, 0.5);
        _ctl_tps->setPosition("TPS_LABEL.right + 2", "TPS_LABEL.h / 2 - 1");
        _ctl_tps->getRenderer()->setTextSize(TEXT_SIZE);
        _ctl_tps->setTextWidthLimited(true);
        _ctl_tps->setInputValidator(tgui::EditBox::Validator::UInt);
        _ctl_tps->setMouseCursor(tgui::Cursor::Type::Hand);
        _ctl_tps->onClick(&tgui::EditBox::setText, _ctl_tps, "");
        _ctl_tps->onReturnKeyPress(&tgui::EditBox::setFocused, _ctl_tps, false);
        tps_widget->add(_ctl_tps);

        // Finalize
        layout_wrapper->add(tps_widget);
        layout_v->add(layout_wrapper);
        layout_v->addSpace(0.15);
    }

    // Create bottom row
    layout_wrapper = tgui::HorizontalLayout::create(); {
        layout_wrapper->getRenderer()->setSpaceBetweenWidgets(2);

        // Create pause button
        _ctl_pause = tgui::ToggleButton::create("PAUSE");
        _ctl_pause->setMouseCursor(tgui::Cursor::Type::Hand);
        _ctl_pause->setIgnoreKeyEvents(true);
        _ctl_pause->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_ctl_pause);

        // Create max speed button
        _ctl_max = tgui::ToggleButton::create("MAX");
        _ctl_max->setMouseCursor(tgui::Cursor::Type::Hand);
        _ctl_max->setIgnoreKeyEvents(true);
        _ctl_max->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_ctl_max);

        // Create speed decrement button
        _ctl_decrement = tgui::Button::create("-");
        _ctl_decrement->setMouseCursor(tgui::Cursor::Type::Hand);
        _ctl_decrement->setIgnoreKeyEvents(true);
        _ctl_decrement->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_ctl_decrement);

        // Create speed increment button
        _ctl_increment = tgui::Button::create("+");
        _ctl_increment->setMouseCursor(tgui::Cursor::Type::Hand);
        _ctl_increment->setIgnoreKeyEvents(true);
        _ctl_increment->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_ctl_increment);

        // Finalize
        layout_v->add(layout_wrapper);
    }

    // Finalize
    wrapper->add(layout_v);
}

void gui::Clock::update(const Game& game, const Inspector& ins) {
    // Load timestamp
    sd::Timestamp ts = ins.query_timestamp();
    int min = ts.minute();
    int hr = ts.hour();
    int d = ts.day();
    int m = ts.month();
    int y = ts.year();

    // Convert time to string
    std::string time;
    if (_time_format == TIME_FORMAT_12_HR) {
        bool pm = hr > 11;
        hr = (hr + 11) % 12 + 1;
        time = std::format("{:02}", hr) + ':' + std::format("{:02}", min);
        time += pm ? " PM" : " AM";
    } else time = std::format("{:02}", hr) + ':' + std::format("{:02}", min);

    // Convert date to string
    std::string date;
    switch (_date_format) {
        case DATE_FORMAT_DMY:
            date = std::to_string(d) + '/' + std::to_string(m) + '/';
            break;
        case DATE_FORMAT_MDY:
            date = std::to_string(m) + '/' + std::to_string(d) + '/';
            break;
        case DATE_FORMAT_EXTENDED:
            date = std::to_string(d) + ' ' + sd::MONTH_TO_STRING[m] + ' ';
            break;
        default: CRASH;
    }
    date += std::to_string(y);

    // Update labels
    _time_label->setText(time);
    _date_label->setText(date);
    if (!_ctl_tps->isFocused()) {
        bool max = game.get_tps() == -1;
        _ctl_tps->setText(max ? "inf" : std::to_string(game.get_tps()));
    }

    // Update buttons
    _ctl_pause->setDown(game.is_paused());
}

void gui::Clock::set_date_format(date_format format) {
    _date_format = format;
}

void gui::Clock::set_time_format(time_format format) {
    _time_format = format;
}
