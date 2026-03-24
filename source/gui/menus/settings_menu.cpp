#include "settings_menu.h"
#include "game.h"

// =======================================================================================

/// <summary>
/// Creates a generic scrollable panel for use in menus.
/// </summary>
/// <returns>The scrollable panel.</returns>
static tgui::ScrollablePanel::Ptr create_menu_panel() {
    tgui::ScrollablePanel::Ptr panel = tgui::ScrollablePanel::create();
    auto r = panel->getRenderer();
    r->setPadding({ 2, 0, 2, 0 });
    r->setBorders({ 0, 0, 0, 1 });
    r->setScrollbarWidth(10);
    return panel;
}

// =======================================================================================

/// <summary>
/// Formats the specified float value to a string with the specified precision.
/// </summary>
/// <param name="f">The float.</param>
/// <param name="prec">The precision in digits after the decimal.</param>
/// <returns>The formatted string.</returns>
static std::string format_float(const f32 f, const i32 prec) {
    char buf[64] = "";
    std::snprintf(buf, sizeof(buf), "%.*f", prec, f);
    return std::string(buf);
}

// =======================================================================================

/// <summary>
/// Creates and initializes a menu field.
/// </summary>
/// <param name="label">The label.</param>
template <typename T>
static gui::widget::labeled<T> create_field(const std::string& label) {
    gui::widget::labeled<T> field;
    field.init();
    field.set_text(label);
    field.set_size("100%", 24);
    field->getRenderer()->setPadding({ 0, 2, 0, 2 });
    field.get_widget()->setWidth("35%");
    return field;
}

// =======================================================================================

/// <summary>
/// Initializes an edit box widget for the settings menu.
/// </summary>
/// <param name="edit_box">The edit box.</param>
static void init_edit_box(tgui::EditBox::Ptr eb) {
    eb->setAlignment(tgui::HorizontalAlignment::Right);
    eb->setMouseCursor(tgui::Cursor::Type::Text);
    auto r = eb->getRenderer();
    r->setBorders(1);
    r->setPadding({ 2, 0, 2, 0 });
}

// =======================================================================================

void gui::settings_menu::init(game& g) {
    const config::data& settings = g.get_settings();
    _base = tgui::Group::create();

    // Create tab panel
    tgui::Panel::Ptr tab_panel = tgui::Panel::create();
    tab_panel->setAutoLayout(tgui::AutoLayout::Fill);
    _base->add(tab_panel);

    // Create tabpanels
    _tpanels.init();
    {
        _tpanels.set_size("100%");
        _tpanels.set_tabs_height(20);
        
        // Add game menu
        tgui::Panel::Ptr game_menu = _tpanels.add_tab("Game");
        init_game_menu(game_menu, settings);

        // Add controls menu
        tgui::Panel::Ptr controls_menu = _tpanels.add_tab("Controls");
        init_controls_menu(controls_menu, settings);

        // Add UI menu
        tgui::Panel::Ptr ui_menu = _tpanels.add_tab("UI");
        init_ui_menu(ui_menu, settings);

        // Add video menu
        tgui::Panel::Ptr video_menu = _tpanels.add_tab("Video");
        init_video_menu(video_menu, settings);
    }
    tab_panel->add(_tpanels);

    { // Create buttons
        auto create_button = [w = BUTTON_WIDTH](const std::string& st) {
            tgui::Button::Ptr button = tgui::Button::create(st);
            button->setWidth(w);
            button->setHeight("100%");
            return button;
        };

        tgui::Group::Ptr buttons = tgui::Group::create();
        buttons->setAutoLayout(tgui::AutoLayout::Bottom);
        buttons->setHeight(BUTTON_HEIGHT + 4);
        buttons->getRenderer()->setPadding({ 2, 2, 2, 2 });
        _base->add(buttons);

        // Create left button grid
        tgui::Grid::Ptr button_grid_left = tgui::Grid::create();
        button_grid_left->setAutoLayout(tgui::AutoLayout::Left);
        button_grid_left->setWidth(2 * BUTTON_WIDTH + 2);
        button_grid_left->setHeight("100%");
        buttons->add(button_grid_left);

        // Create left buttons
        _default = create_button("Default");
        _reset = create_button("Reset");
        button_grid_left->addWidget(_default, 0, 0);
        button_grid_left->addWidget(_reset, 0, 1);

        // Create right button grid
        tgui::Grid::Ptr button_grid_right = tgui::Grid::create();
        button_grid_right->setAutoLayout(tgui::AutoLayout::Right);
        button_grid_right->setWidth(2 * BUTTON_WIDTH + 2);
        button_grid_right->setHeight("100%");
        buttons->add(button_grid_right);

        // Create right buttons
        _cancel = create_button("Cancel");
        _apply = create_button("Apply");
        button_grid_right->addWidget(_cancel, 0, 0);
        button_grid_right->addWidget(_apply, 0, 1);

        // Bind callbacks
        _default->onPress(&settings_menu::display_settings, this, config::data());
        _reset->onPress(&settings_menu::display_settings, this, std::ref(settings));
        _apply->onPress(&game::set_settings, &g, std::ref(_curr));
    }

    // Set initial menu state
    _tpanels.select_tab(TAB_GAME);
    display_settings(settings);
}

