//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_CHARACTERBUILDER_H
#define INC_3_CHARACTERBUILDER_H
#include <string>

template <typename DerivedDesc, typename DerivedBuilder>
class CharacterDescriptorBuilder {
protected:
    DerivedDesc desc;
public:
    DerivedBuilder& set_name(const std::string& name);

    DerivedBuilder& set_health(double health);

    DerivedBuilder& set_max_health(double health);

    DerivedBuilder& set_max_time(size_t time);

    DerivedBuilder& set_time(size_t time);

    DerivedBuilder& set_time_per_step(size_t time);

    DerivedBuilder& set_view_radius(size_t radius);

    DerivedDesc build() const;

};

#endif //INC_3_CHARACTERBUILDER_H