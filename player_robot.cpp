#include "player_robot.h"
#include "game_field.h"
#include "robot_groups.h"

Player_Robot::Player_Robot(Point point, unsigned int radius): Robot(150, 30, 100, 100, Robot_Groups::PLAYER, 5, point) {
    vision_radius = std::max((int)radius, 1);
    count_upgrades_ability = 0;
    turns_bonus_attack = 0;
}

unsigned int Player_Robot::get_radius() const{
    return vision_radius;
}

void Player_Robot::ability_rank_up(){
    count_upgrades_ability++;
}

unsigned int Player_Robot::choose_ability(Ability_num ability_num, Field& field){
    if (get_ability_count() != 0 && count_upgrades_ability == 0){
        return 0;
    }
    unsigned int is_correct = add_ability(ability_num, field);
    if (!is_correct){
        return 0;
    }
    count_upgrades_ability = (unsigned int)std::max(0, (int)count_upgrades_ability - 1);
    return 1;
}

unsigned int Player_Robot::choose_upgrade_ability(Ability_num ability_num){
    if (count_upgrades_ability == 0){
        return 0;
    }
    unsigned int is_correct = upgrade_ability(ability_num);
    if (!is_correct){
        return 0;
    }
    count_upgrades_ability--;
    return 1;
}

unsigned int Player_Robot::get_count_upgrade() const{
    return count_upgrades_ability;
}

void Player_Robot::add_item(Item_num item_num){
    inventory.add_item(item_num);
}

unsigned int Player_Robot::use_item(Item_num item_num){
    unsigned int is_used = inventory.delete_item(item_num);
    if (is_used){
        switch (item_num){
        case Item_num::HEALTH_ITEM:
            take_heal(30);
            break;
        case Item_num::ENERGY_ITEM:
            change_energy(40);
            break;
        case Item_num::ATTACK_ITEM:
            if (turns_bonus_attack == 0){
                change_attack(10);
            }
            turns_bonus_attack += 5;
            break;
        }
    }
    return is_used;
}

void Player_Robot::end_turn(){
    Robot::end_turn();
    if (turns_bonus_attack > 0){
        turns_bonus_attack--;
        if (turns_bonus_attack == 0){
            change_attack(-10);
        }
    }
}

std::vector<Item_num> Player_Robot::get_items(){
    return inventory.return_items();
}

void Player_Robot::prepare_new_level(){
    status_manager.statuses_clear();
    recovery_speed();
    change_energy(max_energy);
}

unsigned int Player_Robot::get_turns_bonus_attack() const{
    return turns_bonus_attack;
}