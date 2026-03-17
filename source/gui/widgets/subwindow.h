#ifndef __GUI_SUBWINDOW_H
#define __GUI_SUBWINDOW_H

// =======================================================================================

#include "base.h"
#include "window_buttons.h"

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

    class subwindow: public base<tgui::Panel> {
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

        static constexpr f32 TITLE_BAR_HEIGHT = 20;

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
        /// <param name="title">The title of the subwindow.</param>
        void init(const theme::data& th, const std::string& title);
        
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
        /// Sets the size of the subwindow.
        /// </summary>
        /// <param name="width">The width.</param>
        /// <param name="height">The height.</param>
        void set_size(const tgui::Layout& width, const tgui::Layout& height) {
            _w = width.getValue();
            _h = width.getValue();
            _base->setSize(_w, _h);
        }

        /// <summary>
        /// Sets the size of the subwindow.
        /// </summary>
        /// <param name="size">The size.</param>
        void set_size(const tgui::Layout2d& size) {
            set_size(size.x, size.y);
        }

        // =======================================================================
        // OBSERVERS

        /// <summary>
        /// Returns the size of the subwindow.
        /// </summary>
        /// <returns>The size of the subwindow.</returns>
        tgui::Vector2f size() const {
            return _base->getSize();
        }

        // =======================================================================
        // CALLBACKS

        /// <summary>
        /// Manually triggers callbacks for the close button.
        /// </summary>
        void trigger_close() {
            _buttons.trigger_close();
        }

        /// <summary>
        /// Sets the callback for the close button.
        /// </summary>
        /// <param name="f">The function.</param>
        template <typename Func>
        void on_close(const Func& f) {
            _buttons.on_close(f);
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
        widget::window_buttons _buttons;

        // Data
        f32 _w;
        f32 _h; // non-zero value indicates collapsed state
        bool _collapsed;

    };

}

// =======================================================================================
#endif
