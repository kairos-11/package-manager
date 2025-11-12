//
// Created by kairos on 11/12/25.
//

#ifndef INC_3_BASEDESCRIPTOR_H
#define INC_3_BASEDESCRIPTOR_H
#include <string>


class BaseDescriptor {
public:
    std::string name;
    virtual ~BaseDescriptor() = default;
};


#endif //INC_3_BASEDESCRIPTOR_H