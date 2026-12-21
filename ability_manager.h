#ifndef ABILITY_MANAGER_H
#define ABILITY_MANAGER_H
#include "ability.h"
#include <vector>

class Robot;
class Field;

class Ability_Manager{
    std::vector<Ability*> abilities;

public:
    Ability_Manager();
    unsigned int add_ability(Ability_num ability_num, Robot& robot_owner, Field& field);
    unsigned int upgrade_ability(Ability_num ability_num);
    Ability* find_ability(Ability_num ability_num) const;
    Ability* find_ability_index(int index) const;
    unsigned int get_ability_count() const;

    std::vector<Ability_num> not_learn() const;
    std::vector<Ability_num> can_upgrade() const;

    ~Ability_Manager();
};
#endif