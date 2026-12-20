#include "long_shot.h"
#include "robot.h"
#include "game_field.h"
#include <cstdlib>

const unsigned int NEED_ENERGY_LONG_SHOT = 45;

Long_Shot::Long_Shot(Robot& set_robot_owner, Field& set_field): robot_owner(set_robot_owner), field(set_field){
    target_point = robot_owner.get_coordinates();
    add_damage = 0;
}

Ability_num Long_Shot::get_num_ability() const{
    return Ability_num::LONG_SHOT;
}

unsigned int Long_Shot::get_energy_need() const{
    return NEED_ENERGY_LONG_SHOT;
}

unsigned int Long_Shot::get_target_need() const{
    return 1;
}

void Long_Shot::set_target(Point point){
    target_point = point;
}

unsigned int Long_Shot::get_distance() const{
    return 3;
}

unsigned int Long_Shot::use(){
    Point center = robot_owner.get_coordinates();

    if (!field.is_cell_inside(target_point) || std::abs(center.x - target_point.x) > 3 || std::abs(center.y - target_point.y) > 3){
        return 0;
    }
    Robot* target_robot = field.get_cell(target_point).get_robot();

    if (target_robot == nullptr || target_robot == &robot_owner){
        return 0;
    }
    target_robot->take_damage(robot_owner.get_attack() + add_damage);
    if (robot_owner.is_different_teams(*target_robot)){
        robot_owner.change_xp(10);
    }
    if (target_robot->get_is_dead()){
        field.remove_robot(target_robot);
    }else{
        target_robot->add_status(Status_num::BURNING, 2);
    }

    return 1;
}

void Long_Shot::upgrade(){
    add_damage = std::min(add_damage + 5, (unsigned int)1000);
}

unsigned int Long_Shot::get_value() const{
    return add_damage;
}