#ifndef VISUAL_FILE_H
#define VISUAL_FILE_H

#include <string>
#include <istream>
#include <map>
#include "visualization_modes.h"

class Visual_File{
    std::map<std::string, std::pair<char, std::string>> visual_information;
    std::string highlighting_color;

    void set_default();

public:
    Visual_File();
    unsigned int load_from_file(std::string path);

    std::pair<char, std::string> get_enemy_visual(Visualization_modes mode);
    std::pair<char, std::string> get_ally_visual(Visualization_modes mode);
    std::pair<char, std::string> get_player_visual(Visualization_modes mode);
    std::pair<char, std::string> get_factory_visual(Visualization_modes mode);
    std::pair<char, std::string> get_unavaible_cell_visual(Visualization_modes mode);
    std::string get_highlighting_color(Visualization_modes mode);
};

#endif