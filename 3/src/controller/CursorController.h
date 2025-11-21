//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_CURSORCONTROLLER_H
#define INC_3_CURSORCONTROLLER_H

#include "../model/repository/level/Level.h"

class CursorController {
public:
    void handle_key(Level& level, char key); // cursor direction, if enter -> choose entity


};

#endif //INC_3_CURSORCONTROLLER_H