#include "heal.h"
#include "robot.h"
#include "game_field.h"
#include <algorithm>

const unsigned int NEED_ENERGY_HEAL = 70;

Heal::Heal(Robot& set_robot_owner): robot_owner(set_robot_owner){
    points = 25;
}

Ability_num Heal::get_num_ability() const{
    return Ability_num::HEAL;
}

unsigned int Heal::get_energy_need() const{
    return NEED_ENERGY_HEAL;
}

unsigned int Heal::get_target_need() const{
    return 0;
}

void Heal::set_target(Point point){}

unsigned int Heal::get_distance() const{
    return 0;
}

unsigned int Heal::use(){
    unsigned int health_need = robot_owner.get_max_health() - robot_owner.get_health();
    robot_owner.take_heal(points);
    if (points > health_need){
        robot_owner.add_status(Status_num::SHIELD, points - health_need);
    }
    return 1;
}

void Heal::upgrade(){
    points = std::min((points + 10), (unsigned int)1000);
}

unsigned int Heal::get_value() const{
    return points;
}