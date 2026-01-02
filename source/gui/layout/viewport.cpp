#include "viewport.h"
#include "event/dispatcher.h"
#include "event/state.h"
#include "gui/utility.h"
#include "gui/widgets.h"
#include "inspector/inspector.h"
#include <format>

// TEMP
#include "statedata/kepler_orbit.h"
// TEMP

// The pixel length of the map scale
#define SCALE_PX (base->getSize().x * 0.2)

#define MAX_CULL (_zoom > 265)

// Constants
constexpr float ENTITY_MIN_SIZE = 3;
constexpr float ENTITY_OUTLINE = 1.25;
constexpr float TRAJECTORY_OUTLINE = 1.25;
constexpr float MARQUEE_OUTLINE = 1;

gui::lyt::Viewport::Viewport():
    _theme(nullptr), _locked(ID_NULL), _zoom(0), _dragging(DRAG_NONE) { }

void gui::lyt::Viewport::create(const theme& th) {
    _theme = &th;

    // Create base panel
    base = tgui::Panel::create(); {
        base->setAutoLayout(tgui::AutoLayout::Fill);
        auto r = base->getRenderer();
        r->setBorders(1);
        r->setBackgroundColor(tgui::Color::Transparent);
    }

    // Create top scale label
    scale_label_top = tgui::Label::create(); {
        base->add(scale_label_top);
        scale_label_top->setPosition(5, "parent.h - 36");
        auto r = scale_label_top->getRenderer();
        r->setTextSize(12);
    }

    // Create bottom scale label
    scale_label_bot = tgui::Label::copy(scale_label_top); {
        base->add(scale_label_bot);
        scale_label_bot->setPosition(5, "parent.h - 21");
    }

    // Bind callbacks
    base->onSizeChange(&Viewport::rebuild_bounds, this);

    // Create zoom levels

    // TEMP this should be configurable
    constexpr double MIN_ZOOM = units::km_to_au(100000.0) / 1920;
    constexpr double MAX_ZOOM = units::ly_to_au(12500.0) / 1920;
    // TEMP

    _zoom_levels.push_back(MIN_ZOOM);
    while (_zoom_levels.back() < MAX_ZOOM) {
        _zoom_levels.push_back(_zoom_levels.back() * 1.1);
    }
}

void gui::lyt::Viewport::subscribe_events(ev::Dispatcher& dispatcher) {
    const tgui::BackendGui& gui = *base->getParentGui();

    // Mouse button down
    std::function efunc = [&](const SDL_Event& e) {
        vec2 pos = get_window_pos(gui, { e.button.x, e.button.y });
        tgui::Widget::Ptr pt = gui.getWidgetAtPos({ (float)pos.x, (float)pos.y }, true);

        // Determine if click location is valid
        bool accept = pt == base || pt == scale_label_top || pt == scale_label_bot;
        bool accept_include_all = accept;
        if (!accept_include_all && pt != nullptr) {
            if (pt->getParent() == base.get()) { accept_include_all = true; }
        }
        if (!accept && !accept_include_all) { return; }

        // Set cursor position relative to viewport
        pos = get_relative_pos(base, { e.button.x, e.button.y });

        switch (e.button.button) {
            // Left-click drag for marquee selection
            case DRAG_MARQUEE_TYPE:
                if (!accept) { _dragging = DRAG_NONE; return; }
                _dragging = DRAG_MARQUEE_TYPE;
                _drag_down = to_map(pos);
                _drag_up = _drag_down;
                return;
            // Middle-click drag for camera panning
            case DRAG_CAMERA_PAN_TYPE:
                if (!accept_include_all) { _dragging = DRAG_NONE; return; }
                _dragging = DRAG_CAMERA_PAN_TYPE;
                _drag_down = to_map(pos);
                _drag_up = _drag_down;
                return;
            // Right-click for context menu
            case SDL_BUTTON_RIGHT:
                _dragging = DRAG_NONE;
                if (!accept) { return; }

                // TODO: implement context menu

                return;
            default: return;
        }
    };
    dispatcher.subscribe(SDL_EVENT_MOUSE_BUTTON_DOWN, efunc);

    // Mouse button up
    efunc = [&](const SDL_Event& e) {
        _drag_up = to_map(get_relative_pos(base, { e.button.x, e.button.y }));
        if (_dragging == DRAG_MARQUEE_TYPE) {

            // TODO: implement marquee select

        }
        _dragging = DRAG_NONE;
    };
    dispatcher.subscribe(SDL_EVENT_MOUSE_BUTTON_UP, efunc);

    // Mouse motion
    efunc = [&](const SDL_Event& e) {
        if (_dragging == DRAG_NONE) { return; }
        vec2 pos = get_window_pos(gui, { e.button.x, e.button.y });
        tgui::Widget::Ptr pt = gui.getWidgetAtPos({ (float)pos.x, (float)pos.y }, true);
        bool on_viewport = pt == base || pt == scale_label_top || pt == scale_label_bot;

        // Set cursor position relative to viewport
        pos = get_relative_pos(base, { e.button.x, e.button.y });
        _drag_up = to_map(pos);

        // Handle drag logic
        switch (_dragging) {
            // Left-click drag for marquee selection
            case DRAG_MARQUEE_TYPE:
                _drag_up.x = std::clamp(_drag_up.x, _bounds.x, _bounds.x + _bounds.w);
                _drag_up.y = std::clamp(_drag_up.y, _bounds.y, _bounds.y + _bounds.h);
                return;
            // Middle-click drag for camera panning
            case DRAG_CAMERA_PAN_TYPE:
                if (on_viewport) { shift(_drag_down - to_map(pos)); }
                return;
            default: return;
        }
    };
    dispatcher.subscribe(SDL_EVENT_MOUSE_MOTION, efunc);
}

