#include "clock.h"
#include "game.h"
#include "gui/theme.h"
#include "simulation/view.h"
#include "util/calendar_time.h"

// =======================================================================================

void gui::widget::clock::init(game& g) {
    // Create base widget
    _base = tgui::Panel::create();
    {
        _base->setWidth(230);
        auto r = _base->getRenderer();
        r->setBorders(1);
        r->setPadding(2);
    }

    // Create vertical layout
    auto layout_v = tgui::VerticalLayout::create();
    layout_v->getRenderer()->setSpaceBetweenWidgets(2);

    // Create top row
    _date_label = tgui::Label::create();
    {
        _date_label->setScrollbarPolicy(tgui::Scrollbar::Policy::Never);
        _date_label->setEnabled(false);
        _date_label->getRenderer()->setTextSize(TEXT_SIZE);
        layout_v->add(_date_label);
    }

    // Create middle row
    auto layout_wrapper = tgui::HorizontalLayout::create();
    {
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
        tps_label->setWidth(38);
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
        _ctl_tps->setInputValidator(tgui::EditBox::Validator::UInt);
        _ctl_tps->setMouseCursor(tgui::Cursor::Type::Text);
        _ctl_tps->onReturnKeyPress(&tgui::EditBox::setFocused, _ctl_tps, false);
        tps_widget->add(_ctl_tps);

        // Finalize
        layout_wrapper->add(tps_widget);
        layout_v->add(layout_wrapper);
        layout_v->addSpace(0.15);
    }

    // Create bottom row
    layout_wrapper = tgui::HorizontalLayout::create();
    {
        layout_wrapper->getRenderer()->setSpaceBetweenWidgets(2);

        // Create pause button
        _ctl_pause = tgui::ToggleButton::create("PAUSE");
        _ctl_pause->setIgnoreKeyEvents(true);
        _ctl_pause->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_ctl_pause);

        // Create max speed button
        _ctl_max = tgui::ToggleButton::create("MAX");
        _ctl_max->setIgnoreKeyEvents(true);
        _ctl_max->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_ctl_max);

        // Create speed decrement button
        _ctl_decrement = tgui::Button::create("-");
        _ctl_decrement->setIgnoreKeyEvents(true);
        _ctl_decrement->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_ctl_decrement);

        // Create speed increment button
        _ctl_increment = tgui::Button::create("+");
        _ctl_increment->setIgnoreKeyEvents(true);
        _ctl_increment->getRenderer()->setTextSize(TEXT_SIZE);
        layout_wrapper->add(_ctl_increment);

        // Finalize
        layout_v->add(layout_wrapper);
    }

    // Finalize
    _base->add(layout_v);
    bind_callbacks(g);
}

// =======================================================================================

void gui::widget::clock::update(const game& g, const sim::view& v) {
    util::timestamp ts = util::to_timestamp(v.query_tick());
    char buf[64] = "";

    // Convert time to string
    if (_format == FORMAT_12_HR) {
        const bool pm = ts.hr > 11;
        ts.hr = (ts.hr + 11) % 12 + 1;
        pm ? std::sprintf(buf, "%02u:%02u PM", ts.hr, ts.min)
           : std::sprintf(buf, "%02u:%02u AM", ts.hr, ts.min);
    } else std::sprintf(buf, "%02u:%02u", ts.hr, ts.min);
    _time_label->setText(buf);

    // Convert date to string
    const i32 written = std::sprintf(buf, "%u %s %u", ts.d, MONTH_TO_STRING[ts.m], ts.y);
    assert(written <= 64);
    _date_label->setText(buf);

    // Update clock widgets
    if (!_ctl_tps->isFocused()) {
        const bool max_tps = g.get_flag(game::FLAG_MAX_TPS);
        _ctl_tps->setEnabled(!max_tps);
        if (max_tps) {
            _ctl_tps->setInputValidator(tgui::EditBox::Validator::All);
            _ctl_tps->setEnabled(false);
            _ctl_tps->setText("max");
        } else {
            std::sprintf(buf, "%u", g.get_tps());
            _ctl_tps->setInputValidator(tgui::EditBox::Validator::UInt);
            _ctl_tps->setEnabled(true);
            _ctl_tps->setText(buf);
        }
    }

    // Update buttons
    _ctl_pause->setDown(g.get_flag(game::FLAG_PAUSED));
    _ctl_max->setDown(g.get_flag(game::FLAG_MAX_TPS));
}

// =======================================================================================

void gui::widget::clock::bind_callbacks(game& g) {

    _ctl_pause->onToggle(&game::set_flag, &g, game::FLAG_PAUSED);
    _ctl_max->onToggle(&game::set_flag, &g, game::FLAG_MAX_TPS);

    _ctl_decrement->onPress([this, &g]() {
        const u32 tps = g.get_tps();
        g.set_tps(tps - 1);
        g.set_flag(game::FLAG_MAX_TPS, false);
    });

    _ctl_increment->onPress([this, &g]() {
        const u32 tps = g.get_tps();
        g.set_tps(tps + 1);
        g.set_flag(game::FLAG_MAX_TPS, false);
    });

}

// =======================================================================================
