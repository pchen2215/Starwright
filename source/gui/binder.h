#ifndef __GUI_BINDER_H
#define __GUI_BINDER_H

class Game; // Forward declaration

namespace gui {

    class Layout; // Forward declaration

    class binder {
    public:
        /// <summary>
        /// Binds all callbacks for static GUI widgets.
        /// </summary>
        /// <param name="game">The game.</param>
        /// <param name="gui">The GUI.</param>
        static void bind(Game& game, Layout& gui);
    };

}

#endif
