#include "level_loop.h"
#include "ally_robot.h"
#include "enemy_robot.h"
#include "commands.h"
#include "factory.h"

Level_Loop::Level_Loop(Field& set_field, Entity_Manager& set_entity_manager, Player_Robot& set_player, unsigned int set_level_number) : field(set_field), entity_manager(set_entity_manager), player(set_player), level_number(set_level_number){}

void Level_Loop::do_command(Commands command, int argument_index, Point target){
    if (command == Commands::END_TURN) {
        entity_manager.factories_move(field);

        entity_manager.entities_move(field);

        entity_manager.find_and_delete_deads(field);

        player.end_turn();

    } else if (command >= Commands::UP && command <= Commands::LEFT) {

        Point point_prev = player.get_coordinates();
        Point point_new = point_prev;

        if (command == Commands::UP) {
            point_new.x -= 1;
        } else if (command == Commands::RIGHT) {
            point_new.y += 1;
        } else if (command == Commands::DOWN) {
            point_new.x += 1;
        } else if (command == Commands::LEFT) {
            point_new.y -= 1;
        }

        field.robot_move(&player, point_new);
        entity_manager.find_and_delete_deads(field);
        field.update_visible(point_prev, player.get_radius(), 0);
        field.update_visible(player.get_coordinates(), player.get_radius(), 1);

    } else if (command == Commands::ABILITY) {
        const Ability_Manager& ability_manager = player.get_ability_manager();
        if (argument_index < 0 || argument_index >= (int)ability_manager.get_ability_count()) {
            return;
        }
        Ability* ability = ability_manager.find_ability_index(argument_index);
        Point point_prev = player.get_coordinates();
        Point point_target = point_prev;
        if (ability->get_target_need()){
            point_target = target;
        }

        if (player.use_ability(ability->get_num_ability(), point_target)) {
            entity_manager.find_and_delete_deads(field);
            field.update_visible(point_prev, player.get_radius(), 0);
            field.update_visible(player.get_coordinates(), player.get_radius(), 1);
        }

    } else if (command == Commands::USE_INVENTORY_ITEM) {
        if (argument_index >= 0 && argument_index < 3) {
            player.use_item(Item_num(argument_index));
        }
    }
}

Level_process Level_Loop::get_level_process_status() const{
    if (player.get_is_dead()){
        return Level_process::DEFEATED;
    } else if (entity_manager.get_count_enemies() == 0){
        return Level_process::WIN;
    } else{
        return Level_process::CONTINUE;
    }
}

unsigned int Level_Loop::can_rank_up() const{
    return player.get_count_upgrade() > 0;
}

unsigned int Level_Loop::choice_rank_up(unsigned int choice){
    std::vector<Ability_num> abilities_not_learn = player.get_ability_manager().not_learn();
    std::vector<Ability_num> abilities_can_upgrade = player.get_ability_manager().can_upgrade();

    if (choice >= 0 && choice < (int)abilities_not_learn.size()){
        return player.choose_ability(abilities_not_learn[choice], field);
    } else if (choice >= (int)abilities_not_learn.size() && choice < (int)abilities_not_learn.size() + (int)abilities_can_upgrade.size()){
        return player.choose_upgrade_ability(abilities_can_upgrade[choice - (int)abilities_not_learn.size()]);
    }
    return 0;
}

Field& Level_Loop::get_field(){
    return field;
}
Player_Robot& Level_Loop::get_player(){
    return player;
}

unsigned int Level_Loop::get_level_number() const{
    return level_number;
}

void Level_Loop::set_level_number(unsigned int new_level_number){
    level_number = new_level_number;
}