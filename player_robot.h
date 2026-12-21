#ifndef PLAYER_ROBOT_H
#define PLAYER_ROBOT_H
#include "robot.h"
#include "inventory.h"

class Field;

class Player_Robot : public Robot{
    unsigned int vision_radius;
    unsigned int count_upgrades_ability;
    Inventory inventory;
    unsigned int turns_bonus_attack;
public:
    Player_Robot(Point point, unsigned int radius);
    unsigned int get_radius() const;
    
    void ability_rank_up() override;
    unsigned int choose_ability(Ability_num ability_num, Field& field);
    unsigned int choose_upgrade_ability(Ability_num ability_num);
    unsigned int get_count_upgrade() const;

    void prepare_new_level();

    void add_item(Item_num item_num) override;
    unsigned int use_item(Item_num item_num);
    void end_turn() override;
    std::vector<Item_num> get_items() override;

    unsigned int get_turns_bonus_attack() const;
};
#endif