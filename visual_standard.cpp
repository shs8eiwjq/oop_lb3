#include "visual_standard.h"

#define SQUARE char(254)
#define RED "\033[31m" //enemy
#define GREEN "\033[32m" //teammate
#define YELLOW "\033[33m" //factory
#define BLUE "\033[34m" //player
#define RESET "\033[0m"
#define HIGHLIGHTING_COLOR "\033[35m"

std::pair<char, std::string> Visual_Standard::get_enemy_visual(Visualization_modes mode){
    if (mode == Visualization_modes::ENEMIES_HIGHLIGHTING){
        return std::make_pair(SQUARE, HIGHLIGHTING_COLOR);
    }
    return std::make_pair(SQUARE, RED);
}

std::pair<char, std::string> Visual_Standard::get_ally_visual(Visualization_modes mode){
    return std::make_pair(SQUARE, GREEN);
}

std::pair<char, std::string> Visual_Standard::get_player_visual(Visualization_modes mode){
    return std::make_pair(SQUARE, BLUE);
}

std::pair<char, std::string> Visual_Standard::get_factory_visual(Visualization_modes mode){
    return std::make_pair(SQUARE, YELLOW);
}

std::pair<char, std::string> Visual_Standard::get_unavaible_cell_visual(Visualization_modes mode){
    if (mode == Visualization_modes::UNAVAILBE_CELLS_HIGHLIGHTING){
        return std::make_pair(SQUARE, HIGHLIGHTING_COLOR);
    }
    return std::make_pair(SQUARE, RESET);
}

std::string Visual_Standard::get_highlighting_color(Visualization_modes mode){
    if (mode == Visualization_modes::STATUS_CELLS_HIGHLIGHTING){
        return HIGHLIGHTING_COLOR;
    }
    return RESET;
}
