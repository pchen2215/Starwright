#ifndef __GUI_WIDGET_LABELED_H
#define __GUI_WIDGET_LABELED_H

// =======================================================================================

#include "custom.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::widget {

// =======================================================================================
// labeled CLASS DEFINITION
// =======================================================================================

    template <typename T>
    class labeled: public custom<tgui::Group> {
    public: // ===================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the labeled widget.
        /// </summary>
        void init() {
            _base = tgui::Group::create();

            // Create label
            _label = tgui::Label::create();
            _label->setAutoLayout(tgui::AutoLayout::Fill);
            _base->add(_label);

            // Create widget
            _widget = T::create();
            _widget->setAutoLayout(tgui::AutoLayout::Right);
            _base->add(_widget);
        }

        // =======================================================================
        // WIDGET OPERATIONS

        /// <summary>
        /// Returns the underlying widget.
        /// </summary>
        /// <returns>The widget.</returns>
        T::Ptr get_widget() {
            return _widget;
        }

        // =======================================================================
        // MODIFIERS

        /// <summary>
        /// Sets the text of the label.
        /// </summary>
        /// <param name="st">The text.</param>
        void set_text(const std::string& st) {
            _label->setText(st);
        }

        // =======================================================================
        // MODIFIERS

        /// <summary>
        /// Returns the text of the label.
        /// </summary>
        /// <param name="st">The text.</param>
        std::string text() const {
            return std::string(_label->getText());
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        tgui::Label::Ptr _label;
        T::Ptr _widget;

    };

}

// =======================================================================================
#endif