// =======================================================================================

void gui::settings_menu::update(const game& g, const sim::view& v) {
    const config::data default_config = config::data();
    const bool has_diff = _curr != g.get_settings();

    // Enable or disable buttons
    _default->setEnabled(default_config != _curr);
    _reset->setEnabled(has_diff);
    _apply->setEnabled(has_diff);
}

// =======================================================================================

void gui::settings_menu::display_settings(const config::data& s) {
    _curr = s;

    // Set game menu fields

    // Set controls menu fields

    // Set UI menu fields
    _in_dpi->setText(format_float(_curr.dpi, 1));

    // Set video menu fields
    _in_fps->setText(std::to_string(_curr.fps));

    /* TODO: finish */

}

// =======================================================================================

void gui::settings_menu::init_game_menu(tgui::Panel::Ptr m, const config::data& s) {
    // Create scroll panel
    tgui::ScrollablePanel::Ptr panel = create_menu_panel();
    m->add(panel);

    // Create vertical layout
    tgui::GrowVerticalLayout::Ptr layout = tgui::GrowVerticalLayout::create();
    panel->add(layout);

    /* TODO: finish */

}

// =======================================================================================

void gui::settings_menu::init_controls_menu(tgui::Panel::Ptr m, const config::data& s) {
    // Create scroll panel
    tgui::ScrollablePanel::Ptr panel = create_menu_panel();
    m->add(panel);

    // Create vertical layout
    tgui::GrowVerticalLayout::Ptr layout = tgui::GrowVerticalLayout::create();
    panel->add(layout);

    /* TODO: finish */

}

// =======================================================================================

void gui::settings_menu::init_ui_menu(tgui::Panel::Ptr m, const config::data& s) {
    // Create scroll panel
    tgui::ScrollablePanel::Ptr panel = create_menu_panel();
    m->add(panel);

    // Create vertical layout
    tgui::GrowVerticalLayout::Ptr layout = tgui::GrowVerticalLayout::create();
    panel->add(layout);

    { // DPI field
        widget::labeled field = create_field<tgui::EditBox>("UI Scaling");
        layout->add(field);

        _in_dpi = field.get_widget();
        init_edit_box(_in_dpi);
        _in_dpi->setInputValidator(tgui::EditBox::Validator::Float);
        _in_dpi->onReturnOrUnfocus([this](const tgui::String& st) {
            char buf[4] = "1.0";

            // Interpret string
            f32 dpi = 1;
            if (st != "") {
                // Parse input
                const i32 p = st.find('.');
                const i32 val = st.substr(0, p).toInt();
                i32 tenth = 0;
                if (p < st.size() - 1) {
                    tenth = st[p + 1] - '0';
                }

                // Clamp or apply value
                if (val < 1) {
                    dpi = 1;
                    std::memcpy(buf, "1.0", 4);
                } else if (5 < val || (val == 5 && tenth != 0)) {
                    dpi = 5;
                    std::memcpy(buf, "5.0", 4);
                } else {
                    dpi = val + (tenth / 10.f);
                    const i32 written = std::sprintf(buf, "%d.%d", val, tenth);
                    assert(written <= 4);
                }
            }
            _curr.dpi = dpi;
            _in_dpi->setText(buf);
            _in_dpi->setFocused(false);
        });
    }

    /* TODO: finish */

}

// =======================================================================================

void gui::settings_menu::init_video_menu(tgui::Panel::Ptr m, const config::data& s) {
    // Create scroll panel
    tgui::ScrollablePanel::Ptr panel = create_menu_panel();
    m->add(panel);

    // Create vertical layout
    tgui::GrowVerticalLayout::Ptr layout = tgui::GrowVerticalLayout::create();
    panel->add(layout);

    { // FPS field
        widget::labeled field = create_field<tgui::EditBox>("Frame Rate");
        layout->add(field);

        _in_fps = field.get_widget();
        init_edit_box(_in_fps);
        _in_fps->setInputValidator(tgui::EditBox::Validator::UInt);
        _in_fps->onReturnOrUnfocus([this](const tgui::String& st) {
            _in_fps->setFocused(false);

            // Parse input
            const u8 fps = st.toUInt(30);
            if (fps < 30) {
                _curr.fps = 30;
                _in_fps->setText("30");
            } else if (120 < fps) {
                _curr.fps = 120;
                _in_fps->setText("120");
            } else {
                _curr.fps = fps;
                _in_fps->setText(std::to_string(_curr.fps));
            }
        });
    }

    /* TODO: finish */

}

// =======================================================================================
