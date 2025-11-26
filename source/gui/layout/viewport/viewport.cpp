#include "viewport.h"
#include "gui/widgets.h"
#include <format>

// TEMP maybe there should be a better way to define constants
constexpr const double MIN_ZOOM = 0.000005;
constexpr const double MAX_ZOOM = 10 * units::LY_TO_AU;
// TEMP

gui::lyt::Viewport::Viewport(): _zoom(1), _locked(ID_NULL) { }

void gui::lyt::Viewport::create(theme th) {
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
}

void gui::lyt::Viewport::display(gfx::renderer r) {
    assert(get_display_info && get_position);
    if (locked()) { set_center(get_position(_locked)); }

    // Constrain renderer to screen area of viewport
    vec2 area = r.constrain(base);
    r.set_color(_theme.base_2);
    gfx::render_fill_rect(r, 0, 0, area.x, area.y);

    // Prepare to render viewport
    r.set_color(_theme.text);
    _active_labels.clear();
    std::vector<display_info>& to_display = get_display_info(_bounds, _zoom);

    // Display objects
    for (const display_info& info: to_display) {
        vec2 pos = to_screen(info.pos);
        bool cull_max = to_display.size() > 1000;

        // Handle label
        if (info.label != "" && !cull_max) {
            tgui::Label::Ptr label;
            _active_labels.insert(info.id);

            // Create label if it doesn't exist
            auto it = _labels.find(info.id);
            if (it == _labels.end()) {
                label = wdgt::create_hyperlink(_theme, info.label);
                label->setOrigin(0.5, 0);
                label->onClick(&Viewport::lock_on, this, info.id); // TEMP still need to decide what interacting w/ map label actually does
                base->add(label);
                _labels.emplace(info.id, label);
            } else label = it->second;

            // Update label position
            label->setPosition(pos.x, pos.y + 2);
        }

        // Render object
        if (cull_max) {
            gfx::render_fill_rect(r, pos.x, pos.y, 1, 1);
        } else gfx::render_fill_circle(r, pos, 1.25);
    }

    // Remove unused labels
    auto it = _labels.begin();
    while (it != _labels.end()) {
        if (!_active_labels.contains(it->first)) {
            base->remove(it->second);
            it = _labels.erase(it);
        } else it++;
    }

    // Update map scale labels
    double scale_px = base->getSize().x / 5;
    double scale_au = scale_px * _zoom;
    double scale_ly = units::AU_TO_LY * scale_au;
    std::string scale_label_AU = std::format("{:.{}f}", scale_au, 3) + " AU";
    std::string scale_label_LY = std::format("{:.{}f}", scale_ly, 3) + " LY";
    scale_label_top->setText(scale_label_AU);
    scale_label_bot->setText(scale_label_LY);

    // Draw map scale
    r.set_color(_theme.text);
    gfx::render_fill_rect(r, 6, base->getSize().y - 21, scale_px, 1); // TODO: try not to have magic numbers here

    // Restore renderer to full screen area
    r.unconstrain();
}

vec2 gui::lyt::Viewport::to_map(vec2 pt) const {
    vec2 offset = pt * _zoom;
    offset.y *= -1;
    return _bounds.get_corner(AABB::TL) + offset;
}

vec2 gui::lyt::Viewport::to_screen(vec2 pt) const {
    pt -= _bounds.get_corner(AABB::TL);
    pt /= _zoom;
    pt.y *= -1;
    return pt;
}

bool gui::lyt::Viewport::locked() const { return _locked != ID_NULL; }
void gui::lyt::Viewport::lock_on(id_t id) { _locked = id; }
void gui::lyt::Viewport::lock_off() { _locked = ID_NULL; }
AABB gui::lyt::Viewport::bounds() const { return _bounds; }

void gui::lyt::Viewport::set_bounds(AABB bbox) {
    lock_off();
    auto [w, h] = base->getSize();

    // Find which axis to use for zoom level change to preserve aspect ratio
    double bbox_aspect_ratio = bbox.width() / bbox.height();
    double screen_aspect_ratio = w / h;
    _zoom = bbox_aspect_ratio > screen_aspect_ratio
            ? bbox.width() / w : bbox.height() / h;

    // Move bounding box center and rebuild
    set_center(bbox.center());
    rebuild_bounds();
}

void gui::lyt::Viewport::set_center(vec2 pt) { _bounds.shift(pt - _bounds.center()); }

void gui::lyt::Viewport::shift(double x, double y) {
    lock_off();
    _bounds.shift(x, y);
}

void gui::lyt::Viewport::shift(vec2 offset) { shift(offset.x, offset.y); }
double gui::lyt::Viewport::zoom() const { return _zoom; }

void gui::lyt::Viewport::set_zoom(double zoom) {
    _zoom = std::clamp(zoom, MIN_ZOOM, MAX_ZOOM);
    rebuild_bounds();
}

void gui::lyt::Viewport::zoom_in(double z) { set_zoom(_zoom + _zoom * z); }

void gui::lyt::Viewport::zoom_into(double z, vec2 pt) {
    lock_off();
    vec2 offset = to_map(pt);
    zoom_in(z);
    offset -= to_map(pt);
    _bounds.shift(offset);
}

void gui::lyt::Viewport::rebuild_bounds() {
    auto [w, h] = base->getSize();
    vec2 offset = { w / 2, h / 2 };
    offset *= _zoom;
    _bounds = AABB(_bounds.center() + offset, _bounds.center() - offset);
}
