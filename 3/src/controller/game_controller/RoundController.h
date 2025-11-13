//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_ROUNDCONTROLLER_H
#define INC_3_ROUNDCONTROLLER_H

#include <cstddef>

class RoundController {
private:
    size_t active_team;
    size_t time_left;
public:
    RoundController(size_t team, size_t round_time);

    bool is_over();

    bool is_action_valid(); // validation check for command. action command from app ig

    void execute_action(); // executing valid action, LevelController::tick()

    [[nodiscard]] size_t get_active_team() const;
    [[nodiscard]] size_t get_time_left() const;
};


#endif //INC_3_ROUNDCONTROLLER_H