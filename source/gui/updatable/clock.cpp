#include "clock.h"
#include "inspector/inspector.h"
#include "gui/theme.h"

gui::Clock::Clock():
    _date_format(DATE_FORMAT_EXTENDED), _time_format(TIME_FORMAT_12_HR) { }

void gui::Clock::create() {
    // Create wrapper
    wrapper = tgui::Group::create();
    set_date_format(_date_format);

    // Create date button
    _date_button = tgui::Button::create();
    auto r = _date_button->getRenderer(); {
        _date_button->setAutoLayout(tgui::AutoLayout::Rightmost);
        _date_button->setSize("100%", "100%");
        _date_button->setTextPosition({ 5, "50%" }, { 0, 0.5 });
        wrapper->add(_date_button);
    }
}

void gui::Clock::update(const Inspector& ins) {
    // Load timestamp
    sd::Timestamp ts = ins.query_timestamp();
    int min = ts.minute();
    int hr = ts.hour();
    int d = ts.day();
    int m = ts.month();
    int y = ts.year();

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

    // Convert time to string
    std::string time;
    if (_time_format == TIME_FORMAT_12_HR) {
        bool pm = hr > 11;
        hr = (hr + 11) % 12 + 1;
        time = std::format("{:02}", hr) + ':' + std::format("{:02}", min);
        time += pm ? " PM" : " AM";
    } else time = std::format("{:02}", hr) + ':' + std::format("{:02}", min);

    // Update label
    _date_button->setText(date + '\n' + time);
}

void gui::Clock::set_date_format(date_format format) {
    _date_format = format;
    if (_date_format == DATE_FORMAT_EXTENDED) {
        wrapper->setWidth(151);
    } else wrapper->setWidth(94);
}

void gui::Clock::set_time_format(time_format format) {
    _time_format = format;
}
