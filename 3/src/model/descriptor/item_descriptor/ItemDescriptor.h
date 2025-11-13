//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_ITEMDESCRIPTOR_H
#define INC_3_ITEMDESCRIPTOR_H

#include "../BaseDescriptor.h"
#include "../../../controller/factories/FactoryTypes.h"

class ItemDescriptor : public BaseDescriptor {
public:
    size_t weight;

    [[nodiscard]] virtual ItemType get_type() const = 0;
};


#endif //INC_3_ITEMDESCRIPTOR_H