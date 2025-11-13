//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_ITEMCONTROLLER_H
#define INC_3_ITEMCONTROLLER_H

#include "../../model/level/Map.h"

class ItemController {
public:
    ItemController();
    virtual ~ItemController();

    virtual void use(Item& item, Character& character) = 0;
};


#endif //INC_3_ITEMCONTROLLER_H