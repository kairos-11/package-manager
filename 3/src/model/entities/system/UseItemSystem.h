//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_USEITEMSYSTEM_H
#define INC_3_USEITEMSYSTEM_H
#include "../../repository/level/Level.h"

class UseItemSystem {
public:
    bool update(Level& level); // returns if usage successful. ex: use Medkit but health is full. need to check mark
};

#endif //INC_3_USEITEMSYSTEM_H