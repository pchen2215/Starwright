#include "viewport.h"
#include "common/constants/space_constants.h"
#include "gui/utility.h"
#include "gui/theme.h"
#include "inspector/inspector.h"
#include "simulation/core.h"
#include "sys/event_router.h"
#include "sys/in.h"

#include <format>

// TEMP
#include "data/rdat/orbit.h"
// TEMP

// Defines
#define SCALE_PX (base->getSize().x * 0.2) // px length of map scale
#define MAX_CULL (_zoom > 510) // when to switch to simple display

// Viewport display constants
static constexpr f32 ENTITY_MIN_SIZE = 3;
static constexpr f32 ENTITY_OUTLINE = 1.25;
static constexpr f32 TRAJECTORY_OUTLINE = 1.25;
static constexpr f32 BOX_SELECT_OUTLINE = 1;

// Drag constants
static constexpr u8 DRAG_NONE = -1;
static constexpr u8 DRAG_CAMERA_PAN = SDL_BUTTON_MIDDLE;
static constexpr u8 DRAG_BOX_SELECT = SDL_BUTTON_LEFT;

gui::lyt::Viewport::Viewport():
    _theme(nullptr), _locked(exl::U64_MAX), _zoom(0),
    _dragging(DRAG_NONE), _prev_labels(0) { }

void gui::lyt::Viewport::create(const theme::data& th) {
    _theme = &th;

    // Create base
    base = tgui::Panel::create(); {
        base->setAutoLayout(tgui::AutoLayout::Fill);
        auto r = base->getRenderer();
        r->setBorders(1);
        r->setBackgroundColor(tgui::Color::Transparent);
    }

    // Create top scale label
    _scale_label_top = tgui::Label::create(); {
        _scale_label_top->setPosition(5, "parent.h - 36");
        _scale_label_top->setEnabled(false);
        _scale_label_top->getRenderer()->setTextSize(12);
        base->add(_scale_label_top);
    }

    // Create bottom scale label
    _scale_label_bot = tgui::Label::create(); {
        _scale_label_bot->setPosition(5, "parent.h - 21");
        _scale_label_bot->setEnabled(false);
        _scale_label_bot->getRenderer()->setTextSize(12);
        base->add(_scale_label_bot);
    }

    // Bind callbacks
    base->onSizeChange(&Viewport::rebuild_bounds, this);
    base->onMouseEnter([&]() {
        if (_dragging == DRAG_CAMERA_PAN) {
            tgui::BackendGui& gui = *base->getParentGui();
            gui.setOverrideMouseCursor(tgui::Cursor::Type::Move);
        }
    });
    base->onMouseLeave([&]() {
        if (_dragging == DRAG_CAMERA_PAN) {
            tgui::BackendGui& gui = *base->getParentGui();
            gui.restoreOverrideMouseCursor();
        }
    });

    // Create zoom levels

    // TEMP this should be configurable
    constexpr f64 MIN_ZOOM = units::km_to_au(100000.0) / 1920;
    constexpr f64 MAX_ZOOM = units::ly_to_au(12500.0) / 1920;
    // TEMP

    _zoom_levels.push_back(MIN_ZOOM);
    while (_zoom_levels.back() < MAX_ZOOM) {
        _zoom_levels.push_back(_zoom_levels.back() * 1.05);
    }
}

