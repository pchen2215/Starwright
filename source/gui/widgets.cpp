#include "widgets.h"
#include "gfx/gfx.h"

tgui::ChildWindow::Ptr gui::wdgt::create_subwindow(const std::string& title) {
    auto pt = tgui::ChildWindow::create(title);
    pt->setKeepInParent(true);
    pt->setResizable(true);
    pt->setPositionLocked(false);
    return pt;
}

tgui::Label::Ptr gui::wdgt::create_hyperlink(const std::string& text, gfx::rgba c1, gfx::rgba c2) {
    auto pt = tgui::Label::create(text);
    auto r = pt->getRenderer();
    r->setTextColor(c1);
    
    // Bind callbacks
    pt->onMouseEnter(&tgui::LabelRenderer::setTextStyle, r, tgui::TextStyle::Underlined);
    pt->onMouseEnter(&gfx::set_cursor, SDL_SYSTEM_CURSOR_POINTER);
    pt->onMouseLeave(&tgui::LabelRenderer::setTextStyle, r, tgui::TextStyle::Regular);
    pt->onMouseLeave(&gfx::set_cursor, SDL_SYSTEM_CURSOR_DEFAULT);
    pt->onMouseLeave(&tgui::LabelRenderer::setTextColor, r, c1);
    pt->onMousePress(&tgui::LabelRenderer::setTextColor, r, c2);
    pt->onMouseRelease(&tgui::LabelRenderer::setTextColor, r, c1);

    // Return
    return pt;
}