bool gui::lyt::Viewport::handle_event(const SDL_Event& e) {
    const tgui::BackendGui& gui = *base->getParentGui();

    // Check if cursor is on viewport
    tgui::Vector2f cursor = gui.mapPixelToCoords(gui.getLastMousePosition());
    tgui::Widget::Ptr below_cursor = gui.getWidgetAtPos(cursor, true);
    if (below_cursor == nullptr) { return false; }
    bool on_label = below_cursor->getParent() == base.get();
    bool on_viewport = on_label || below_cursor == base;

    // Quit if cursor is not on viewport
    if (!on_viewport) { return false; }

    // Use relative position for cursor
    cursor -= base->getAbsolutePosition();
    vec2 pos = { cursor.x, cursor.y };

    // Read event
    bool shift_down = ev::state::key_down(SDL_SCANCODE_LSHIFT);
    switch (e.type) {
        // Mouse scroll to zoom
        case SDL_EVENT_MOUSE_WHEEL:
            if (shift_down) {
                zoom_into(-3 * e.wheel.integer_y, pos);
            } else zoom_into(-e.wheel.integer_y, pos);
            return true;
        // Keybinds
        case SDL_EVENT_KEY_DOWN: switch (e.key.scancode) {
            // Keybind to zoom out
            case SDL_SCANCODE_MINUS:
                if (shift_down) {
                    zoom_in(3);
                } else zoom_in(1);
                return true;
            // Keybind to zoom in
            case SDL_SCANCODE_EQUALS:
                if (shift_down) {
                    zoom_in(-3);
                } else zoom_in(-1);
                return true;
            // Keybind to pan up
            case SDL_SCANCODE_W:
            case SDL_SCANCODE_UP:
                if (shift_down) {
                    shift(0, 30 * zoom_scaling());
                } else shift(0, 10 * zoom_scaling());
                return true;
            // Keybind to pan left
            case SDL_SCANCODE_A:
            case SDL_SCANCODE_LEFT:
                if (shift_down) {
                    shift(-30 * zoom_scaling(), 0);
                } else shift(-10 * zoom_scaling(), 0);
                return true;
            // Keybind to pan down
            case SDL_SCANCODE_S:
            case SDL_SCANCODE_DOWN:
                if (shift_down) {
                    shift(0, -30 * zoom_scaling());
                } else shift(0, -10 * zoom_scaling());
                return true;
            // Keybind to pan right
            case SDL_SCANCODE_D:
            case SDL_SCANCODE_RIGHT:
                if (shift_down) {
                    shift(30 * zoom_scaling(), 0);
                } else shift(10 * zoom_scaling(), 0);
                return true;
            // Unhandled key
            default: return false;
        }
        // Unhandled event
        default: return false;
    }
}

