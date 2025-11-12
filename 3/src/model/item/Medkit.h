//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_AIDKIT_H
#define INC_3_AIDKIT_H

#include "Item.h"
#include "../descriptor/item_descriptor/medkit_descriptor/MedkitDescriptor.h"

class Medkit final : public Item {
public:
    Medkit(MedkitDescriptor* descriptor, std::pair<size_t, size_t> pos);

    [[nodiscard]] double get_health() const;
    [[nodiscard]] size_t get_time_per_use() const;
    [[nodiscard]] size_t get_weight() const;


    Medkit& set_health(double health);
    Medkit& set_time_per_use(size_t time);


    void use(Agent& user) override;
};


#endif //INC_3_AIDKIT_H