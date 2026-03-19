#include "tabpanels.h"
#include "gui/utility.h"

// =======================================================================================

void gui::widget::tabpanels::select_tab(const tab new_tab, const tab old_tab) {
    if (new_tab == old_tab) { return; }

    // Replace selected tab
    _selected = new_tab;
    if (old_tab.first != nullptr) {
        assert(old_tab.second != nullptr);
        util::set_bottom_border(old_tab.first->getRenderer(), 1);
        old_tab.second->setVisible(false);
    }
    if (new_tab.first != nullptr) {
        assert(new_tab.second != nullptr);
        util::set_bottom_border(new_tab.first->getRenderer(), 0);
        new_tab.second->setVisible(true);
    }
}

// =======================================================================================

void gui::widget::tabpanels::reapply_borders() {
    const u32 size = _tabs.size();
    for (u32 i = 0; i < _tabs.size(); i++) {
        tab t = weak_to_strong(_tabs[i]);

        // Handle first tab
        if (i == 0) {
            util::set_left_border(t.first->getRenderer(), _left_border);
        }

        // Handle other tabs
        if (i != size - 1) {
            util::set_right_border(t.first->getRenderer(), 1);
        } else if (_tab_width == AUTO_WIDTH) {
            assert(i == size - 1);
            util::set_right_border(t.first->getRenderer(), _right_border);
        }
    }
}

// =======================================================================================
