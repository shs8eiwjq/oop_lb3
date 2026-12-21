#ifndef VISUAL_STANDARD_H
#define VISUAL_STANDARD_H

#include <string>
#include <map>
#include "visualization_modes.h"

class Visual_Standard{
public:
    std::pair<char, std::string> get_enemy_visual(Visualization_modes mode);
    std::pair<char, std::string> get_ally_visual(Visualization_modes mode);
    std::pair<char, std::string> get_player_visual(Visualization_modes mode);
    std::pair<char, std::string> get_factory_visual(Visualization_modes mode);
    std::pair<char, std::string> get_unavaible_cell_visual(Visualization_modes mode);
    std::string get_highlighting_color(Visualization_modes mode);
};

#endif
