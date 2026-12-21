#include "burning.h"
#include "robot.h"
#include <algorithm>

Burning::Burning(Robot& set_robot_owner, unsigned int set_turn_count): robot_owner(set_robot_owner){
    turn_count = std::min(set_turn_count, (unsigned int)1000);
}

Status_num Burning::get_num_status() const{
    return Status_num::BURNING;
}

unsigned int Burning::get_active_value() const{
    return turn_count;
}

void Burning::add_value(unsigned int points){
    turn_count = (unsigned int)std::min(turn_count + points, (unsigned int)1000);
}

void Burning::decrease_value(unsigned int points){
    turn_count = (unsigned int)std::max(0, (int)turn_count - (int)points);
}

void Burning::turn(){
    if (turn_count > 0){
        robot_owner.take_damage(10);
        decrease_value(1);
    }
}