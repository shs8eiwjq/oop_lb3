#ifndef GENERATOR_RANDOM_LEVEL_H
#define GENERATOR_RANDOM_LEVEL_H
#include "point.h"

class Field;
class Entity_Manager;
class Player_Robot;

class Generator_Random_Levels{
    void generate_field_passability(Field& field, unsigned int max_add_passability);
    void generate_factories(unsigned int level_number, Field& field, Entity_Manager& entity_manager);
    void generate_robots(unsigned int level_number, Field& field, Entity_Manager& entity_manager);
    Point point_place_player(Field& field);
    
public:
    unsigned int generate_level(unsigned int level_number, Field& field, Entity_Manager& entity_manager, Player_Robot& player);
};
#endif