void gui::lyt::Viewport::update(const Inspector& ins) {
    if (locked()) { set_center(ins.query_position(_locked)); }

    // Update map scale labels
    double scale_au = SCALE_PX * zoom_scaling();
    double scale_ly = units::au_to_ly(scale_au);
    std::string scale_label_AU = std::format("{:.{}f}", scale_au, 3) + " AU";
    std::string scale_label_LY = std::format("{:.{}f}", scale_ly, 3) + " LY";
    scale_label_top->setText(scale_label_AU);
    scale_label_bot->setText(scale_label_LY);

    // Find objects to display
    _to_display.clear();
    _to_display_orbits.clear(); {
        // Slightly expand bounds for smooth edge cutoff
        double x_padding = _bounds.w / 10;
        double y_padding = _bounds.h / 10;
        vec2 padded_tl = _bounds.get_corner(rect::TL) + vec2(-x_padding, y_padding);
        vec2 padded_br = _bounds.get_corner(rect::BR) + vec2(x_padding, -y_padding);

        // TEMP
        constexpr double CULL_LEVEL_EX_MOONS = units::km_to_au(3000000.0);
        bool cull_moons = zoom_scaling() > CULL_LEVEL_EX_MOONS;

        constexpr double CULL_LEVEL_EX_PLANETS = 15;
        bool cull_planets = zoom_scaling() > CULL_LEVEL_EX_PLANETS;
        // TEMP

        // Query for objects to display
        for (id_t id: ins.query_map(rect(padded_tl, padded_br))) {
            // TEMP
            if (cull_moons && ins.query_object_type(id) == obj_type::MOON) { continue; }
            if (cull_planets && ins.query_object_type(id) == obj_type::PLANET) { continue; }
            // TEMP

            // Generate display package
            float size = ins.query_object_size(id) / zoom_scaling();
            size = std::max(size, ENTITY_MIN_SIZE);
            std::string label = ins.query_object_name(id);
            vec2 pos = to_screen(ins.query_position(id));
            _to_display.emplace_back(id, size, std::move(label), pos);

            // TEMP generate orbit path
            if (ins.query_object_type(id) == obj_type::PLANET) {
                ellipse e = sd::PRESET_KEPLER_ORBITS[id % 27 - 1].path();
                while (ins.query_object_type(id) != obj_type::STAR) { id--; }
                e.center = to_screen(e.center + ins.query_position(id));
                e.semi_major /= zoom_scaling();
                e.semi_minor /= zoom_scaling();
                _to_display_orbits.push_back(e);
            } else if (ins.query_object_type(id) == obj_type::MOON) {
                ellipse e = sd::PRESET_KEPLER_ORBITS[id % 27 - 1].path();
                while (ins.query_object_type(id) != obj_type::PLANET) { id--; }
                e.center = to_screen(e.center + ins.query_position(id));
                e.semi_major /= zoom_scaling();
                e.semi_minor /= zoom_scaling();
                _to_display_orbits.push_back(e);
            }
            // TEMP
        }
    }

    // Update labels for displayed objects
    _active_labels.clear();
    for (const dpkg& pkg: _to_display) {
        // Handle label
        if (pkg.label != "" && !MAX_CULL) {
            tgui::Label::Ptr label;
            _active_labels.insert(pkg.id);

            // Create label if it doesn't exist
            auto it = _labels.find(pkg.id);
            if (it == _labels.end()) {
                label = wdgt::create_hyperlink(pkg.label, _theme->vp_entity_neutral, _theme->text_superheavy); // TODO: label color should be chosen dynamically
                label->setOrigin(0.5, 0);
                label->onClick(&Viewport::lock_on, this, pkg.id); // TODO: still need to decide what interacting w/ map label actually does
                base->add(label);
                _labels.emplace(pkg.id, label);
            } else label = it->second;

            // Update label position
            label->setPosition(pkg.pos.x, pkg.pos.y + pkg.size + ENTITY_OUTLINE);
        }
    }
    
    // Remove unused labels
    auto it = _labels.begin();
    while (it != _labels.end()) {
        if (!_active_labels.contains(it->first)) {
            base->remove(it->second);
            it = _labels.erase(it);
        } else it++;
    }
}

