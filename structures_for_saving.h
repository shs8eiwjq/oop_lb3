#ifndef STRUCTURES_FOR_SAVING_H
#define STRUCTURES_FOR_SAVING_H
#include <vector>
#include "point.h"
#include "ability_num.h"
#include "status_num.h"
#include "item_num.h"
#include "robot_groups.h"
#include "save_load_level_modes.h"

struct Ability_Data {
    Ability_num ability_num;
    unsigned int upgrade_count;
};

struct Status_Data {
    Status_num status_num;
    unsigned int value;
};

struct Robot_Data {
    Robot_Groups group;
    unsigned int health;
    unsigned int max_health;
    unsigned int attack;
    unsigned int energy;
    unsigned int max_energy;
    unsigned int xp;
    unsigned int xp_for_upgrade;
    unsigned int rank;
    unsigned int speed;
    unsigned int max_speed;
    Point point;
    std::vector<Ability_Data> abilities;
    std::vector<Status_Data> statuses;
};

struct Cell_Data {
    int passability;
    unsigned int visible;
    unsigned int explored;
    std::vector<Status_num> statuses;
};

struct Factory_Data {
    Point point;
    unsigned int period;
    unsigned int moves_until_create;
    unsigned int rank;
};

struct Main_Game_Data {
    Save_Load_Level_Modes game_mode;
    unsigned int levels_count;
    unsigned int level_number;
    unsigned int height;
    unsigned int width;
    std::vector<Cell_Data> cells;
    Robot_Data player;
    unsigned int player_upgrades;
    unsigned int player_bonus_attack_turns;
    std::vector<Item_num> player_items;
    std::vector<Robot_Data> enemies;
    std::vector<Robot_Data> teammates;
    std::vector<Factory_Data> factories;
};

#endif