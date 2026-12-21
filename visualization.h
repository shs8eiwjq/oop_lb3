#ifndef VISUALIZATION_H
#define VISUALIZATION_H
#include <vector>
#include "ability_num.h"
#include <string>
#include "status_num.h"
#include "visualization_modes.h"
#include "item_num.h"
#include <map>
#include "commands.h"
#include "robot_groups.h"
#include "robot.h"
#include "factory.h"
#include "game_field.h"
#include <iostream>

#define RESET "\033[0m"

template <class Visual_Type>
class Visualization{
    Visualization_modes mode;
    Visual_Type visual_type;

public:
    Visualization();
    void draw_field(Field& field, unsigned int level_number);
    void print_robot_info(Robot* robot);
    void print_win_screen();
    void print_defeat_screen();
    void print_commands(const std::map<Commands, char>& keys);
    void print_menu();

    void print_ability_choise(std::vector<Ability_num> abilities_not_learn);
    void print_ability_up_rank(std::vector<Ability_num> abilities_not_learn, std::vector<Ability_num> abilities_can_upgrade);
    std::string get_ability_name(Ability_num ability_num);
    std::string get_ability_upgrade_name(Ability_num ability_num);

    std::string get_status_name(Status_num status_num);

    std::string get_visual_mode_name(Visualization_modes mode);
    void switch_visual_mode();

    void print_complete_level(unsigned int level_number);

    void print_set_default_keys();
    std::string get_command_name(Commands command_num);

    void print_some_message(std::string message);
};


template <class Visual_Style>
Visualization<Visual_Style>::Visualization(){
    mode = Visualization_modes::STANDARD;
}

