#ifndef __GUI_WIDGET_CUSTOM_H
#define __GUI_WIDGET_CUSTOM_H

// ===============================================================================

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::widget {

// ===============================================================================
// custom CLASS DEFINITION
// ===============================================================================

    template <typename T>
    class custom {
    public: // ===================================================================
        // DESTRUCTOR

        // Virtual destructor
        virtual ~custom() = default;

        // =======================================================================
        // MODIFIERS

        /// <summary>
        /// Sets the size of the widget.
        /// </summary>
        /// <param name="size">The size.</param>
        void set_size(const tgui::Layout2d& size) {
            _base->setSize(size);
        }

        /// <summary>
        /// Sets the size of the widget.
        /// </summary>
        /// <param name="w">The width.</param>
        /// <param name="h">The height.</param>
        void set_size(const tgui::Layout& w, const tgui::Layout& h) {
            _base->setSize(w, h);
        }

        /// <summary>
        /// Sets the position of the widget in its parent.
        /// </summary>
        /// <param name="pos">The position.</param>
        void set_position(const tgui::Layout2d& pos) {
            _base->setPosition(pos);
        }

        /// <summary>
        /// Sets the position of the widget in its parent.
        /// </summary>
        /// <param name="x">The x-position.</param>
        /// <param name="y">The y-position.</param>
        void set_position(const tgui::Layout& x, const tgui::Layout& y) {
            _base->setPosition(x, y);
        }

        // =======================================================================
        // ACCESSORS

        /// <summary>
        /// Returns the size of the widget.
        /// </summary>
        /// <returns>The size of the widget.</returns>
        tgui::Vector2f size() const {
            return _base->getSize();
        }

        /// <summary>
        /// Returns the position of the widget in its parent.
        /// </summary>
        /// <returns>The position.</returns>
        tgui::Vector2f position() const {
            return _base->getPosition();
        }

        /// <summary>
        /// Returns the absolute position of the widget in the GUI.
        /// </summary>
        /// <returns>The position.</returns>
        tgui::Vector2f absolute_position() const {
            return _base->getAbsolutePosition();
        }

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
