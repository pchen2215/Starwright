#ifndef __GUI_WIDGET_BASE_H
#define __GUI_WIDGET_BASE_H

// ===============================================================================

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::widget {

// ===============================================================================
// base CLASS DEFINITION
// ===============================================================================

    template <typename T>
    class base {
    public: // ===================================================================
        // DESTRUCTOR

        // Virtual destructor
        virtual ~base() { }

        // =======================================================================
        // ACCESS OPERATORS

        // Arrow operator
        T* operator->() const {
            return _base.get();
        }

        // =======================================================================
        // TYPE CAST OPERATORS

        // tgui::Widget::Ptr cast operator
        operator tgui::Widget::Ptr() const {
            return _base;
        }

        // T::Ptr cast operator
        operator T::Ptr() const {
            return _base;
        }

    protected: // ================================================================
        // UNDERLYING WIDGET

        T::Ptr _base;

    };

}

// ===============================================================================
#endif
