#ifndef __GUI_BINDER_H
#define __GUI_BINDER_H

// Forward declarations
namespace gui { class Layout; }
class game;

namespace gui {

    /// <summary>
    /// gui::binder is a class wrapper around the bind() function
    /// which provides it with friend access to the Game and
    /// gui::Layout classes.
    /// </summary>
    class binder {
    public:
        binder() = delete;

        /// <summary>
        /// Binds all callbacks for static GUI widgets.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="gui">The GUI.</param>
        static void bind(game& g, Layout& gui);
    };

}

#endif
