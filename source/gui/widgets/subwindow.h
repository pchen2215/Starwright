#ifndef __GUI_SUBWINDOW_H
#define __GUI_SUBWINDOW_H

// =======================================================================================

#include "custom.h"
#include "mmc.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui { class window_manager; }
namespace gui::theme { class data; }

namespace gui::widget {

// =======================================================================================
// subwindow CLASS DEFINITION
// =======================================================================================

    class subwindow: public custom<tgui::Panel> {
    private: // ==================================================================
        // PRIVATE MEMBERS

        friend class window_manager;

        // Constants
        static constexpr f32 DEFAULT_WIDTH = 400;
        static constexpr f32 DEFAULT_HEIGHT = 500;
        
        // Private default constructor
        subwindow():
            _w(DEFAULT_WIDTH), _h(DEFAULT_HEIGHT), _collapsed(false) { }

    public: // ===================================================================
        // PUBLIC MEMBERS

        // Constants
        static constexpr f32 TITLE_BAR_HEIGHT = 20;
        static constexpr f32 TITLE_BAR_BUTTONS_WIDTH = 2 * mmc::BUTTON_WIDTH;

        // =======================================================================
        // CONSTRUCTION AND INITIALIZATION

        /// <summary>
        /// Creates a new subwindow.
        /// </summary>
        /// <returns>A shared_ptr to the new subwindow.</returns>
        static subwindow* create() {
            return new subwindow;
        }

        // Delete copy constructor
        subwindow(const subwindow&) = delete;

        // Delete move constructor
        subwindow(subwindow&&) = delete;

        /// <summary>
        /// Initializes the subwindow.
        /// </summary>
        /// <param name="th">The theme.</param>
        void init(const theme::data& th);
        
        // =======================================================================
        // WIDGET OPERATIONS

        /// <summary>
        /// Sets the content of the subwindow. The subwindow will automatically
        /// manage the sizing of the content.
        /// </summary>
        /// <param name="c">The content.</param>
        void set_content(tgui::Widget::Ptr c) {
            _content = c;
            _content->setAutoLayout(tgui::AutoLayout::Fill);
            _base->add(_content);
        }

        /// <summary>
        /// Sets the collapse state of the subwindow.
        /// </summary>
        /// <param name="c">true to collapse the subwindow, else false.</param>
        void set_collapse(const bool c) {
            _base->removeAllWidgets();
            if (c) {
                _title_bar->setAutoLayout(tgui::AutoLayout::Fill);
                _base->setSize(_w, TITLE_BAR_HEIGHT);
            } else {
                _title_bar->setAutoLayout(tgui::AutoLayout::Top);
                _base->setSize(_w, _h);
                _base->add(_content);
            }
            _base->add(_title_bar);
            _collapsed = c;
        }

        // =======================================================================
        // MODIFIERS

        /// <summary>
        /// Sets the title of the subwindow.
        /// </summary>
        /// <param name="title">The title.</param>
        void set_title(const std::string& title) {
            _title->setText(title);
        }

        // =======================================================================
        // ACCESSORS

        /// <summary>
        /// Returns the title of the subwindow.
        /// </summary>
        /// <returns>The title.</returns>
        std::string title() const {
            return std::string(_title->getText());
        }

        // =======================================================================
        // CALLBACKS

        /// <summary>
        /// Manually triggers callbacks for the close button.
        /// </summary>
        void trigger_close() {
            _mmc.trigger_close();
        }

        /// <summary>
        /// Sets the callback for the close button.
        /// </summary>
        /// <param name="f">The function.</param>
        template <typename Func>
        void on_close(const Func& f) {
            _mmc.on_close(f);
        }

        // =======================================================================
        // ASSIGNMENT OPERATORS

        // Delete copy assignment operator
        subwindow& operator=(const subwindow&) = delete;

        // Delete move assignment operator
        subwindow& operator=(subwindow&&) = delete;

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // Widgets
        tgui::Group::Ptr _title_bar;
        tgui::Label::Ptr _title;
        tgui::Widget::Ptr _content;
        widget::mmc _mmc;

        // Data
        f32 _w;
        f32 _h;
        bool _collapsed;

    };

}

// =======================================================================================
#endif
