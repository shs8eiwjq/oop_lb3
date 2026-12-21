#include "shield.h"
#include <algorithm>

Shield::Shield(unsigned int set_points_shield){
    points_shield = std::min(set_points_shield, (unsigned int)10000);
}

Status_num Shield::get_num_status() const{
    return Status_num::SHIELD;
}

unsigned int Shield::get_active_value() const{
    return points_shield;
}

void Shield::add_value(unsigned int points){
    points_shield = std::min(points_shield + points, (unsigned int)10000);
}

void Shield::decrease_value(unsigned int points){
    points_shield = (unsigned int)std::max(0, (int)points_shield - (int)points);
}

void Shield::turn(){}