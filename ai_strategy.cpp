#include "ai_strategy.h"
#include "robot.h"
#include "game_field.h"
#include <vector>
#include "point.h"
#include <cstdlib>

std::vector<Point> Ai_Strategy::find_cells_for_teleport(Point center, Field& field, unsigned int radius){
    std::vector<Point> cells;
    for (int i = -(int)radius; i <= (int)radius; i++){
        for (int j = -(int)radius; j <= (int)radius; j++){
            Point point_now = Point(center.x + i, center.y + j);
            if (field.is_cell_inside(point_now) && field.get_cell(point_now).cell_state() > 0){
                cells.push_back(point_now);
            }
        }
    }
    
    return cells;
}

Point Ai_Strategy::find_base_move(Robot& robot, Field& field){
    Point point_now = robot.get_coordinates();
    std::vector<Point> all_moves = {{point_now.x - 1, point_now.y}, {point_now.x + 1, point_now.y}, {point_now.x, point_now.y - 1}, {point_now.x, point_now.y + 1}};
    std::vector<Point> moves = {point_now};
    for (size_t i = 0; i < all_moves.size(); i++){
        Point point_new = all_moves[i];
        if (field.is_cell_inside(point_new)){
            if (field.get_cell(point_new).cell_state() == -1 && robot.can_interact()) {
                moves.push_back(point_new);
            } else if (robot.can_step(field.get_cell(point_new).cell_state())) {
                moves.push_back(point_new);
            }
        }
    }

    return moves[std::rand() % moves.size()];
}

unsigned int Ai_Strategy::can_ability_move(Robot& robot, Field& field){
    const Ability_Manager& manager = robot.get_ability_manager();
    Ability* ability = manager.find_ability(Ability_num::HEAL);
    if (ability && ability->get_energy_need() <= robot.get_energy()){
        return 1;
    }

    ability = manager.find_ability(Ability_num::TELEPORTATION);
    if (ability && ability->get_energy_need() <= robot.get_energy() && find_cells_for_teleport(robot.get_coordinates(), field, ability->get_distance()).size() > 0){
        return 1;
    }
    return 0;
}