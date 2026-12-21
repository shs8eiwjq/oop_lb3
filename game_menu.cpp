#include "game_menu.h"
#include "game_session_manager.h"
#include "commands_menu.h"
#include "generator_fixed_level.h"
#include "generator_random_level.h"
#include "game_template.h"

void Game_Menu::delete_active_game(Save_Load_Level_Modes active_game_mode, Game_Template<Generator_Fixed_Levels, 3>*& fixed_game, Game_Template<Generator_Random_Levels, 15>*& limited_random_game, Game_Template<Generator_Random_Levels, 0>*& unlimited_random_game) {
    if (active_game_mode == SAVE_LOAD_FIXED_LEVELS_MODE) {
        delete fixed_game;
        fixed_game = nullptr;
    } else if (active_game_mode == SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE) {
        delete limited_random_game;
        limited_random_game = nullptr;
    } else {
        delete unlimited_random_game;
        unlimited_random_game = nullptr;
    }
}

unsigned int Game_Menu::return_old_game(Game_Session_Manager& session_manager, Save_Load_Level_Modes active_game_mode, std::string& path, Game_Template<Generator_Fixed_Levels, 3>* fixed_game, Game_Template<Generator_Random_Levels, 15>* limited_random_game, Game_Template<Generator_Random_Levels, 0>* unlimited_random_game) {
    if (active_game_mode == SAVE_LOAD_FIXED_LEVELS_MODE && fixed_game != nullptr) {
        return session_manager.start_game_session(*fixed_game, active_game_mode, path, 2);
    }
    if (active_game_mode == SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE && limited_random_game != nullptr) {
        return session_manager.start_game_session(*limited_random_game, active_game_mode, path, 2);
    }
    if (active_game_mode == SAVE_LOAD_UNLIMITED_RANDOM_LEVELS_MODE && unlimited_random_game != nullptr) {
        return session_manager.start_game_session(*unlimited_random_game, active_game_mode, path, 2);
    }
    return 0;
}

