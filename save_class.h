#ifndef SAVE_CLASS_H
#define SAVE_CLASS_H
#include "game_field.h"
#include "entity_manager.h"
#include "player_robot.h"
#include "robot_groups.h"
#include <string>
#include "structures_for_saving.h"
#include "save_load_level_modes.h"
#include <istream>
#include <ostream>

class Save_Class {
    unsigned int write_robot_in_file(std::ostream& file, Robot& robot) const;
    unsigned int read_robot_from_file(std::istream& file, Robot_Data& robot_data) const;
    unsigned int read_main_game_data(std::istream& file, Main_Game_Data& main_game_data) const;
    unsigned int read_save_by_number(std::string path, unsigned int save_number, Main_Game_Data& main_game_data) const;


    unsigned int check_robot_save(Robot_Data& robot_data, Robot_Groups group) const;
    unsigned int check_main_game_data(Main_Game_Data& main_game_data, Save_Load_Level_Modes mode, unsigned int levels_count) const;


    unsigned int load_robot_state(Robot& robot, Robot_Data& robot_data, Field& field, Main_Game_Data& main_game_data, Player_Robot* player) const;
    unsigned int load_all_game_state(Main_Game_Data& main_game_data, Field& field, Entity_Manager& entity_manager, Player_Robot& player) const;

public:
    unsigned int get_save_count(std::string path, unsigned int& save_count) const;
    unsigned int get_save_info(std::string path, unsigned int save_number, Save_Load_Level_Modes& game_mode, unsigned int& levels_count) const;
    unsigned int save_game(std::string path, Field& field, Player_Robot& player, unsigned int level_number, Save_Load_Level_Modes game_mode, unsigned int levels_count, unsigned int& saved_number);
    unsigned int load_game(std::string path, unsigned int save_number, Field& field, Entity_Manager& entity_manager, Player_Robot& player, Save_Load_Level_Modes game_mode, unsigned int levels_count, unsigned int& loaded_level);
};

#endif
