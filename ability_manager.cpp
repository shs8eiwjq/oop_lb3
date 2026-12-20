#include "ability_manager.h"
#include "kick_around.h"
#include "long_shot.h"
#include "heal.h"
#include "teleportation.h"

Ability_Manager::Ability_Manager(){}

unsigned int Ability_Manager::add_ability(Ability_num ability_num, Robot& robot_owner, Field& field){
    if (find_ability(ability_num) != nullptr){
        return 0;
    }

    Ability* new_ability = nullptr;
    switch (ability_num){
    case Ability_num::KICK_AROUND:
        new_ability = new Kick_Around(robot_owner, field);
        break;

    case Ability_num::LONG_SHOT:
        new_ability = new Long_Shot(robot_owner, field);
        break;

    case Ability_num::HEAL:
        new_ability = new Heal(robot_owner);
        break;

    case Ability_num::TELEPORTATION:
        new_ability = new Teleportation(robot_owner, field);
        break;

    default:
        return 0;
    }
    abilities.push_back(new_ability);
    return 1;
}

unsigned int Ability_Manager::upgrade_ability(Ability_num ability_num){
    for (Ability* ability : abilities){
        if (ability->get_num_ability() == ability_num){
            ability->upgrade();
            return 1;
        }
    }
    return 0;
}

Ability* Ability_Manager::find_ability(Ability_num ability_num) const{
    for (Ability* ability : abilities){
        if (ability->get_num_ability() == ability_num){
            return ability;
        }
    }
    return nullptr;
}

Ability* Ability_Manager::find_ability_index(int index) const{
    if (index >= abilities.size()){
        return nullptr;
    }
    return abilities[index];
}

unsigned int Ability_Manager::get_ability_count() const{
    return (unsigned int)abilities.size();
}

std::vector<Ability_num> Ability_Manager::not_learn() const{
    std::vector<Ability_num> abilities_not_learn;
    for (int i = 0; i <= 3; i++){
        Ability_num ability_num = Ability_num(i);
        if (find_ability(ability_num) == nullptr){
            abilities_not_learn.push_back(ability_num);
        }
    }
    return abilities_not_learn;
}

std::vector<Ability_num> Ability_Manager::can_upgrade() const{
    std::vector<Ability_num> abilities_can_upgrade;
    for (Ability* ability : abilities){
        abilities_can_upgrade.push_back(ability->get_num_ability());
    }
    return abilities_can_upgrade;
}

Ability_Manager::~Ability_Manager(){
    for (Ability* ability : abilities){
        delete ability;
    }
}