void Game_Menu::menu_run() {
    Game_Session_Manager session_manager(read_input, visualization, save_class);
    std::string path = "save_file.txt";
    Generator_Fixed_Levels fixed_generator("fixed_levels.txt");
    Generator_Random_Levels random_generator;

    Game_Template<Generator_Fixed_Levels, 3>* fixed_game = nullptr;
    Game_Template<Generator_Random_Levels, 15>* limited_random_game = nullptr;
    Game_Template<Generator_Random_Levels, 0>* unlimited_random_game = nullptr;

    Save_Load_Level_Modes active_game_mode = SAVE_LOAD_FIXED_LEVELS_MODE;

    if (!session_manager.load_keys("keys_list.txt")) {
        session_manager.print_set_default_keys();
    }

    int command = 0;
    while (command != Commands_Menu::EXIT_MENU) {
        session_manager.print_menu();
        command = session_manager.read_menu_command();

        unsigned int load_need = 0;
        unsigned int need_save_number = 0;
        unsigned int session_result = 0;

        if (command == Commands_Menu::FIXED_LEVELS) {
            fixed_game = new Game_Template<Generator_Fixed_Levels, 3>(fixed_generator);
            active_game_mode = SAVE_LOAD_FIXED_LEVELS_MODE;
            session_result = session_manager.start_game_session(*fixed_game, active_game_mode, path);
            if (session_result == 2) { // need load
                need_save_number = session_manager.get_need_save_number();
                load_need = 1;
            } else {
                delete_active_game(active_game_mode, fixed_game, limited_random_game, unlimited_random_game);
            }

        } else if (command == Commands_Menu::LIMITED_RANDOM_LEVELS) {
            limited_random_game = new Game_Template<Generator_Random_Levels, 15>(random_generator);
            active_game_mode = SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE;
            session_result = session_manager.start_game_session(*limited_random_game, active_game_mode, path);
            if (session_result == 2) { // need load
                need_save_number = session_manager.get_need_save_number();
                load_need = 1;
            } else {
                delete_active_game(active_game_mode, fixed_game, limited_random_game, unlimited_random_game);
            }

        } else if (command == Commands_Menu::UNLIMITED_RANDOM_LEVELS) {
            unlimited_random_game = new Game_Template<Generator_Random_Levels, 0>(random_generator);
            active_game_mode = SAVE_LOAD_UNLIMITED_RANDOM_LEVELS_MODE;
            session_result = session_manager.start_game_session(*unlimited_random_game, active_game_mode, path);
            if (session_result == 2) { // need load
                need_save_number = session_manager.get_need_save_number();
                load_need = 1;
            } else {
                delete_active_game(active_game_mode, fixed_game, limited_random_game, unlimited_random_game);
            }

        } else if (command == Commands_Menu::LOAD_GAME_MENU) {
            unsigned int save_count = 0;
            if (!save_class.get_save_count(path, save_count) || save_count == 0) {
                visualization.print_some_message("No save game");
                continue;
            }

            visualization.print_some_message("Choose save: 1 - " + std::to_string(save_count));
            unsigned int save_number = session_manager.read_menu_command();
            if (save_number <= 0 || save_number > save_count) {
                visualization.print_some_message("Incorrect save");
                continue;
            }
            need_save_number = save_number;
            load_need = 1;
        }

        while (load_need) {
            load_need = 0;
            unsigned int load_failed = 0;
            Save_Load_Level_Modes load_game_mode = SAVE_LOAD_FIXED_LEVELS_MODE;
            unsigned int load_levels_count = 0;

            if (!save_class.get_save_info(path, need_save_number, load_game_mode, load_levels_count)) {
                load_failed = 1;

            } else if (load_game_mode == SAVE_LOAD_FIXED_LEVELS_MODE && load_levels_count == 3) {
                Game_Template<Generator_Fixed_Levels, 3>* load_game = new Game_Template<Generator_Fixed_Levels, 3>(fixed_generator);
                session_result = session_manager.start_game_session(*load_game, SAVE_LOAD_FIXED_LEVELS_MODE, path, 1, need_save_number);
                if (session_result == 1) {
                    delete load_game;
                    load_failed = 1;
                } else {
                    delete_active_game(active_game_mode, fixed_game, limited_random_game, unlimited_random_game);
                    if (session_result == 2) {
                        fixed_game = load_game;
                        active_game_mode = SAVE_LOAD_FIXED_LEVELS_MODE;
                        need_save_number = session_manager.get_need_save_number();
                        load_need = 1;
                    } else {
                        delete load_game;
                    }
                }


            } else if (load_game_mode == SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE && load_levels_count == 15) {
                Game_Template<Generator_Random_Levels, 15>* load_game = new Game_Template<Generator_Random_Levels, 15>(random_generator);
                session_result = session_manager.start_game_session(*load_game, SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE, path, 1, need_save_number);

                if (session_result == 1) {
                    delete load_game;
                    load_failed = 1;
                } else {
                    delete_active_game(active_game_mode, fixed_game, limited_random_game, unlimited_random_game);
                    if (session_result == 2) {
                        limited_random_game = load_game;
                        active_game_mode = SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE;
                        need_save_number = session_manager.get_need_save_number();
                        load_need = 1;
                    } else {
                        delete load_game;
                    }
                }


            } else if (load_game_mode == SAVE_LOAD_UNLIMITED_RANDOM_LEVELS_MODE && load_levels_count == 0) {
                Game_Template<Generator_Random_Levels, 0>* load_game = new Game_Template<Generator_Random_Levels, 0>(random_generator);
                session_result = session_manager.start_game_session(*load_game, SAVE_LOAD_UNLIMITED_RANDOM_LEVELS_MODE, path, 1, need_save_number);

                if (session_result == 1) {
                    delete load_game;
                    load_failed = 1;
                } else {
                    delete_active_game(active_game_mode, fixed_game, limited_random_game, unlimited_random_game);
                    if (session_result == 2) {
                        unlimited_random_game = load_game;
                        active_game_mode = SAVE_LOAD_UNLIMITED_RANDOM_LEVELS_MODE;
                        need_save_number = session_manager.get_need_save_number();
                        load_need = 1;
                    } else {
                        delete load_game;
                    }
                }
            } else {
                load_failed = 1;
            }

            if (load_failed) {
                visualization.print_some_message("Impossible load");
                session_result = return_old_game(session_manager, active_game_mode, path, fixed_game, limited_random_game, unlimited_random_game);
                if (session_result == 2) {
                    need_save_number = session_manager.get_need_save_number();
                    load_need = 1;
                } else {
                    delete_active_game(active_game_mode, fixed_game, limited_random_game, unlimited_random_game);
                }
            }
        }
    }

    delete fixed_game;
    delete limited_random_game;
    delete unlimited_random_game;
}
