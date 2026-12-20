#include "kick_around.h"
#include "robot.h"
#include "game_field.h"
#include <algorithm>

const unsigned int NEED_ENERGY_KICK_AROUND = 40;

Kick_Around::Kick_Around(Robot& set_robot_owner, Field& set_field): robot_owner(set_robot_owner), field(set_field){
    radius = 1;
}

Ability_num Kick_Around::get_num_ability() const{
    return Ability_num::KICK_AROUND;
}

unsigned int Kick_Around::get_energy_need() const{
    return NEED_ENERGY_KICK_AROUND;
}

unsigned int Kick_Around::get_target_need() const{
    return 0;
}

void Kick_Around::set_target(Point point){}

unsigned int Kick_Around::get_distance() const{
    return radius;
}

unsigned int Kick_Around::use(){
    Point center = robot_owner.get_coordinates();

    for (int i = -(int)radius; i <= (int)radius; i++){
        for (int j = -(int)radius; j <= (int)radius; j++){
            if (i == 0 && j == 0){
                continue;
            }
            Point point_now = Point(center.x + i, center.y + j);
            if (field.is_cell_inside(point_now)){
                Robot* robot_in_cell = field.get_cell(point_now).get_robot();
                
                if (robot_in_cell != nullptr){
                    robot_in_cell->take_damage(robot_owner.get_attack());
                    if (robot_owner.is_different_teams(*robot_in_cell)){
                        robot_owner.change_xp(10);
                    }
                    if (robot_in_cell->get_is_dead()){
                        field.remove_robot(robot_in_cell);
                    }else{
                        robot_in_cell->add_status(Status_num::OVERLOAD, 1);
                    }
                }
            }
        }
    }
    return 1;
}

void Kick_Around::upgrade(){
    radius = std::min((radius + 1), (unsigned int)3);
}

unsigned int Kick_Around::get_value() const{};