//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_ROUNDSERVICE_H
#define INC_3_ROUNDSERVICE_H

#include "../repository/level/Level.h"

class RoundService {
private:
    size_t active_team;
    size_t time_left;
    Level& level;
public:
    RoundService(size_t team, size_t round_time, Level& level);

    bool is_over();


    [[nodiscard]] size_t get_active_team() const;
    [[nodiscard]] size_t get_time_left() const;
};

#endif //INC_3_ROUNDSERVICE_H