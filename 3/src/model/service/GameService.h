//
// Created by kairos on 11/21/25.
//

#ifndef INC_3_GAMESERVICE_H
#define INC_3_GAMESERVICE_H

#include "RoundService.h"

class GameService {
public:
    enum class GameMode {
        Normal,
        Targeting,
        Inventory,
        Menu
    };

private:
    Level& level;
    std::unique_ptr<RoundService> round;
    size_t current_team = 0;


    GameMode current_mode = GameMode::Normal;
public:
    explicit GameService(Level& level);

    void update();

    void start_next_round(); // new round controller ptr with new team index and level_controller.time
    void end_round(); // ig validation of round end

    bool is_game_over();
    [[nodiscard]] size_t get_current_team() const;
    // ?

    bool pause();

    bool menu();

};

#endif //INC_3_GAMESERVICE_H