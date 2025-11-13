//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_CHARACTERCONTROLLER_H
#define INC_3_CHARACTERCONTROLLER_H

#include "../../model/level/Map.h"

class CharacterController {
protected:
    Map& map;

public:
    explicit CharacterController(Map& map);
    virtual ~CharacterController();

    virtual void move(Character& c, int dx, int dy);
    virtual void onTurn(Character& c);
};


#endif //INC_3_CHARACTERCONTROLLER_H