void gui::lyt::Viewport::display(gfx::renderer r) {
    assert(r.good());

    // Constrain renderer to screen area of viewport
    vec2 area = r.constrain(base);
    r.set_color(_theme->vp_background);
    gfx::render_fill_rect(r, 0, 0, area.x, area.y);

    // Render orbital trajectories
    r.set_color(_theme->vp_trajectory_1);
    for (const ellipse& e: _to_display_orbits) {
        gfx::render_ellipse(r, e, TRAJECTORY_OUTLINE);
    }

    // Display objects
    for (const dpkg& pkg: _to_display) {

        // TEMP just render tiny dots when zoomed out far enough
        if (MAX_CULL) {
            r.set_color(_theme->vp_entity_outline);
            gfx::render_fill_rect(r, pkg.pos.x - 0.5, pkg.pos.y - 0.5, 1, 1);
            continue;
        }
        // TEMP

        // Render entity
        r.set_color(_theme->vp_entity_neutral); // TODO: the color of the entity should be picked dynamically
        gfx::render_fill_circle(r, pkg.pos, pkg.size);
        r.set_color(_theme->vp_entity_outline);
        gfx::render_circle(r, pkg.pos, pkg.size, ENTITY_OUTLINE);
    }

    // Draw marquee selection box
    if (_dragging == DRAG_MARQUEE_TYPE) {
        // Build marquee box and normalize
        rect marquee = rect(_drag_down, _drag_up).normalize();
        vec2 tl = to_screen(marquee.get_corner(rect::TL));
        vec2 br = to_screen(marquee.get_corner(rect::BR));
        r.set_color(175, 175, 175, 255 / 10); // TODO: make marquee color configurable
        gfx::render_fill_rect(r, tl, br);
        r.set_color(175, 175, 175, 255); // TODO: make marquee color configurable
        gfx::render_rect(r, tl, br, MARQUEE_OUTLINE);
    }

    // Draw map scale
    r.set_color(_theme->text);
    gfx::render_fill_rect(r, 6, base->getSize().y - 21, SCALE_PX, 1); // TODO: try not to have magic numbers here

    // Restore renderer to full screen area
    r.unconstrain();
}

vec2 gui::lyt::Viewport::to_map(vec2 pt) const {
    vec2 offset = pt * zoom_scaling();
    offset.y *= -1;
    return _bounds.get_corner(rect::TL) + offset;
}

vec2 gui::lyt::Viewport::to_screen(vec2 pt) const {
    pt -= _bounds.get_corner(rect::TL);
    pt /= zoom_scaling();
    pt.y *= -1;
    return pt;
}

bool gui::lyt::Viewport::locked() const { return _locked != ID_NULL; }
void gui::lyt::Viewport::lock_on(id_t id) { _locked = id; }
void gui::lyt::Viewport::lock_off() { _locked = ID_NULL; }
rect gui::lyt::Viewport::bounds() const { return _bounds; }

void gui::lyt::Viewport::set_bounds(rect bbox) {
    auto [w, h] = base->getSize();

    // Find which axis to use for zoom level change to preserve aspect ratio
    double bbox_aspect_ratio = bbox.w / bbox.h;
    double screen_aspect_ratio = w / h;
    set_zoom_scaling(bbox_aspect_ratio > screen_aspect_ratio ? bbox.w / w : bbox.h / h);

    // Move bounding box center and rebuild
    set_center(bbox.get_center());
    rebuild_bounds();
}

void gui::lyt::Viewport::set_center(vec2 pt) { _bounds.shift(pt - _bounds.get_center()); }
void gui::lyt::Viewport::shift(double x, double y) { _bounds.shift(x, y); }
void gui::lyt::Viewport::shift(vec2 offset) { shift(offset.x, offset.y); }
double gui::lyt::Viewport::zoom_scaling() const { return _zoom_levels[_zoom]; }

void gui::lyt::Viewport::set_zoom_scaling(double sc) {
    // Find the closest zoom level to the requested scaling
    auto it = std::lower_bound(_zoom_levels.begin(), _zoom_levels.end(), sc);

    // Case where requested scaling is larger than max zoom
    if (it == _zoom_levels.end()) {
        _zoom = _zoom_levels.size() - 1;
    // Case where requested scaling is lower than min zoom
    } else if (it == _zoom_levels.begin()) {
        _zoom = 0;
    // General case
    } else {
        size_t idx = std::distance(_zoom_levels.begin(), it);
        double diff_upper = *it - sc;
        double diff_lower = sc - *std::prev(it);
        if (diff_upper < diff_lower) {
            _zoom = idx;
        } else _zoom = --idx;
    }

    // Update bounds
    rebuild_bounds();
}

void gui::lyt::Viewport::set_zoom(int32 z) {
    _zoom = std::clamp<int32>(z, 0, _zoom_levels.size() - 1);
    rebuild_bounds();
}

void gui::lyt::Viewport::zoom_in(int32 z) { set_zoom(_zoom + z); }

void gui::lyt::Viewport::zoom_into(int32 z, vec2 pt) {
    vec2 offset = to_map(pt);
    zoom_in(z);
    offset -= to_map(pt);
    _bounds.shift(offset);
}

void gui::lyt::Viewport::rebuild_bounds() {
    auto [w, h] = base->getInnerSize();
    vec2 offset = { w / 2, h / 2 };
    vec2 center = _bounds.get_center();
    offset *= zoom_scaling();
    _bounds = rect(center + offset, center - offset);
}
