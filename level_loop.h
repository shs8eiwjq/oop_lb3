#ifndef LEVEL_LOOP_H
#define LEVEL_LOOP_H
#include "game_field.h"
#include "entity_manager.h"
#include "player_robot.h"
#include "level_process.h"
#include "levels_exit.h"
#include "commands.h"

class Level_Loop{
    Field& field;
    Entity_Manager& entity_manager;
    Player_Robot& player;
    unsigned int level_number;

public:
    Level_Loop(Field& set_field, Entity_Manager& set_entity_manager, Player_Robot& set_player, unsigned int set_level_number);

    void do_command(Commands command, int argument_index, Point target);
    Level_process get_level_process_status() const;
    unsigned int can_rank_up() const;
    unsigned int choice_rank_up(unsigned int choice);
    Field& get_field();
    Player_Robot& get_player();
    unsigned int get_level_number() const;
    void set_level_number(unsigned int new_level_number);
};
#endif