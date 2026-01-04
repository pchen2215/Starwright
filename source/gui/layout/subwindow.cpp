#include "subwindow.h"

gui::lyt::Subwindow::Subwindow(const std::string& title, tgui::Vector2f size,
                               tgui::Vector2f pos, gfx::rgba bg_color):
    _pos(pos.x - 5, pos.y - 5), _h(0), _color(bg_color) {
    base = tgui::ChildWindow::create(title);
    base->setClientSize(size);

    // Default settings
    base->setKeepInParent(false);
    base->setPositionLocked(false);
    base->setResizable(false);
    base->setTitleButtons(tgui::ChildWindow::TitleButton::Close |
                          tgui::ChildWindow::TitleButton::Minimize);

    // Callbacks
    base->setCloseBehavior(tgui::ChildWindow::CloseBehavior::None);
    base->onMinimize(&Subwindow::toggle_collapse, this);
    base->onPositionChange(&Subwindow::set_pos, this);
    base->onEscapeKeyPress(&tgui::ChildWindow::close, base);
}

void gui::lyt::Subwindow::set_pos(tgui::Vector2f pos) {
    auto [x, y] = base->getParent()->getInnerSize();
    _pos = { pos.x / x, pos.y / y };
}

void gui::lyt::Subwindow::toggle_collapse() {
    gfx::rgba color = _color;

    // Collapse
    if (_h == 0) {
        _h = base->getClientSize().y;
        base->setClientSize({ base->getClientSize().x, 0 });
        color.a /= 4;
    // Uncollapse
    } else {
        base->setClientSize({ base->getClientSize().x, _h });
        _h = 0;
    }

    // Update title bar color
    base->getRenderer()->setTitleBarColor(color);
}

gui::lyt::SubwindowManager::~SubwindowManager() {
    for (Subwindow* sw: _windows) if (sw != nullptr) {
        _base->remove(sw->base);
        delete sw;
    }
}

void gui::lyt::SubwindowManager::initialize(tgui::Container::Ptr base) {
    _base = base;
    _base->onSizeChange(&SubwindowManager::reposition_windows, this);
}

uint32 gui::lyt::SubwindowManager::add(Subwindow* sw) {
    uint32 id = 0;

    // Find available index
    while (id < _windows.size()) {
        if (_windows[id] == nullptr) {
            break;
        } else id++;
    }

    // Insert subwindow
    if (id == _windows.size()) {
        id = _windows.size();
        _windows.push_back(sw);
    } else _windows[id] = sw;

    // Add to GUI
    _base->add(sw->base);
    sw->base->setPosition(sw->_pos);

    // Bind callbacks
    sw->base->onClose(&SubwindowManager::remove, this, id);

    // Return
    return id;
}

gui::lyt::Subwindow* gui::lyt::SubwindowManager::get(uint32 id) {
    return id < _windows.size() ? _windows[id] : nullptr;
}

const gui::lyt::Subwindow* gui::lyt::SubwindowManager::get(uint32 id) const {
    return id < _windows.size() ? _windows[id] : nullptr;
}

void gui::lyt::SubwindowManager::remove(uint32 id) {
    Subwindow* sw = get(id);
    if (sw != nullptr) {
        _base->remove(sw->base);
        _windows[id] = nullptr;
        delete sw;
    }
}

void gui::lyt::SubwindowManager::reposition_windows() {
    for (Subwindow* sw: _windows) if (sw != nullptr) {
        auto [x, y] = _base->getInnerSize();
        sw->base->setPosition({ sw->_pos.x * x, sw->_pos.y * y });
    }
}
