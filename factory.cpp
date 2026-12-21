#include "factory.h"
#include "robot.h"
#include "game_field.h"
#include "enemy_robot.h"
#include "cell.h"
#include "entity_manager.h"
#include <algorithm>

Factory::Factory(Point point, unsigned int base_period, unsigned int rank){
    point_left_up = point;
    period = std::max(1, (int)base_period);
    moves_until_create = period;
    robots_rank = std::max(1, (int)rank);
}

void Factory::reduction_moves(Field& field, Entity_Manager& manager){
    if (moves_until_create == 1){
        moves_until_create = period;
        create_robot(field, manager);
    } else{
        moves_until_create--;
    }
}

void Factory::create_robot(Field& field, Entity_Manager& manager){
    for (int i = -1; i <= 2; i++){
        for (int j = -1; j <= 2; j++){
            int x = point_left_up.x + i;
            int y = point_left_up.y + j;
            Point point_now = Point(x, y);
            if (field.is_cell_inside(point_now)){
                Cell& cell_now = field.get_cell(point_now);
                if (cell_now.cell_state() >= 1){
                    Enemy_Robot* new_robot = new Enemy_Robot(point_now, field, robots_rank);
                    field.place_robot(new_robot, point_now);
                    manager.add_enemy(new_robot);
                    return;
                }
            }
        }
    }
}

unsigned int Factory::get_period() const{
    return period;
}

unsigned int Factory::get_moves_until_create() const{
    return moves_until_create;
}

unsigned int Factory::get_robots_rank() const{
    return robots_rank;
}