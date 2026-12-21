#include "visual_file.h"
#include <fstream>

#define SQUARE char(254)
#define RED "\033[31m" //enemy
#define GREEN "\033[32m" //teammate
#define YELLOW "\033[33m" //factory
#define BLUE "\033[34m" //player
#define RESET "\033[0m"
#define HIGHLIGHTING_COLOR "\033[35m"

void Visual_File::set_default(){
    visual_information.clear();
    visual_information["ENEMY"] = std::make_pair(SQUARE, RED);
    visual_information["ALLY"] = std::make_pair(SQUARE, GREEN);
    visual_information["PLAYER"] = std::make_pair(SQUARE, BLUE);
    visual_information["FACTORY"] = std::make_pair(SQUARE, YELLOW);
    visual_information["UNAVAILABLE_CELL"] = std::make_pair(SQUARE, RESET);
    highlighting_color = HIGHLIGHTING_COLOR;
}

Visual_File::Visual_File(){
    set_default();
    load_from_file("visual_file.txt");
}

unsigned int Visual_File::load_from_file(std::string path){
    std::ifstream file(path);
    if (!file){
        set_default();
        return 0;
    }

    std::map<std::string, std::pair<char, std::string>> temp_visual_information;
    std::string temp_highlighting_color;
    unsigned int has_highlighting_color = 0;

    std::string word_now;
    while (file >> word_now){
        std::string symbol;
        if (word_now != "HIGHLIGHTING_COLOR"){
            if (word_now != "ENEMY" && word_now != "ALLY" && word_now != "PLAYER" && word_now != "FACTORY" && word_now != "UNAVAILABLE_CELL"){
                set_default();
                return 0;
            }
            if (!(file >> symbol) || symbol.size() != 1 || temp_visual_information.count(word_now) > 0){
                set_default();
                return 0;
            }
        } else if (has_highlighting_color){
            set_default();
            return 0;
        }

        std::string rgb[3];
        int values[3];
        if (!(file >> rgb[0] >> rgb[1] >> rgb[2])){
            set_default();
            return 0;
        }
        for (unsigned int i = 0; i < 3; i++){
            if (rgb[i].empty() || rgb[i].size() > 3){
                set_default();
                return 0;
            }
            for (unsigned int j = 0; j < rgb[i].size(); j++){
                if (rgb[i][j] < '0' || rgb[i][j] > '9'){
                    set_default();
                    return 0;
                }
            }
            values[i] = std::stoi(rgb[i]);
            if (values[i] < 0 || values[i] > 255){
                set_default();
                return 0;
            }
        }

        std::string color = "\033[38;2;" + std::to_string(values[0]) + ";" + std::to_string(values[1]) + ";" + std::to_string(values[2]) + "m";
        if (word_now == "HIGHLIGHTING_COLOR"){
            temp_highlighting_color = color;
            has_highlighting_color = 1;
        } else {
            temp_visual_information[word_now] = std::make_pair(symbol[0], color);
        }
    }

    if (temp_visual_information.size() != 5 || !has_highlighting_color){
        set_default();
        return 0;
    }

    visual_information = temp_visual_information;
    highlighting_color = temp_highlighting_color;
    return 1;
}

std::pair<char, std::string> Visual_File::get_enemy_visual(Visualization_modes mode){
    if (mode == Visualization_modes::ENEMIES_HIGHLIGHTING){
        return std::make_pair(visual_information["ENEMY"].first, highlighting_color);
    }
    return visual_information["ENEMY"];
}

std::pair<char, std::string> Visual_File::get_ally_visual(Visualization_modes mode){
    return visual_information["ALLY"];
}

std::pair<char, std::string> Visual_File::get_player_visual(Visualization_modes mode){
    return visual_information["PLAYER"];
}

std::pair<char, std::string> Visual_File::get_factory_visual(Visualization_modes mode){
    return visual_information["FACTORY"];
}

std::pair<char, std::string> Visual_File::get_unavaible_cell_visual(Visualization_modes mode){
    if (mode == Visualization_modes::UNAVAILBE_CELLS_HIGHLIGHTING){
        return std::make_pair(visual_information["UNAVAILABLE_CELL"].first, highlighting_color);
    }
    return visual_information["UNAVAILABLE_CELL"];
}

std::string Visual_File::get_highlighting_color(Visualization_modes mode){
    if (mode == Visualization_modes::STATUS_CELLS_HIGHLIGHTING){
        return highlighting_color;
    }
    return RESET;
}