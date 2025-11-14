#include "viewport.h"
#include <format>

// TEMP i think this is not DPI aware
constexpr const double MIN_ZOOM = 0.000005;
constexpr const double MAX_ZOOM = 10 * units::LY_TO_AU;
#define SCALE_COLOR 255, 255, 255, 255
// TEMP

gui::lyt::Viewport::Viewport(): _zoom(1) { }

void gui::lyt::Viewport::create() {
    // Create base panel
    base = tgui::Panel::create(); {
        base->setAutoLayout(tgui::AutoLayout::Fill);
        auto renderer = base->getRenderer();
        renderer->setBorders(1);
        renderer->setBackgroundColor(tgui::Color::Transparent);
        base->onSizeChange(&Viewport::rebuild_bounds, this);
    }

    // Create top scale label
    scale_label_top = tgui::Label::create(); {
        base->add(scale_label_top);
        scale_label_top->setTextSize(12);
        scale_label_top->setPosition(4, 3);
        auto renderer = scale_label_top->getRenderer();
        renderer->setTextColor({ SCALE_COLOR });
    }

    // Create bottom scale label
    scale_label_bot = tgui::Label::create(); {
        base->add(scale_label_bot);
        scale_label_bot->setTextSize(12);
        scale_label_bot->setPosition(4, 18);
        auto renderer = scale_label_bot->getRenderer();
        renderer->setTextColor({ SCALE_COLOR });
    }
}

void gui::lyt::Viewport::display(gfx::renderer r) {
    // Constrain renderer to screen area of viewport
    vec2 area = r.constrain(base);
    r.set_color(15, 15, 15, 255); // TODO: try not to have magic numbers here
    gfx::render_rect(r, 0, 0, area.x, area.y);

    // TODO: somehow retrieve things to draw from the simulation
    // TODO: draw the things to draw
    // TODO: draw stuff that results from use input (highlight things the cursor is hovering over for example...)

    // Update map scale labels
    double scale_px = base->getSize().x / 5;
    double scale_au = scale_px * _zoom;
    double scale_ly = units::AU_TO_LY * scale_au;
    std::string scale_label_AU = std::format("{:.{}f}", scale_au, 3) + " AU";
    std::string scale_label_LY = std::format("{:.{}f}", scale_ly, 3) + " LY";
    scale_label_top->setText(scale_label_AU);
    scale_label_bot->setText(scale_label_LY);

    // Draw map scale
    r.set_color(SCALE_COLOR);
    gfx::render_rect(r, 5, 18, scale_px, 1); // TODO: try not to have magic numbers here

    // Restore renderer to full screen area
    r.unconstrain();
}

vec2 gui::lyt::Viewport::to_map(vec2 pt) const {
    vec2 offset = pt * _zoom;
    offset.y *= -1;
    return _bounds.get_corner(AABB::quadrant::TL) + offset;
}

vec2 gui::lyt::Viewport::to_screen(vec2 pt) const {
    pt -= _bounds.get_corner(AABB::quadrant::TL);
    pt /= _zoom;
    pt.y *= -1;
    return pt;
}

const AABB& gui::lyt::Viewport::bounds() const { return _bounds; }

void gui::lyt::Viewport::set_bounds(const AABB& bbox) {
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
void gui::lyt::Viewport::shift(double x, double y) { _bounds.shift(x, y); }
void gui::lyt::Viewport::shift(vec2 offset) { _bounds.shift(offset); }
double gui::lyt::Viewport::zoom() const { return _zoom; }

void gui::lyt::Viewport::set_zoom(double zoom) {
    _zoom = std::clamp(zoom, MIN_ZOOM, MAX_ZOOM);
    rebuild_bounds();
}

void gui::lyt::Viewport::zoom_in(double z) { set_zoom(_zoom + _zoom * z); }

void gui::lyt::Viewport::zoom_into(double z, vec2 pt) {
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
