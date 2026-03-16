#ifndef __GUI_UPDATABLE_H
#define __GUI_UPDATABLE_H

// =======================================================================================

class game;
namespace sim { class view; }

namespace gui {

// =======================================================================================
// updatable CLASS DEFINITION
// =======================================================================================

    class updatable {
    public: // ==================================================================
        // PUBLIC VIRTUAL FUNCTIONS

        // Virtual destructor
        virtual ~updatable() { }

        /// <summary>
        /// Updates the widget to the current game and simulation state.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="v">The data view of the simulation.</param>
        virtual void update(const game& g, const sim::view& v) = 0;

    };

}

// =======================================================================================
#endif
