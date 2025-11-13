//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_GAMECONTROLLER_H
#define INC_3_GAMECONTROLLER_H

#include "../level_controller/LevelController.h"
#include "RoundController.h"

class GameController {
private:
    LevelController& level_controller;
    std::unique_ptr<RoundController> round;
    size_t current_team = 0;
public:
    explicit GameController(LevelController& level_controller);

    void start_next_round(); // new round controller ptr with new team index and level_controller.time
    void end_round(); // ig validation of round end

    bool is_game_over();
    [[nodiscard]] size_t get_current_team() const;
    // ?
};


#endif //INC_3_GAMECONTROLLER_H