template <class Visual_Style>
void Visualization<Visual_Style>::draw_field(Field& field, unsigned int level_number){
    std::cout << "Visualization mode: " << get_visual_mode_name(mode) << "\n";
    std::cout << std::string(field.get_width() + 2, '-') << "\n";
    for (unsigned int i = 0; i < field.get_height(); i++){
        std::cout << "|";
        for (unsigned int j = 0; j < field.get_width(); j++){
            Cell& cell_now = field.get_cell(Point(i, j));
            if (cell_now.get_visible() || cell_now.get_explored()){
                int state = cell_now.cell_state();
                switch (state){
                case -1: //robot
                    if (cell_now.get_visible()){
                        std::pair<char, std::string> visual_element;
                        switch (cell_now.get_robot()->get_group()) {
                        case Robot_Groups::ENEMY:
                            visual_element = visual_type.get_enemy_visual(mode);
                            break;
                        case Robot_Groups::ALLY:
                            visual_element = visual_type.get_ally_visual(mode);
                            break;
                        case Robot_Groups::PLAYER:
                            visual_element = visual_type.get_player_visual(mode);
                            break;
                        }
                        std::cout << visual_element.second << visual_element.first << RESET;
                    }else{
                        std::cout << " ";
                    }
                    break;
                case 0:{ //unavaliable
                    std::pair<char, std::string> visual_element = visual_type.get_unavaible_cell_visual(mode);
                    std::cout << visual_element.second << visual_element.first << RESET;
                    break;
                }
                case -2:{ //fabric
                    std::pair<char, std::string> visual_element = visual_type.get_factory_visual(mode);
                    std::cout << visual_element.second << visual_element.first << RESET;
                    break;
                }
                default:
                    if (mode == Visualization_modes::STATUS_CELLS_HIGHLIGHTING && cell_now.get_nums_statuses().size() > 0){
                        std::cout << visual_type.get_highlighting_color(mode) << state << RESET;
                    }else{
                        std::cout << state;
                    }
                    break;
                }
            } else{
                std::cout << " ";
            }
        }
        std::cout << "|" << "\n";
    }
    std::cout << std::string(field.get_width() + 2, '-') << "\n";

    std::cout << "Level: " << level_number << "\n";
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_robot_info(Robot* robot){
    if (robot == nullptr){
        return;
    }
    std::cout << "Robot information\n";
    std::cout << "Team: ";
    std::pair<char, std::string> visual_element;
    switch (robot->get_group()){
    case Robot_Groups::ENEMY:
        visual_element = visual_type.get_enemy_visual(mode);
        std::cout << visual_element.second << visual_element.first << RESET << " (enemy)\n";
        break;
    case Robot_Groups::ALLY:
        visual_element = visual_type.get_ally_visual(mode);
        std::cout << visual_element.second << visual_element.first << RESET << " (ally)\n";
        break;
    case Robot_Groups::PLAYER:
        visual_element = visual_type.get_player_visual(mode);
        std::cout << visual_element.second << visual_element.first << RESET << " (player)\n";
        break;
    }
    std::cout << "Health: " << robot->get_health() << "/" << robot->get_max_health() << "\n";
    std::cout << "Attack: " << robot->get_attack() << "\n";
    std::cout << "Energy: " << robot->get_energy() << "/" << robot->get_max_energy() << "\n";
    std::cout << "Speed: " << robot->get_speed() << "/" << robot->get_max_speed() << "\n";
    std::cout << "Rank: " << robot->get_rank() << "\n";
    std::cout << "Xp: " << robot->get_xp() << "/" << robot->get_xp_for_upgrade() << "\n";
    std::cout << "Coordinates y, x: " << robot->get_coordinates().x << ", " << robot->get_coordinates().y << "\n";

    const Ability_Manager& manager = robot->get_ability_manager();
    std::cout << "Abilities:\n";
    for (int i = 0; i < manager.get_ability_count(); i++){
        Ability* ability = manager.find_ability_index(i);
        if (ability){
            std::cout << i << " - " << get_ability_name(ability->get_num_ability()) << "; energy_cost = " << ability->get_energy_need();
            if (ability->get_distance() > 0){
                std::cout << "; distance: " << ability->get_distance();
            }
            std::cout << "\n";
        }
    }

    std::cout << "Statuses:\n";
    for (Status_num status_num : robot->get_nums_statuses()){
        std::cout << " - " << get_status_name(status_num) << " value: " << robot->get_status_value(status_num) << "\n";
    }

    if (robot->get_group() == Robot_Groups::PLAYER){
        std::cout << "Inventory:\n";
        unsigned int health_items = 0, energy_items = 0, attack_items = 0; 
        for (Item_num item : robot->get_items()){
            switch (item){
            case Item_num::HEALTH_ITEM:
                health_items++;
                break;
            case Item_num::ENERGY_ITEM:
                energy_items++;
                break;
            case Item_num::ATTACK_ITEM:
                attack_items++;
                break;
            }
        }
        std::cout << "0 - Health items: +30 health points (" << health_items << " items)\n";
        std::cout << "1 - Energy items: +40 energy points (" << energy_items << " items)\n";
        std::cout << "2 - Attack items: +10 attack points, 5 turns (" << attack_items << " items)\n";
    }
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_win_screen(){
    std::cout << "VICTORY" << "\n";
    std::cout << "All enemies have been destroyed" << "\n";
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_defeat_screen(){
    std::cout << "DEFEAT" << "\n";
    std::cout << "Your robot has been destroyed" << "\n";
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_commands(const std::map<Commands, char>& keys){
    for (std::pair<const Commands, char> pair : keys){
        std::cout << pair.second << " - " << get_command_name(pair.first) << ";\n";
    }
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_menu(){
    std::cout << "MENU\n";
    std::cout << "-1 - exit;\n0 - new game with fixed levels;\n1 - new game with limited random levels;\n2 - new game with unlimited random levels;\n3 - load game;\n";
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_ability_choise(std::vector<Ability_num> abilities_not_learn){
    std::cout << "Choose ability: [n]\n";
    for (int i = 0; i < abilities_not_learn.size(); i++){
        std::cout << i << " - " << get_ability_name(abilities_not_learn[i]) << "\n";
    }
    std::cout << "\n";
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_ability_up_rank(std::vector<Ability_num> abilities_not_learn, std::vector<Ability_num> abilities_can_upgrade){
    std::cout << "Your rank up. Choose opiton: [n]\n";
    int i = 0;
    for (Ability_num num : abilities_not_learn){
        std::cout << i << " - learn " << get_ability_name(num) << "\n";
        i++;
    }
    for (Ability_num num : abilities_can_upgrade){
        std::cout << i << " - upgrade " << get_ability_name(num) << " (" << get_ability_upgrade_name(num) << ")\n";
        i++;
    }
}

template <class Visual_Style>
std::string Visualization<Visual_Style>::get_ability_name(Ability_num ability_num){
    switch (ability_num){
    case Ability_num::KICK_AROUND:
        return "Kick around";
    case Ability_num::LONG_SHOT:
        return "Long shot";
    case Ability_num::HEAL:
        return "Heal";
    case Ability_num::TELEPORTATION:
        return "Teleportation";
    default:
        return "Ability doesn't exist";
    }
}

template <class Visual_Style>
std::string Visualization<Visual_Style>::get_ability_upgrade_name(Ability_num ability_num){
    switch (ability_num){
    case Ability_num::KICK_AROUND:
        return "increase radius";
    case Ability_num::LONG_SHOT:
        return "increase damage";
    case Ability_num::HEAL:
        return "increase heal";
    case Ability_num::TELEPORTATION:
        return "decrease cost energy";
    default:
        return "Ability doesn't exist";
    }
}

template <class Visual_Style>
std::string Visualization<Visual_Style>::get_status_name(Status_num status_num){
    switch (status_num){
    case Status_num::SLOW:
        return "Slow";
    case Status_num::OVERLOAD:
        return "Overload";
    case Status_num::BURNING:
        return "Burning";
    case Status_num::SHIELD:
        return "Shield";
    case Status_num::INVENTORY_ITEM:
        return "Inventory item";
    default:
        return "Status doesn't exist";
    }
}

template <class Visual_Style>
std::string Visualization<Visual_Style>::get_visual_mode_name(Visualization_modes mode){
    switch (mode){
    case Visualization_modes::STANDARD:
        return "standard";
    case Visualization_modes::ENEMIES_HIGHLIGHTING:
        return "enemies_highlighting";
    case Visualization_modes::UNAVAILBE_CELLS_HIGHLIGHTING:
        return "unavaible cells highlighting";
    case Visualization_modes::STATUS_CELLS_HIGHLIGHTING:
        return "status cells highlighting";
    default:
        return "Mode doesn't exist";
    }
}

template <class Visual_Style>
void Visualization<Visual_Style>::switch_visual_mode(){
    mode = Visualization_modes((mode + 1) % 4);
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_complete_level(unsigned int level_number){
    std::cout << "Level " << level_number << " completed\n";
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_set_default_keys(){
    std::cout << "Key file error, use default keys\n";
}

template <class Visual_Style>
std::string Visualization<Visual_Style>::get_command_name(Commands command_num){
    switch (command_num){
    case Commands::EXIT:
        return "exit";
    case Commands::END_TURN:
        return "end turn";
    case Commands::UP:
        return "up";
    case Commands::RIGHT:
        return "right";
    case Commands::DOWN:
        return "down";
    case Commands::LEFT:
        return "left";
    case Commands::ROBOT_INFO:
        return "robot info [y x]";
    case Commands::ABILITY:
        return "use ability [n] *[y x]";
    case Commands::VISUAL_SWITCH_MODE:
        return "switch visualization mode";
    case Commands::USE_INVENTORY_ITEM:
        return "use inventory item [n]";
    case Commands::SAVE_GAME:
        return "save game";
    case Commands::LOAD_GAME:
        return "load game";
    default:
        return "unknown command";
    }
}

template <class Visual_Style>
void Visualization<Visual_Style>::print_some_message(std::string message){
    std::cout << message << "\n";
}

#endif