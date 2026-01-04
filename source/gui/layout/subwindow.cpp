#include "subwindow.h"

gui::lyt::Subwindow::Subwindow(const std::string& title, tgui::Vector2f size,
                               tgui::Vector2f pos):
    _pos(pos.x - 5, pos.y - 5), _size(size), _collapse(false) {
    base = tgui::ChildWindow::create(title);
    base->setSize(_size);

    // Default settings
    base->setKeepInParent(true);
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

void gui::lyt::Subwindow::set_pos(tgui::Vector2f pos) { _pos = pos; }

void gui::lyt::Subwindow::toggle_collapse() {
    if (_collapse) {
        base->setClientSize(_size);
    } else base->setClientSize({ base->getClientSize().x, 0 });
    _collapse = !_collapse;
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
        sw->base->setPosition(sw->_pos);
    }
}
