#include "viewport.h"
#include "gui/widgets.h"
#include "inspector/inspector.h"
#include <format>

// TEMP
#include "statedata/kepler_orbit.h"
// TEMP

// The pixel length of the map scale
#define SCALE_PX (base->getSize().x * 0.2)

// Constants
constexpr float ENTITY_MIN_SIZE = 3;
constexpr float ENTITY_OUTLINE = 1.15;
constexpr float TRAJECTORY_OUTLINE = 1.25;

gui::lyt::Viewport::Viewport(): _locked(ID_NULL), _zoom(0) { }

void gui::lyt::Viewport::create(const theme& th) {
    _theme = th;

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
    constexpr double MIN_ZOOM = units::km_to_au(100000.0) / 1920;
    constexpr double MAX_ZOOM = units::ly_to_au(10000.0) / 1920;
    _zoom_levels.push_back(MIN_ZOOM);
    while (_zoom_levels.back() < MAX_ZOOM) {
        _zoom_levels.push_back(_zoom_levels.back() * 1.1);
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
    _to_display.clear(); {
        // Slightly expand bounds for smooth edge cutoff
        double x_padding = _bounds.w / 10;
        double y_padding = _bounds.h / 10;
        vec2 padded_tl = _bounds.get_corner(rect::TL) + vec2(-x_padding, y_padding);
        vec2 padded_br = _bounds.get_corner(rect::BR) + vec2(x_padding, -y_padding);

        // Query for objects to display
        for (id_t id: ins.query_map(rect(padded_tl, padded_br))) {
            float size = ins.query_object_size(id) / zoom_scaling();
            size = std::max(size, ENTITY_MIN_SIZE);
            std::string label = ins.query_object_name(id);
            vec2 pos = to_screen(ins.query_position(id));
            _to_display.emplace_back(id, size, std::move(label), pos);
        }

        // TEMP currently the culling mechanism treats objects of a like type exactly the same
        // ideally, culling should be determined per-object based on its estimated distance to neighboring objects
            
        // for orbital bodies they should be culled if the semi-major axis of orbit is lesser than the
        // zoom level times some constant multiple

        // Filter moons from display info if zoomed out enough
        constexpr double CULL_LEVEL_EX_MOONS = units::km_to_au(3000000.0);
        constexpr double CULL_LEVEL_EX_MOON_LABELS = CULL_LEVEL_EX_MOONS / 2;
        if (zoom_scaling() > CULL_LEVEL_EX_MOONS) {
            size_t i = 0;
            while (i < _to_display.size()) {
                id_t id = _to_display[i].id;
                if (ins.query_object_type(id) == obj_type::MOON) {
                    _to_display[i] = _to_display.back();
                    _to_display.pop_back();
                } else i++;
            }
        } else if (zoom_scaling() > CULL_LEVEL_EX_MOON_LABELS) {
            for (dpkg& pkg: _to_display) {
                if (ins.query_object_type(pkg.id) == obj_type::MOON) {
                    pkg.label = "";
                }
            }
        }

        // Filter planets from display info if zoomed out enough
        constexpr double CULL_LEVEL_EX_PLANETS = 15;
        constexpr double CULL_LEVEL_EX_PLANET_LABELS = CULL_LEVEL_EX_PLANETS / 2;
        if (zoom_scaling() > CULL_LEVEL_EX_PLANETS) {
            size_t i = 0;
            while (i < _to_display.size()) {
                id_t id = _to_display[i].id;
                if (ins.query_object_type(id) == obj_type::PLANET) {
                    _to_display[i] = _to_display.back();
                    _to_display.pop_back();
                } else i++;
            }
        } else if (zoom_scaling() > CULL_LEVEL_EX_PLANET_LABELS) {
            for (dpkg& pkg: _to_display) {
                if (ins.query_object_type(pkg.id) == obj_type::PLANET) {
                    pkg.label = "";
                }
            }
        }
    }

    // Update labels for displayed objects
    _active_labels.clear();
    for (const dpkg& pkg: _to_display) {
        bool cull_max = _to_display.size() > 1000;

        // Handle label
        if (pkg.label != "" && !cull_max) {
            tgui::Label::Ptr label;
            _active_labels.insert(pkg.id);

            // Create label if it doesn't exist
            auto it = _labels.find(pkg.id);
            if (it == _labels.end()) {
                label = wdgt::create_hyperlink(pkg.label, _theme.viewport_entity_neutral, _theme.text_superheavy); // TODO: label color should be chosen dynamically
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
    r.set_color(_theme.viewport_background);
    gfx::render_fill_rect(r, 0, 0, area.x, area.y);

    // Render orbital trajectories
    r.set_color(_theme.viewport_trajectory_1);
    for (int i = 0; i < 26; i++) {
        ellipse e = sd::PRESET_KEPLER_ORBITS[i].path();
        e.center = to_screen(e.center);
        e.semi_major /= zoom_scaling();
        e.semi_minor /= zoom_scaling();
        gfx::render_ellipse(r, e, TRAJECTORY_OUTLINE);
    }

    // Display objects
    for (const dpkg& pkg: _to_display) {
        // Render entity
        r.set_color(_theme.viewport_entity_neutral); // TODO: the color of the entity should be picked dynamically
        gfx::render_fill_circle(r, pkg.pos, pkg.size);
        r.set_color(_theme.viewport_entity_outline);
        gfx::render_circle(r, pkg.pos, pkg.size, ENTITY_OUTLINE);
    }

    // Draw map scale
    r.set_color(_theme.text);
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
    auto [w, h] = base->getSize();
    vec2 offset = { w / 2, h / 2 };
    vec2 center = _bounds.get_center();
    offset *= zoom_scaling();
    _bounds = rect(center + offset, center - offset);
}