void gui::lyt::Viewport::subscribe_to_router(sys::evt::router& rt) {
    // Mouse button down
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_DOWN, [&](const SDL_Event& e) {
        tgui::BackendGui& gui = *base->getParentGui();
        exl::vec2f pos = to_window_pos(gui, e.button.x, e.button.y);
        tgui::Widget::Ptr pt = gui.getWidgetAtPos(tgui::Vector2f(pos.x, pos.y), true);

        // Break drag if clicked outside viewport or non-drag button clicked
        bool valid_pos = pt != nullptr && (pt == base || pt->getParent() == base.get());
        u8 button = e.button.button;
        bool valid_button = button == DRAG_BOX_SELECT || button == DRAG_CAMERA_PAN;
        if (!valid_pos || !valid_button) {
            _dragging = DRAG_NONE;
            return;
        }

        // Record drag down state
        pos = to_relative_pos(base, e.button.x, e.button.y);
        _dragging = button;
        _drag_down = to_map(pos);
        _drag_curr = _drag_down;

        // Change cursor if camera panning
        if (_dragging == DRAG_CAMERA_PAN) {
            gui.setOverrideMouseCursor(tgui::Cursor::Type::Move);
        } else gui.restoreOverrideMouseCursor();
    });

    // Mouse button up
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_UP, [&](const SDL_Event& e) {
        tgui::BackendGui& gui = *base->getParentGui();

        // Reset cursor if camera panning
        if (_dragging == DRAG_CAMERA_PAN) {
            gui.restoreOverrideMouseCursor();
        }

        // Box selection logic
        _drag_curr = to_map(to_relative_pos(base, e.button.x, e.button.y));
        if (_dragging == DRAG_BOX_SELECT) {

            // TODO: implement box select

        }
        _dragging = DRAG_NONE;
    });

    // Mouse motion
    rt.subscribe(SDL_EVENT_MOUSE_MOTION, [&](const SDL_Event& e) {
        const tgui::BackendGui& gui = *base->getParentGui();
        if (_dragging == DRAG_NONE) { return; }
        exl::vec2f pos = to_window_pos(gui, e.button.x, e.button.y);
        tgui::Widget::Ptr pt = gui.getWidgetAtPos(tgui::Vector2f(pos.x, pos.y), true);

        // Check if cursor is inside viewport
        bool valid_pos = pt != nullptr && (pt == base || pt->getParent() == base.get());

        // Set cursor position relative to viewport
        pos = to_relative_pos(base, e.button.x, e.button.y);
        _drag_curr = to_map(pos);

        // Box selection logic
        if (_dragging == DRAG_BOX_SELECT) {
            // Clamp selection to area inside viewport
            _drag_curr.x = std::clamp(_drag_curr.x, _bounds.x, _bounds.x + _bounds.w);
            _drag_curr.y = std::clamp(_drag_curr.y, _bounds.y, _bounds.y + _bounds.h);
        // Camera pan logic
        } else if (_dragging == DRAG_CAMERA_PAN && valid_pos) {
            shift(_drag_down - _drag_curr);
        }
    });

    // Mouse wheel scroll
    rt.subscribe(SDL_EVENT_MOUSE_WHEEL, [&](const SDL_Event& e) {
        const tgui::BackendGui& gui = *base->getParentGui();
        exl::vec2f pos = to_window_pos(gui, e.wheel.mouse_x, e.wheel.mouse_y);
        tgui::Widget::Ptr pt = gui.getWidgetAtPos(tgui::Vector2f(pos.x, pos.y), true);

        // Check if cursor is inside viewport
        bool valid_pos = pt != nullptr && (pt == base || pt->getParent() == base.get());
        if (!valid_pos) { return; }

        // Zoom logic
        pos = to_relative_pos(base, e.wheel.mouse_x, e.wheel.mouse_y);
        if (sys::in::key_down(SDL_SCANCODE_LSHIFT)) {
            zoom_into(-3 * e.wheel.integer_y, pos);
        } else zoom_into(-e.wheel.integer_y, pos);
    });
}

