#include "widgets.h"

tgui::ChildWindow::Ptr gui::wdgt::create_subwindow(const std::string& title) {
    auto pt = tgui::ChildWindow::create(title);
    pt->setKeepInParent(true);
    pt->setResizable(true);
    pt->setPositionLocked(false);
    return pt;
}

tgui::Label::Ptr gui::wdgt::create_hyperlink(const std::string& text) {
    // TEMP find a way to access GUI theme properties instead of hardcoding
    static constexpr const tgui::Color TEXT_COLOR_HOVER = { 255, 205, 105, 255 }; // property: text heavy
    static constexpr const tgui::Color TEXT_COLOR_DOWN_HOVER = { 205, 155, 55, 255 }; // property: text superheavy
    // TEMP

    auto pt = tgui::Label::create(text);
    auto r = pt->getRenderer();
    r->setTextColor(TEXT_COLOR_HOVER);
    
    // Bind callbacks
    pt->onMouseEnter(&tgui::LabelRenderer::setTextStyle, r, tgui::TextStyle::Underlined);
    pt->onMouseLeave(&tgui::LabelRenderer::setTextStyle, r, tgui::TextStyle::Regular);
    pt->onMousePress(&tgui::LabelRenderer::setTextColor, r, TEXT_COLOR_DOWN_HOVER);
    pt->onMouseRelease(&tgui::LabelRenderer::setTextColor, r, TEXT_COLOR_HOVER);

    // Return
    return pt;
}
