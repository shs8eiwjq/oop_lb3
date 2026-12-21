#ifndef GAME_SESSION_MANAGER_H
#define GAME_SESSION_MANAGER_H
#include <vector>
#include <string>
#include "read_input.h"
#include "visualization.h"
#include "visual_file.h"
#include "visual_standard.h"
#include "ability_num.h"
#include "game_field.h"
#include "player_robot.h"
#include "robot.h"
#include "game_template.h"
#include "game_menu.h"
#include "save_load_level_modes.h"
#include "save_class.h"

class Game_Session_Manager {
    Read_Input& read_input;
    Visualization<VISUAL_TEMPLATE>& visualization;
    Save_Class& save_class;

    unsigned int need_save_number;

    void draw_field(Field& field, unsigned int level_number);
    void print_commands();
    Commands read_command();
    unsigned int choose_start_ability(const std::vector<Ability_num>& abilities, unsigned int& final_choice);
    unsigned int choose_rank_up(const std::vector<Ability_num>& abilities_not_learned, const std::vector<Ability_num>& abilities_can_upgrade, unsigned int& final_choice);
    unsigned int read_ability_command(Player_Robot& player, int& ability_index, Point& target);
    unsigned int read_inventory_command(Player_Robot& player, int& item_index);
    void read_robot_info(Field& field);
    void switch_visual_mode();
    void print_complete_level(unsigned int level_number);
    void wait_for_continue();
    void print_win_screen();
    void print_defeat_screen();

public:
    Game_Session_Manager(Read_Input& set_read_input, Visualization<VISUAL_TEMPLATE>& set_visualization, Save_Class& set_save_class);

    unsigned int load_keys(std::string path);
    void print_menu();
    int read_menu_command();
    void print_set_default_keys();

    unsigned int get_need_save_number() const;

    template <class Generator_Levels, unsigned int levels_count>
    unsigned int save_game_session(Game_Template<Generator_Levels, levels_count>& game, Save_Load_Level_Modes game_mode, std::string& path, unsigned int& saved_number);

    template <class Generator_Levels, unsigned int levels_count>
    unsigned int load_game_session(Game_Template<Generator_Levels, levels_count>& game, Save_Load_Level_Modes game_mode, std::string& path, unsigned int save_number);

    template <class Generator_Levels, unsigned int levels_count>
    unsigned int start_game_session(Game_Template<Generator_Levels, levels_count>& game, Save_Load_Level_Modes game_mode, std::string& path, unsigned int load_exist_game=0, unsigned int save_number=0);
};


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Session_Manager::save_game_session(Game_Template<Generator_Levels, levels_count>& game, Save_Load_Level_Modes game_mode, std::string& path, unsigned int& saved_number) {
    if (game.get_state() != Game_Template_State::RUN) {
        return 0;
    }
    return save_class.save_game(path, game.get_field(), game.get_player(), game.get_level_number(), game_mode, levels_count, saved_number);
}


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Session_Manager::load_game_session(Game_Template<Generator_Levels, levels_count>& game, Save_Load_Level_Modes game_mode, std::string& path, unsigned int save_number) {
    Save_Load_Level_Modes saved_game_mode = SAVE_LOAD_FIXED_LEVELS_MODE;
    unsigned int saved_levels_count = 0;
    if (!save_class.get_save_info(path, save_number, saved_game_mode, saved_levels_count)) {
        return 0;
    }

    if (game.get_state() == Game_Template_State::RUN) {
        need_save_number = save_number;
        return 2; // go to menu for loading
    }

    if (game.get_state() != Game_Template_State::NOT_STARTED) {
        return 0;
    }

    unsigned int loaded_level = 0;
    if (!save_class.load_game(path, save_number, game.get_field(), game.get_entity_manager(), game.get_player(), game_mode, levels_count, loaded_level) || !game.set_state_load_game(loaded_level)) {
        return 0;
    }

    return 1;
}

