#include "generator_fixed_level.h"
#include <fstream>
#include <sstream>
#include "game_field.h"
#include "point.h"
#include "entity_manager.h"
#include "player_robot.h"

unsigned int Generator_Fixed_Levels::read_level(std::string& level_description, unsigned int level_number) const{
    std::ifstream file(path_to_file);
    if (!file.is_open()){
        return 0;
    }

    unsigned int levels_read = 0;
    std::string word;
    unsigned int in_level = 0;
    while (file >> word){
        if (word == "new_level" && in_level == 0){
            in_level = 1;
            levels_read++;

        } else if (word == "end_level"){
            in_level = 0;
            if (levels_read == level_number){
                return 1;
            }

        } else if (in_level == 1){
            if (levels_read == level_number){
                level_description += word + " ";
            }
            
        } else {
            return 0;
        }
    }
    return 0;
}

unsigned int Generator_Fixed_Levels::build_level(std::string level_description, Field& field, Entity_Manager& entity_manager, Player_Robot& player) const{
    std::stringstream string_stream(level_description);
    std::string word;

    unsigned int field_height, field_width;
    if (!(string_stream >> word >> field_height >> field_width) || word != "field_size"){
        return 0;
    }

    field = Field(field_height, field_width);

    if (!(string_stream >> word) || word != "field_cells"){
        return 0;
    }

    for (int i = 0; i < field_height; i++){
        if (!(string_stream >> word) || word.size() != field_width){
            return 0;
        }
        for (int j = 0; j < field_width; j++){
            if (word[j] >= '0' && word[j] <= '9'){
                field.get_cell(Point(i, j)) = Cell(word[j] - '0');
            } else{
                return 0;
            }
        }
    }

    while (string_stream >> word){
        int x, y;
        if (!(string_stream >> x >> y)){
            return 0;
        }
        Point point(x, y);
        unsigned int number1 = 0, number2 = 0;
        unsigned int is_correct_placed = 0;

        if (word == "player_robot"){
            is_correct_placed = field.place_robot(&player, point);
        } else if (word == "ally_robot"){
            is_correct_placed = entity_manager.create_teammate(point, field);
        } else if (word == "enemy_robot"){
            if (!(string_stream >> number1)){
                return 0;
            }
            is_correct_placed = entity_manager.create_enemy(point, number1, field);
        } else if (word == "factory"){
            if (!(string_stream >> number1 >> number2)){
                return 0;
            }
            is_correct_placed = entity_manager.create_factory(point, number1, number2, field);
        } else if (word == "cell_status"){
            if (!(string_stream >> number1) || number1 >= 5){
                return 0;
            }
            is_correct_placed = field.is_cell_inside(point) && field.get_cell(point).add_status(Status_num(number1));
        } else {
            return 0;
        }

        if (!is_correct_placed){
            return 0;
        }
    }
    return 1;
}

Generator_Fixed_Levels::Generator_Fixed_Levels(std::string set_path_to_file){
    path_to_file = set_path_to_file;
}

unsigned int Generator_Fixed_Levels::generate_level(unsigned int level_number, Field& field, Entity_Manager& entity_manager, Player_Robot& player){
    std::string level_description;
    if (!read_level(level_description, level_number)){
        return 0;
    }
    if (!build_level(level_description, field, entity_manager, player)){
        return 0;
    }
    return 1;
}