#ifndef __GUI_WIDGETS_H
#define __GUI_WIDGETS_H

namespace gui::scoped {

// ================================================================================================

    struct window {

        window() = delete;
        ~window();

        // Begins the window with automatic sizing
        window(const std::string& title, bool* open, const mat::vec2f pos);

        // Begins the window with set sizing
        window(const std::string& title, bool* open, const mat::vec2f pos, const mat::vec2f dim);

    };

// ================================================================================================

}

#endif
