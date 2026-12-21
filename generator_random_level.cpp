#include "generator_random_level.h"
#include <algorithm>
#include "game_field.h"
#include "entity_manager.h"
#include <vector>
#include "player_robot.h"

const unsigned int FIELD_MIN_LEN = 10;
const unsigned int NOT_AVAILABLE_CELLS_PERCENTS = 5;
const unsigned int MAX_ADD_PASSABILITY_START = 1;
const unsigned int MAX_ADD_PASSABILITY_LIMIT = 4;
const unsigned int START_STATUSES_PERCENTS = 10;
const unsigned int STATUSES_PERCENTS_INCREASE = 5;
const unsigned int MAX_RANK_ENEMY = 15;
const unsigned int START_COUNT_ENEMY = 2;
const unsigned int START_COUNT_ALLY = 2;
const unsigned int START_FACTORY_PERIOD = 10;
const unsigned int MIN_FACTORY_PERIOD = 2;
const unsigned int LEVEL_COUNT_BEFORE_NEW_FACTORY = 5;
const unsigned int ATTEMPS_PLACE_FACTORY = 50;


void Generator_Random_Levels::generate_field_passability(Field& field, unsigned int max_add_passability){
    for (unsigned int i = 0; i < field.get_height(); i++){
        for (unsigned int j = 0; j < field.get_width(); j++){
            if (std::rand() % 100 <= NOT_AVAILABLE_CELLS_PERCENTS){
                field.get_cell(Point(i, j)) = Cell(0);
            } else{
                field.get_cell(Point(i, j)) = Cell(1 + std::rand() % max_add_passability);
            }
        }
    }
}

void Generator_Random_Levels::generate_factories(unsigned int level_number, Field& field, Entity_Manager& entity_manager){
    unsigned int factories = 1 + level_number / LEVEL_COUNT_BEFORE_NEW_FACTORY;
    unsigned int period = (unsigned int)std::max((int)MIN_FACTORY_PERIOD, (int)START_FACTORY_PERIOD - (int)level_number);
    unsigned int enemy_rank = std::min(level_number, MAX_RANK_ENEMY);

    for (unsigned int i = 0; i < ATTEMPS_PLACE_FACTORY && factories > 0; i++){
        Point point = Point(std::rand() % field.get_height(), std::rand() % field.get_width());
        if (entity_manager.create_factory(point, period, enemy_rank, field)){
            factories--;
        }
    }
}

void Generator_Random_Levels::generate_robots(unsigned int level_number, Field& field, Entity_Manager& entity_manager){
    unsigned int enemy_rank = std::min(MAX_RANK_ENEMY, level_number);
    unsigned int enemies = START_COUNT_ENEMY + level_number;
    unsigned int allies = START_COUNT_ALLY;

    std::vector<Point> cells_availble;
    for (unsigned int i = 0; i < field.get_height(); i++){
        for (unsigned int j = 0; j < field.get_width(); j++){
            if (field.get_cell(Point(i, j)).cell_state() > 0){
                cells_availble.push_back(Point(i, j));
            }
        }
    }

    while (!cells_availble.empty() && (enemies > 0 || allies > 0)){
        Point point = cells_availble[std::rand() % cells_availble.size()];
        if (enemies > 0){
            entity_manager.create_enemy(point, enemy_rank, field);
            enemies--;
            cells_availble.erase(std::remove(cells_availble.begin(), cells_availble.end(), point), cells_availble.end());
        } else if (allies > 0){
            entity_manager.create_teammate(point, field);
            allies--;
            cells_availble.erase(std::remove(cells_availble.begin(), cells_availble.end(), point), cells_availble.end());
        }
    }

}

Point Generator_Random_Levels::point_place_player(Field& field){
    std::vector<Point> cells_availble;
    for (unsigned int i = 0; i < field.get_height(); i++){
        for (unsigned int j = 0; j < field.get_width(); j++){
            if (field.get_cell(Point(i, j)).cell_state() > 0){
                cells_availble.push_back(Point(i, j));
            }
        }
    }

    if (cells_availble.empty()){
        cells_availble.push_back(Point(0, 0));
        field.get_cell(Point(0, 0)) = Cell(1);
    } 
    return cells_availble[std::rand() % cells_availble.size()];
}

unsigned int Generator_Random_Levels::generate_level(unsigned int level_number, Field& field, Entity_Manager& entity_manager, Player_Robot& player){
    unsigned int size_field = FIELD_MIN_LEN + (level_number / 2);
    unsigned int max_add_passability = std::min(MAX_ADD_PASSABILITY_START + (level_number / 5), MAX_ADD_PASSABILITY_LIMIT);
    
    field = Field(size_field, size_field);
    generate_field_passability(field, max_add_passability);
    generate_factories(level_number, field, entity_manager);

    Point point = point_place_player(field);
        
    field.place_robot(&player, point);

    generate_robots(level_number, field, entity_manager);
    field.create_start_statuses(START_STATUSES_PERCENTS + STATUSES_PERCENTS_INCREASE * (level_number - 1));

    return 1;
}