void gui::lyt::Viewport::update(const sim::instance& inst, const Inspector& ins) {
    // Handle input
    if (has_cursor()) {
        const bool sh = sys::in::key_down(SDL_SCANCODE_LSHIFT);

        // Camera panning
        if (!locked()) {
            const f64 offset = sh ? 30 * zoom_scaling() : 10 * zoom_scaling();
            if (sys::in::key_down_one(SDL_SCANCODE_UP, SDL_SCANCODE_W)) {
                shift(0, offset);
            }
            if (sys::in::key_down_one(SDL_SCANCODE_DOWN, SDL_SCANCODE_S)) {
                shift(0, -offset);
            }
            if (sys::in::key_down_one(SDL_SCANCODE_LEFT, SDL_SCANCODE_A)) {
                shift(-offset, 0);
            }
            if (sys::in::key_down_one(SDL_SCANCODE_RIGHT, SDL_SCANCODE_D)) {
                shift(offset, 0);
            }
        }

        // Camera zooming
        const f64 z = sh ? 3 : 1;
        if (sys::in::key_down(SDL_SCANCODE_MINUS)) {
            zoom_in(z);
        }
        if (sys::in::key_down(SDL_SCANCODE_EQUALS)) {
            zoom_in(-z);
        }
    }

    // Camera lock
    if (locked()) {
        const sdat::move* const move = inst.move_pkg().find_data(_locked);
        if (move == nullptr) {
            _locked = exl::U64_MAX;
        } else set_center(move->pos);
    }

    { // Update map scale labels
        const f64 scale_au = SCALE_PX * zoom_scaling();
        const f64 scale_ly = units::au_to_ly(scale_au);
        const std::string scale_label_AU = std::format("{:.{}f}", scale_au, 3) + " AU";
        const std::string scale_label_LY = std::format("{:.{}f}", scale_ly, 3) + " LY";
        _scale_label_top->setText(scale_label_AU);
        _scale_label_bot->setText(scale_label_LY);
    }

    // Find objects to display
    _to_display.clear();
    _to_display_orbits.clear(); {

        // TEMP
        constexpr f64 CULL_LEVEL_EX_MOONS = units::km_to_au(3000000.0);
        bool cull_moons = zoom_scaling() > CULL_LEVEL_EX_MOONS;

        constexpr f64 CULL_LEVEL_EX_PLANETS = 15;
        bool cull_planets = zoom_scaling() > CULL_LEVEL_EX_PLANETS;
        // TEMP
        
        // Expand camera bounds by system radius for smooth edge cutoff
        exl::rectd bounds = _bounds;
        {
            bounds.x -= SYSTEM_RADIUS;
            bounds.y -= SYSTEM_RADIUS;
            bounds.w += 2 * SYSTEM_RADIUS;
            bounds.h += 2 * SYSTEM_RADIUS;
        }

        // Query for objects to display
        const std::vector<u64>& viewable = MAX_CULL ? ins.query_map_shallow(bounds)
                                                    : ins.query_map(bounds);
        for (u32 id: viewable) {
            // TEMP
            if (cull_moons && ins.query_object_type(id) == obj_type::MOON) { continue; }
            if (cull_planets && ins.query_object_type(id) == obj_type::PLANET) { continue; }
            // TEMP

            // Generate display package
            f32 size = ins.query_object_size(id) / zoom_scaling();
            size = std::max(size, ENTITY_MIN_SIZE);
            std::string label = ins.query_object_name(id);
            exl::vec2f pos = to_screen(inst.move_pkg()[id].pos);
            _to_display.emplace_back(id, size, std::move(label), pos);

            // TEMP generate orbit path
            if (ins.query_object_type(id) == obj_type::PLANET) {
                ellipse e = rdat::PRESET_KEPLER_ORBITS[id % 27 - 1].path();
                while (ins.query_object_type(id) != obj_type::STAR) { id--; }
                e.center = exl::vec2_cast<f64>(to_screen(e.center + inst.move_pkg()[id].pos));
                e.semi_major /= zoom_scaling();
                e.semi_minor /= zoom_scaling();
                _to_display_orbits.push_back(e);
            } else if (ins.query_object_type(id) == obj_type::MOON) {
                ellipse e = rdat::PRESET_KEPLER_ORBITS[id % 27 - 1].path();
                while (ins.query_object_type(id) != obj_type::PLANET) { id--; }
                e.center = exl::vec2_cast<f64>(to_screen(e.center + inst.move_pkg()[id].pos));
                e.semi_major /= zoom_scaling();
                e.semi_minor /= zoom_scaling();
                _to_display_orbits.push_back(e);
            }
            // TEMP
        }
    }

    // Update labels
    size_t idx = 0;
    for (const dpkg& pkg: _to_display) {
        if (pkg.label == "" || MAX_CULL) { continue; }
        tgui::Label::Ptr label;

        // Allocate new label if there are not enough labels
        if (idx >= _labels.size()) {
            label = tgui::Label::create();
            label->setOrigin(0.5, 0);
            label->setEnabled(false);
            _labels.push_back(label);
        } else label = _labels[idx];

        // Display label
        label->setText(pkg.label);
        label->setPosition(pkg.pos.x, pkg.pos.y + pkg.size + ENTITY_OUTLINE);
        label->getRenderer()->setTextColor((*_theme)[theme::CMP_VP_ENTITY_NEUTRAL]); // TODO: label color should be chosen dynamically
        if (idx >= _prev_labels) { base->add(label); }
        idx++;
    }

    // Clean up unused labels
    for (size_t i = idx; i < _prev_labels; i++) { base->remove(_labels[i]); }
    _prev_labels = idx;
}

void gui::lyt::Viewport::display(gfx::renderer r) {
    assert(r.good());

    // Constrain renderer to screen area of viewport
    exl::vec2f area = r.constrain(base);
    r.set_color((*_theme)[theme::CMP_VP_BACKGROUND]);
    gfx::render_fill_rect(r, 0, 0, area.x, area.y);

    // Render orbital trajectories
    r.set_color((*_theme)[theme::CMP_VP_TRAJECTORY_1]);
    for (const ellipse& e: _to_display_orbits) {
        gfx::render_ellipse(r, e, TRAJECTORY_OUTLINE);
    }

    // Display objects
    for (const dpkg& pkg: _to_display) {

        // TEMP just render tiny dots when zoomed out far enough
        if (MAX_CULL) {
            r.set_color((*_theme)[theme::CMP_VP_ENTITY_OUTLINE]);
            gfx::render_fill_rect(r, pkg.pos.x - 0.5, pkg.pos.y - 0.5, 1, 1);
            continue;
        }
        // TEMP

        // Render entity
        r.set_color((*_theme)[theme::CMP_VP_ENTITY_NEUTRAL]); // TODO: the color of the entity should be picked dynamically
        gfx::render_fill_circle(r, pkg.pos, pkg.size);
        r.set_color((*_theme)[theme::CMP_VP_ENTITY_OUTLINE]);
        gfx::render_circle(r, pkg.pos, pkg.size, ENTITY_OUTLINE);
    }

    // Draw box selection box
    if (_dragging == DRAG_BOX_SELECT) {
        // Build box selection area and normalize
        exl::vec2f pt1 = to_screen(_drag_down);
        exl::vec2f pt2 = to_screen(_drag_curr);
        exl::rectf area = exl::rect_construct(pt1, pt2);

        // Render box selection area
        const gfx::rgba vp_box_color = (*_theme)[theme::CMP_VP_BOX_SELECT];
        if (vp_box_color.a != 0) {
            r.set_color(vp_box_color);
            gfx::render_fill_rect(r, area);
        }
        r.set_color((*_theme)[theme::CMP_VP_BOX_SELECT_OUTLINE]);
        gfx::render_rect(r, area, BOX_SELECT_OUTLINE);
    }

    // Draw map scale
    r.set_color((*_theme)[theme::CMP_TEXT]);
    gfx::render_fill_rect(r, 6, base->getSize().y - 21, SCALE_PX, 1); // TODO: try not to have magic numbers here

    // Restore renderer to full screen area
    r.unconstrain();
}

