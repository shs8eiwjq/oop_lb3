#include "game_session_manager.h"
#include "ability.h"
#include "ability_manager.h"
#include "cell.h"

void Game_Session_Manager::draw_field(Field& field, unsigned int level_number) {
    visualization.draw_field(field, level_number);
}

void Game_Session_Manager::print_commands() {
    visualization.print_commands(read_input.get_keys());
}

Commands Game_Session_Manager::read_command() {
    return read_input.read_command();
}

unsigned int Game_Session_Manager::choose_start_ability(const std::vector<Ability_num>& abilities, unsigned int& final_choice) {
    unsigned int is_correct_choise = 0;
    while (!is_correct_choise){
        visualization.print_ability_choise(abilities);
        visualization.print_some_message("Enter ability number (-1 return to menu)");

        int choice = read_input.read_number();
        if (choice == -1) {
            return 0;
        }

        if (choice < 0 || choice >= abilities.size()) {
            visualization.print_some_message("Incorrect ability number");
        } else {
            final_choice = choice;
            is_correct_choise = 1;
            return 1;
        }
    }
}

unsigned int Game_Session_Manager::choose_rank_up(const std::vector<Ability_num>& abilities_not_learn, const std::vector<Ability_num>& abilities_can_upgrade, unsigned int& final_choice) {
    if (abilities_can_upgrade.size() == 0 && abilities_not_learn.size() == 0) {
        visualization.print_some_message("No available ability upgrade");
        return 0;
    }

    unsigned int is_correct_choise = 0;
    while (!is_correct_choise) {
        visualization.print_ability_up_rank(abilities_not_learn, abilities_can_upgrade);
        visualization.print_some_message("Enter number (-1 return to menu)");

        int choice = read_input.read_number();
        if (choice == -1) {
            return 0;
        }

        if (choice < 0 || choice >= abilities_can_upgrade.size() + abilities_not_learn.size()) {
            visualization.print_some_message("Incorrect upgrade choice");
        } else {
            final_choice = choice;
            is_correct_choise = 1;
        }
    }

    return 1;
}

unsigned int Game_Session_Manager::read_ability_command(Player_Robot& player, int& ability_index, Point& target) {
    const Ability_Manager& ability_manager = player.get_ability_manager();
    if (ability_manager.get_ability_count() == 0) {
        visualization.print_some_message("No ability");
        return 0;
    }

    int ability_count = 0;
    for (unsigned int index = 0; index < ability_manager.get_ability_count(); ++index) {
        ++ability_count;
    }

    visualization.print_some_message("Enter ability index");
    int choice_ability_index = read_input.read_number();

    if (choice_ability_index < 0 || choice_ability_index >= ability_count) {
        visualization.print_some_message("Incorrect ability index");
        return 0;
    }

    Ability* ability = ability_manager.find_ability_index(choice_ability_index);
    if (ability == nullptr) {
        visualization.print_some_message("No ability");
        return 0;
    }

    target = player.get_coordinates();
    if (ability->get_target_need()) {
        visualization.print_some_message("Enter target: y x");
        if (!read_input.read_point(target)) {
            visualization.print_some_message("Incorrect coordinates");
            return 0;
        }
    }

    ability_index = choice_ability_index;
    return 1;
}

unsigned int Game_Session_Manager::read_inventory_command(Player_Robot& player, int& item_index) {
    visualization.print_robot_info(&player);
    visualization.print_some_message("Enter item index (0 - health, 1 - energy, 2 - attack)");

    int choice_item_index = read_input.read_number();
    if (choice_item_index < 0 || choice_item_index > 2) {
        visualization.print_some_message("Incorrect item index");
        return 0;
    }
    item_index = choice_item_index;
    return 1;
}

void Game_Session_Manager::read_robot_info(Field& field) {
    visualization.print_some_message("Enter robot: y x");
    Point point;
    if (!read_input.read_point(point)) {
        visualization.print_some_message("Incorrect coordinates");
        return;
    }

    if (!field.is_cell_inside(point)) {
        visualization.print_some_message("Incorrect coordinates");
        return;
    }

    Cell& cell = field.get_cell(point);
    if (!cell.get_visible() || cell.get_robot() == nullptr) {
        visualization.print_some_message("No robot");
        return;
    }
    visualization.print_robot_info(cell.get_robot());
}

void Game_Session_Manager::switch_visual_mode() {
    visualization.switch_visual_mode();
}

void Game_Session_Manager::print_complete_level(unsigned int level_number) {
    visualization.print_complete_level(level_number);
}

void Game_Session_Manager::wait_for_continue() {
    visualization.print_some_message("Enter to continue");
    read_input.skip_string();
    read_input.skip_string();
}

void Game_Session_Manager::print_win_screen() {
    visualization.print_win_screen();
}

void Game_Session_Manager::print_defeat_screen() {
    visualization.print_defeat_screen();
}

Game_Session_Manager::Game_Session_Manager(Read_Input& set_read_input, Visualization<VISUAL_TEMPLATE>& set_visualization, Save_Class& set_save_class) : read_input(set_read_input), visualization(set_visualization), save_class(set_save_class), need_save_number(0) {}

unsigned int Game_Session_Manager::load_keys(std::string path) {
    return read_input.load_from_file(path);
}

void Game_Session_Manager::print_menu() {
    visualization.print_menu();
}

int Game_Session_Manager::read_menu_command() {
    return read_input.read_number();
}

void Game_Session_Manager::print_set_default_keys() {
    visualization.print_set_default_keys();
}

unsigned int Game_Session_Manager::get_need_save_number() const {
    return need_save_number;
}