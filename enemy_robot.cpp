#include "enemy_robot.h"
#include "robot_groups.h"
#include <cstdlib>

Enemy_Robot::Enemy_Robot(Point point, Field& field, unsigned int start_rank, Ability_num ability_num): Robot(100, 20, 100, 100, Robot_Groups::ENEMY, 5, point) {
    if (ability_num == Ability_num::RANDOM){
        if (std::rand() % 2 == 0){
            add_ability(Ability_num::HEAL, field);
        } else{
            add_ability(Ability_num::TELEPORTATION, field);
        }
    } else{
        add_ability(ability_num, field);
    }

    for (int i = 1; i < start_rank; i++){
        up_rank();
    }
};