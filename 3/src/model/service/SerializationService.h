//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_SERIALIZATIONSERVICE_H
#define INC_3_SERIALIZATIONSERVICE_H

#include "../repository/level/Level.h"

class SerializationService {
private:
    Level& level;

public:
    explicit SerializationService(Level& level);

    bool save_game();

    bool load_game(std::string filename);

    bool load_entity(std::string filename);

    bool load_map(std::string filename);

    bool save_entity(std::string filename);

    bool save_map(std::string filename);

};

#endif //INC_3_SERIALIZATIONSERVICE_H