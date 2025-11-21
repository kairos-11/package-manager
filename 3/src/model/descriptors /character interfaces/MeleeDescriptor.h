//
// Created by kairos on 11/20/25.
//

#ifndef INC_3_MELEEDESCRIPTOR_H
#define INC_3_MELEEDESCRIPTOR_H


class MeleeDescriptor{
public:
    virtual ~MeleeDescriptor() = default;

    virtual double get_damage() const = 0;
    virtual double get_accuracy() const = 0;
};

#endif //INC_3_MELEEDESCRIPTOR_H