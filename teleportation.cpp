#include "teleportation.h"
#include "robot.h"
#include "game_field.h"
#include <cstdlib>

Teleportation::Teleportation(Robot& set_robot_owner, Field& set_field): robot_owner(set_robot_owner), field(set_field){
    target_point = robot_owner.get_coordinates();
    energy_need = 50;
}

Ability_num Teleportation::get_num_ability() const{
    return Ability_num::TELEPORTATION;
}

unsigned int Teleportation::get_energy_need() const{
    return energy_need;
}

unsigned int Teleportation::get_target_need() const{
    return 1;
}

void Teleportation::set_target(Point point){
    target_point = point;
}

unsigned int Teleportation::get_distance() const{
    return 5;
}

unsigned int Teleportation::use(){
    Point center = robot_owner.get_coordinates();

    if (!field.is_cell_inside(target_point) || std::abs(center.x - target_point.x) > 5 || std::abs(center.y - target_point.y) > 5 || field.get_cell(target_point).cell_state() <= 0){
        return 0;
    }

    field.remove_robot(&robot_owner);
    field.place_robot(&robot_owner, target_point);

    return 1;
}

void Teleportation::upgrade(){
    energy_need = std::max(energy_need - 5, (unsigned int)10);
}

unsigned int Teleportation::get_value() const{}