//
// Created by kairos on 11/13/25.
//

#ifndef INC_3_FILECONTROLLER_H
#define INC_3_FILECONTROLLER_H

#include "../model/level/Level.h"

class FileController {
public:
    FileController();

    bool save_level(const Level& level, const std::string& filename) const;

    Level load_level(const std::string& filename) const;

    bool save_game(const Level& level, size_t current_team, const std::string& filename) const; // можно сохранить после завершения тика

    std::pair<Level, size_t> load_game(const std::string& filename) const;
};


#endif //INC_3_FILECONTROLLER_H