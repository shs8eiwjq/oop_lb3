#include "robot.h"
#include "ally_robot.h"
#include "enemy_robot.h"
#include "entity_manager.h"
#include <algorithm>
#include "game_field.h"
#include "factory.h"
#include "robot_groups.h"
#include <random>
#include "ai_strategy.h"

void Entity_Manager::add_enemy(Enemy_Robot* robot) {
    if (robot != nullptr){
        enemies.push_back(robot);
    }
}

void Entity_Manager::add_teammate(Ally_Robot* robot) {
    if (robot != nullptr){
        teammates.push_back(robot);
    }
}

void Entity_Manager::add_factory(Factory* factory) {
    if (factory != nullptr){
        factories.push_back(factory);
    }
}

void Entity_Manager::delete_robot(Robot* robot, Field& field){
    if (robot == nullptr){
        return;
    }
    if (robot->get_group() == Robot_Groups::PLAYER){
        return;
    }
    field.remove_robot(robot);
    if (robot->get_group() == Robot_Groups::ENEMY){
        enemies.erase(std::remove(enemies.begin(), enemies.end(), robot), enemies.end());
    } else if ((robot->get_group() == Robot_Groups::ALLY)){
        teammates.erase(std::remove(teammates.begin(), teammates.end(), robot), teammates.end());
    }
    delete robot;
}

void Entity_Manager::find_and_delete_deads(Field& field){
    std::vector<Robot*> deads;
    for (Enemy_Robot* enemy : enemies){
        if (enemy->get_is_dead()){
            deads.push_back(enemy);
        }
    }
    for (Ally_Robot* ally : teammates){
        if (ally->get_is_dead()){
            deads.push_back(ally);
        }
    }
    for (Robot* robot : deads){
        delete_robot(robot, field);
    }
}

void Entity_Manager::entities_move(Field& field){
    std::vector<Robot*> queue;

    for (size_t i = 0; i < enemies.size(); i++) {
        if (enemies[i] != nullptr && enemies[i]->get_is_dead() == 0) {
            queue.push_back(enemies[i]);
        }
    }
    for (size_t i = 0; i < teammates.size(); i++) {
        if (teammates[i] != nullptr && teammates[i]->get_is_dead() == 0) {
            queue.push_back(teammates[i]);
        }
    }

    std::random_device rd;
    std::mt19937 g(rd());
    shuffle(queue.begin(), queue.end(), g);

    Ai_Strategy strategy;

    for (size_t i = 0; i < queue.size(); i++){
        Robot* robot_now = queue[i];
        if (robot_now == nullptr || robot_now->get_is_dead()) {
            continue; 
        }

        unsigned int action;
        do{
            if (robot_now == nullptr || robot_now->get_is_dead()){
                break;
            }
            action = 0;

            if (strategy.can_ability_move(*robot_now, field) && std::rand() % 2 == 0){
                const Ability_Manager& ability_manager = robot_now->get_ability_manager();
                Ability* ability = ability_manager.find_ability(Ability_num::HEAL);
                if (ability){
                    action = robot_now->use_ability(Ability_num::HEAL, robot_now->get_coordinates());
                }else{
                    ability = ability_manager.find_ability(Ability_num::TELEPORTATION);
                    if (ability){
                        std::vector<Point> cells = strategy.find_cells_for_teleport(robot_now->get_coordinates(), field, ability->get_distance());
                        if (!cells.empty()){
                            action = robot_now->use_ability(Ability_num::TELEPORTATION, cells[std::rand() % cells.size()]);
                        }
                    }
                }
            }

            if (!action){
                Point old_point = robot_now->get_coordinates();
                Point ai_move = strategy.find_base_move(*robot_now, field);
                field.robot_move(robot_now, ai_move);
                action = ai_move != old_point;
            }

        } while (action);
        robot_now->end_turn();
    }
}

int Entity_Manager::get_count_enemies() const{
    return enemies.size();
}

void Entity_Manager::factories_move(Field& field){
    for (size_t i = 0; i < factories.size(); i++){
        if (factories[i] != nullptr){
            factories[i]->reduction_moves(field, *this);
        }
    }
}

void Entity_Manager::entities_clear(){
    for (Enemy_Robot* robot : enemies) {
        delete robot;
    }
    for (Ally_Robot* robot : teammates) {
        delete robot;
    }
    for (Factory* factory : factories) {
        delete factory;
    }
    enemies.clear();
    teammates.clear();
    factories.clear();
}

unsigned int Entity_Manager::create_teammate(Point point, Field& field){
    Ally_Robot* teammate = new Ally_Robot(point);
    if (!field.place_robot(teammate, point)){
        delete teammate;
        return 0;
    }
    add_teammate(teammate);
    return 1;
}

unsigned int Entity_Manager::create_enemy(Point point, unsigned int rank, Field& field){
    Enemy_Robot* enemy = new Enemy_Robot(point, field, rank);
    if (!field.place_robot(enemy, point)){
        delete enemy;
        return 0;
    }
    add_enemy(enemy);
    return 1;
}

unsigned int Entity_Manager::create_factory(Point left_up, unsigned int period, unsigned int rank, Field& field){
    Factory* factory = new Factory(left_up, period, rank);
    if (!field.place_factory(left_up, factory)){
        delete factory;
        return 0;
    }
    add_factory(factory);
    return 1;
}

Entity_Manager::~Entity_Manager(){
    entities_clear();
}