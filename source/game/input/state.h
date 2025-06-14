#ifndef __INPUT_STATE_H
#define __INPUT_STATE_H

#include "cursor.h"
#include "keyboard.h"

namespace input {

    struct state {
        Cursor cursor;
        Keyboard keyboard;
    };

}

#endif
