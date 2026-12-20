#include "slow.h"
#include <algorithm>

Slow::Slow(unsigned int set_turn_count){
    turn_count = std::min(set_turn_count, (unsigned int)1000);
}

Status_num Slow::get_num_status() const{
    return Status_num::SLOW;
}

unsigned int Slow::get_active_value() const{
    return turn_count;
}

void Slow::add_value(unsigned int points){
    turn_count = std::min(turn_count + points, (unsigned int)1000);
}

void Slow::decrease_value(unsigned int points){
    turn_count = (unsigned int)std::max(0, (int)turn_count - (int)points);
}

void Slow::turn(){
    decrease_value(1);
}