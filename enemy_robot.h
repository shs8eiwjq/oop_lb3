#ifndef ENEMY_ROBOT_H
#define ENEMY_ROBOT_H
#include "robot.h"

class Enemy_Robot : public Robot{
public:
    Enemy_Robot(Point point, Field& field, unsigned int start_rank, Ability_num ability_num=Ability_num::RANDOM);
};
#endif