template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Session_Manager::start_game_session(Game_Template<Generator_Levels, levels_count>& game, Save_Load_Level_Modes game_mode, std::string& path, unsigned int load_exist_game, unsigned int save_number) {
    need_save_number = 0;
    if (load_exist_game == 1) {
        unsigned int load_result = load_game_session(game, game_mode, path, save_number);
        if (load_result == 2) {
            return 2; // go to menu for loading
        }
        if (!load_result) {
            visualization.print_some_message("Impossible load");
            return 1;
        }
    } else if (load_exist_game == 0) {
        if (!game.start_game()) {
            visualization.print_some_message("Impossible start game");
            return 0;
        }

        while (game.get_state() == Game_Template_State::CHOOSE_START_ABILITY) {
            unsigned int ability_choice = 0;
            if (!choose_start_ability(game.get_abilities_not_learn(), ability_choice)) {
                return 0;
            }

            if (!game.choose_start_ability(ability_choice)) {
                visualization.print_some_message("Ability not select");
            }
        }
    }

    while (game.get_state() == Game_Template_State::RUN || game.get_state() == Game_Template_State::LEVEL_COMPLETED) {
        Game_Template_State game_state = game.get_state();

        if (game_state == Game_Template_State::RUN) {
            draw_field(game.get_field(), game.get_level_number());
            print_commands();

            Commands command = read_command();
            unsigned int game_command_was_processed = 0;

            switch (command) {
            case Commands::EXIT:
                return 0;

            case Commands::VISUAL_SWITCH_MODE:
                switch_visual_mode();
                break;

            case Commands::ROBOT_INFO:
                read_robot_info(game.get_field());
                break;

            case Commands::SAVE_GAME: {
                unsigned int saved_number = 0;
                if (save_game_session(game, game_mode, path, saved_number)) {
                    visualization.print_some_message("Save as Game_Save " + std::to_string(saved_number));
                } else {
                    visualization.print_some_message("Impossible to save");
                }
                break;
            }

            case Commands::LOAD_GAME: {
                unsigned int save_count = 0;
                if (!save_class.get_save_count(path, save_count) || save_count == 0) {
                    visualization.print_some_message("No save");
                    break;
                }
                visualization.print_some_message("Enter save number (1 - " + std::to_string(save_count) + "):");
                unsigned int choice_save = read_input.read_number();
                if (choice_save <= 0 || choice_save > save_count) {
                    visualization.print_some_message("Incorrect save number");
                    break;
                }
                unsigned int load_result = load_game_session(game, game_mode, path, (unsigned int)choice_save);
                if (load_result == 2) {
                    return 2; // go to menu for loading
                }
                if (load_result) {
                    visualization.print_some_message("Game load");
                } else {
                    visualization.print_some_message("Impossible load");
                }
                break;
            }

            case Commands::ABILITY: {
                int ability_index = -1;
                Point target = game.get_player().get_coordinates();
                if (read_ability_command(game.get_player(), ability_index, target)) {
                    game.do_command(Commands::ABILITY, ability_index, target);
                    game_command_was_processed = 1;
                }
                break;
            }

            case Commands::USE_INVENTORY_ITEM: {
                int item_index = -1;
                if (read_inventory_command(game.get_player(), item_index)) {
                    game.do_command(Commands::USE_INVENTORY_ITEM, item_index, Point());
                    game_command_was_processed = 1;
                }
                break;
            }

            case Commands::END_TURN:
            case Commands::UP:
            case Commands::RIGHT:
            case Commands::DOWN:
            case Commands::LEFT:
                game.do_command(command, -1, Point());
                game_command_was_processed = 1;
                break;

            case Commands::UNCORRECT_COMMAND:
            default:
                visualization.print_some_message("Unknown command");
                break;
            }

            Game_Template_State state_after_command = game.get_state();
            if (game_command_was_processed && state_after_command != Game_Template_State::WIN_GAME && state_after_command != Game_Template_State::DEFEATE && state_after_command != Game_Template_State::GENERATION_ERROR) {
                while (game.can_rank_up()) {
                    unsigned int rank_up_choice = 0;
                    if (!choose_rank_up(game.get_abilities_not_learn(), game.get_abilities_can_upgrade(), rank_up_choice)) {
                        return 0;
                    }

                    if (!game.choose_rank_up(rank_up_choice)) {
                        visualization.print_some_message("Upgrade not select");
                    }
                }
            }

        } else if (game_state == Game_Template_State::LEVEL_COMPLETED) {
            print_complete_level(game.get_level_number());
            wait_for_continue();

            if (!game.start_next_level()) {
                visualization.print_some_message("Impossible generate next level");
                return 0;
            }
        }
    }

    Game_Template_State final_state = game.get_state();
    if (final_state == Game_Template_State::WIN_GAME) {
        print_win_screen();
    } else if (final_state == Game_Template_State::DEFEATE) {
        print_defeat_screen();
    } else if (final_state == Game_Template_State::GENERATION_ERROR) {
        visualization.print_some_message("Level not generate");
    } else {
        visualization.print_some_message("Impossible game");
    }
    return 0;
}
#endif
