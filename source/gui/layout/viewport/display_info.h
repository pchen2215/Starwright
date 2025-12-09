#ifndef __GUI_DISPLAY_INFO_H
#define __GUI_DISPLAY_INFO_H

// Higher-level headers
#include "common/math/vec2.h"
#include "utils/types/id.h"

namespace gui {

    /// <summary>
    /// gui::display_info contains all data required by
    /// the GUI viewport to display an object with a
    /// functional hyperlink label.
    /// </summary>
    struct display_info {
        id_t id = ID_NULL;
        float size = 0;
        std::string label; // REVISIT: possibly use std::string_view here instead
        vec2 pos;
    };

}

#endif
