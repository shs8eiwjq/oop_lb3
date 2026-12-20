#include "overload.h"

Overload::Overload(){
    is_active = 1;
}

Status_num Overload::get_num_status() const{
    return Status_num::OVERLOAD;
}

unsigned int Overload::get_active_value() const{
    return is_active;
}

void Overload::add_value(unsigned int points){
    is_active = 1;
}

void Overload::decrease_value(unsigned int points){
    if (points > 0){
        is_active = 0;
    }
}

void Overload::turn(){}