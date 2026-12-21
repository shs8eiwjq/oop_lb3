#ifndef GENERATOR_FIXED_LEVEL_H
#define GENERATOR_FIXED_LEVEL_H
#include <string>

class Field;
class Entity_Manager;
class Player_Robot;

class Generator_Fixed_Levels{
    std::string path_to_file;
    
    unsigned int read_level(std::string& level_description, unsigned int level_number) const;
    unsigned int build_level(std::string level_description, Field& field, Entity_Manager& entity_manager, Player_Robot& player) const;

public:
    Generator_Fixed_Levels(std::string set_path_to_file);
    unsigned int generate_level(unsigned int level_number, Field& field, Entity_Manager& entity_manager, Player_Robot& player);
};
#endif