//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_ITEMDESCRIPTORBUILDER_H
#define INC_3_ITEMDESCRIPTORBUILDER_H

#include "ItemDescriptor.h"

template <typename DerivedDesc, typename DerivedBuilder>
class ItemDescriptorBuilder {
protected:
    DerivedDesc desc;
public:
    DerivedBuilder& set_weight(size_t weight);

    DerivedDesc build() const;

};
#endif //INC_3_ITEMDESCRIPTORBUILDER_H