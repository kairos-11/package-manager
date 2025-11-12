//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_ITEM_H
#define INC_3_ITEM_H

#include "../descriptor/item_descriptor/ItemDescriptor.h"
#include "../character/Agent.h"

class Item {
protected:
    ItemDescriptor* descriptor;
    std::pair<size_t, size_t> pos;
public:
    Item(ItemDescriptor* descriptor, std::pair<size_t, size_t> pos);

    virtual ~Item();

    virtual void use(Agent& user) = 0;

    Item& set_name(std::string name);
    Item& set_weight(size_t weight);

    //?
};


#endif //INC_3_ITEM_H