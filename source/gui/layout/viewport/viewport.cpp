#include "viewport.h"
#include "gui/widgets.h"
#include <format>

gui::lyt::Viewport::Viewport(): _locked(ID_NULL), _zoom(0) { }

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

    // Create zoom levels
    constexpr double MIN_ZOOM = units::km_to_au(100000.0) / 1920;
    constexpr double MAX_ZOOM = units::ly_to_au(10000.0) / 1920;
    _zoom_levels.push_back(MIN_ZOOM);
    while (_zoom_levels.back() < MAX_ZOOM) {
        _zoom_levels.push_back(_zoom_levels.back() * 1.1);
    }
}

void gui::lyt::Viewport::display(gfx::renderer r) {
    assert(get_display_info && get_position);
    assert(r.good());
    if (locked()) { set_center(get_position(_locked)); }

    // Constrain renderer to screen area of viewport
    vec2 area = r.constrain(base);
    r.set_color(_theme.base_2);
    gfx::render_fill_rect(r, 0, 0, area.x, area.y);

    // Prepare to render viewport
    r.set_color(_theme.text);
    _active_labels.clear();
    auto& to_display = get_display_info(_bounds, zoom_scaling());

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
                label = wdgt::create_hyperlink(info.label, _theme.text_heavy, _theme.text_superheavy);
                label->setOrigin(0.5, 0);
                label->onClick(&Viewport::lock_on, this, info.id); // TEMP still need to decide what interacting w/ map label actually does
                base->add(label);
                _labels.emplace(info.id, label);
            } else label = it->second;

            // Update label position
            label->setPosition(pos.x, pos.y + info.size + 1);
        }

        // Render object
        if (info.size == 1.0) {
            gfx::render_fill_rect(r, pos.x - 1, pos.y - 1, 2, 2);
        } else gfx::render_fill_circle(r, pos, info.size);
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
    double scale_au = scale_px * zoom_scaling();
    double scale_ly = units::au_to_ly(scale_au);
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