exl::vec2d gui::lyt::Viewport::to_map(exl::vec2f pt) const {
    exl::vec2d offset = exl::vec2_cast<f64>(pt);
    offset *= zoom_scaling();
    offset.y *= -1;
    return exl::rect_topleft(_bounds) + offset;
}

exl::vec2f gui::lyt::Viewport::to_screen(exl::vec2d pt) const {
    pt -= exl::rect_topleft(_bounds);
    pt /= zoom_scaling();
    pt.y *= -1;
    return exl::vec2_cast<f32>(pt);
}

bool gui::lyt::Viewport::locked() const { return _locked != exl::U64_MAX; }
void gui::lyt::Viewport::lock_on(u32 id) { _locked = id; }
void gui::lyt::Viewport::lock_off() { _locked = exl::U64_MAX; }
exl::rectd gui::lyt::Viewport::bounds() const { return _bounds; }

void gui::lyt::Viewport::set_bounds(exl::rectd bbox) {
    auto [w, h] = base->getSize();

    // Find which axis to use for zoom level change to preserve aspect ratio
    f64 bbox_aspect_ratio = bbox.w / bbox.h;
    f64 screen_aspect_ratio = w / h;
    set_zoom_scaling(bbox_aspect_ratio > screen_aspect_ratio ? bbox.w / w : bbox.h / h);

    // Move bounding box center and rebuild
    set_center(exl::rect_center(bbox));
    rebuild_bounds();
}

void gui::lyt::Viewport::set_center(exl::vec2d pt) {
    exl::vec2d center = exl::rect_center(_bounds);
    pt -= center;
    shift(pt.x, pt.y);
}

void gui::lyt::Viewport::shift(f64 x, f64 y) {
    _bounds.x += x;
    _bounds.y += y;
}

void gui::lyt::Viewport::shift(exl::vec2d offset) { shift(offset.x, offset.y); }
f64 gui::lyt::Viewport::zoom_scaling() const { return _zoom_levels[_zoom]; }

void gui::lyt::Viewport::set_zoom_scaling(f64 sc) {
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
        f64 diff_upper = *it - sc;
        f64 diff_lower = sc - *std::prev(it);
        if (diff_upper < diff_lower) {
            _zoom = idx;
        } else _zoom = --idx;
    }

    // Update bounds
    rebuild_bounds();
}

void gui::lyt::Viewport::set_zoom(i32 z) {
    _zoom = std::clamp<i32>(z, 0, _zoom_levels.size() - 1);
    rebuild_bounds();
}

void gui::lyt::Viewport::zoom_in(i32 z) { set_zoom(_zoom + z); }

void gui::lyt::Viewport::zoom_into(i32 z, exl::vec2f pt) {
    exl::vec2d offset = to_map(pt);
    zoom_in(z);
    offset -= to_map(pt);
    shift(offset.x, offset.y);
}

void gui::lyt::Viewport::rebuild_bounds() {
    auto [w, h] = base->getInnerSize();
    exl::vec2d offset = { w / 2, h / 2 };
    exl::vec2d center = exl::rect_center(_bounds);
    offset *= zoom_scaling();
    _bounds = exl::rect_construct(center + offset, center - offset);
}

bool gui::lyt::Viewport::has_cursor() const {
    const tgui::BackendGui& gui = *base->getParentGui();
    tgui::Vector2f cursor = gui.mapPixelToCoords(gui.getLastMousePosition());
    tgui::Widget::Ptr below_cursor = gui.getWidgetAtPos(cursor, true);
    if (below_cursor == nullptr) { return false; }
    bool on_label = below_cursor->getParent() == base.get();
    return on_label || below_cursor == base;
}
