#include "robot.h"
#include "factory.h"
#include "cell.h"
#include <algorithm>

Cell::Cell(int set_passability){
    if (set_passability < 0){
        passability = 0;
    } else{
        passability = std::min(set_passability, 9);
    }
    robot_in_cell = nullptr;
    factory_in_cell = nullptr;
    is_visible = 0;
    is_explored = 0;
}

int Cell::cell_state() const{ //-2 - factory, -1 - robot here, 0 - unavailable, 1+ - passsability
    int state = passability;
    if (robot_in_cell != nullptr){
        state = -1;
    } else if (factory_in_cell != nullptr){
        state = -2;
    }
    return state; 
}

Robot* Cell::get_robot() const{
    return robot_in_cell;
}

void Cell::set_robot(Robot* robot){
    if (passability != 0 && factory_in_cell == nullptr){
        robot_in_cell = robot;
    }
}

unsigned int Cell::get_visible() const{
    return is_visible;
}

unsigned int Cell::get_explored() const{
    return is_explored;
}

void Cell::change_visible(unsigned int visible){
    is_visible = visible;
    if (visible && (passability == 0 || factory_in_cell != nullptr)){
        is_explored = 1;
    }
}

Factory* Cell::get_factory() const{
    return factory_in_cell;
}

void Cell::set_factory(Factory* factory){
    if (robot_in_cell == nullptr && factory_in_cell == nullptr){
        factory_in_cell = factory;
        if (factory != nullptr){
            passability = 0;
        }
    }
}

unsigned int Cell::return_status_points(Status_num status_num) const{
    switch (status_num){
    case Status_num::SLOW:
        return 1;
    case Status_num::OVERLOAD:
        return 1;
    case Status_num::BURNING:
        return 4;
    case Status_num::SHIELD:
        return 15;
    case Status_num::INVENTORY_ITEM:
        return 1;
    default:
        return 0;
    }
}

unsigned int Cell::add_status(Status_num status_num){
    if (passability == 0 || factory_in_cell || statuses.size() >= 2){
        return 0;
    }
    for (int i = 0; i < statuses.size(); i++){
        if (statuses[i] == status_num){
            return 0;
        }
    }
    statuses.push_back(status_num);
    return 1;
}

std::vector<Status_num> Cell::get_nums_statuses() const{
    return statuses;
}

void Cell::use_status(Robot& robot){
    for (Status_num status : statuses){
        robot.add_status(status, return_status_points(status));
    }
    if (!statuses.empty()){
        statuses.erase(statuses.begin() + (std::rand() % statuses.size()));
    }
}

int Cell::get_passability() const{
    return passability;
}