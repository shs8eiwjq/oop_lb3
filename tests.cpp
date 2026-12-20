#include <cassert>
#include <iostream>
#include <cstdio>
#include <string>
#include "point.h"
#include "ability_num.h"
#include "commands.h"
#include "game_template_state.h"
#include "level_process.h"
#include "save_load_level_modes.h"
#include "visualization_modes.h"
#include "game_field.h"
#include "entity_manager.h"
#include "player_robot.h"
#include "level_loop.h"
#include "generator_random_level.h"
#include "generator_fixed_level.h"
#include "game_template.h"
#include "read_input.h"
#include "visual_standard.h"
#include "visual_file.h"
#include "visualization.h"
#include "save_class.h"
#include "game_session_manager.h"

void test_generator_random_levels() {
    Field field(10, 10);
    Entity_Manager entity_manager;
    Player_Robot player(Point(0, 0), 3);
    Generator_Random_Levels generator;

    assert(generator.generate_level(1, field, entity_manager, player) == 1);
    assert(field.get_height() > 0 && field.get_width() > 0);
    std::cout << "Generator_Random_Levels test passed\n";
}

void test_generator_fixed_levels() {
    Field field(10, 10);
    Entity_Manager entity_manager;
    Player_Robot player(Point(0, 0), 3);

    Generator_Fixed_Levels bad_gen("no_such_file.txt");
    assert(bad_gen.generate_level(1, field, entity_manager, player) == 0);

    Generator_Fixed_Levels good_gen("fixed_levels.txt");
    assert(good_gen.generate_level(1, field, entity_manager, player) == 1);
    std::cout << "Generator_Fixed_Levels test passed\n";
}

void test_level_loop() {
    Field field(10, 10);
    Entity_Manager entity_manager;
    Player_Robot player(Point(2, 2), 3);
    field.place_robot(&player, Point(2, 2));
    entity_manager.create_enemy(Point(5, 5), 1, field);

    Level_Loop level_loop(field, entity_manager, player, 1);
    assert(level_loop.get_level_number() == 1);
    level_loop.set_level_number(2);
    assert(level_loop.get_level_number() == 2);

    level_loop.do_command(Commands::END_TURN, 0, Point(0, 0));
    assert(level_loop.get_level_process_status() == Level_process::CONTINUE);
    std::cout << "Level_Loop test passed\n";
}


void test_game_template() {
    Generator_Random_Levels generator;
    Game_Template<Generator_Random_Levels, 3> game(generator);

    assert(game.get_state() == Game_Template_State::NOT_STARTED);
    assert(game.start_game() == 1);
    assert(game.get_state() == Game_Template_State::CHOOSE_START_ABILITY);
    assert(game.get_level_number() == 1);

    assert(game.choose_start_ability(0) == 1);
    assert(game.get_state() == Game_Template_State::RUN);

    game.do_command(Commands::END_TURN, 0, Point(0, 0));
    assert(game.get_state() == Game_Template_State::RUN);
    std::cout << "Game_Template test passed\n";
}

void test_read_input() {
    Read_Input read_input;
    assert(!read_input.get_keys().empty());

    std::string bad_path = "wrong_keys_file.txt";
    assert(read_input.load_from_file(bad_path) == 0);
    assert(!read_input.get_keys().empty());

    std::string valid_path = "keys_list.txt";
    read_input.load_from_file(valid_path);
    assert(!read_input.get_keys().empty());
    std::cout << "Read_Input test passed\n";
}

void test_visualization() {
    Visual_Standard v_std;
    assert(!v_std.get_player_visual(Visualization_modes::STANDARD).second.empty());

    Visual_File v_file;
    assert(!v_file.get_enemy_visual(Visualization_modes::STANDARD).second.empty());

    Visualization<Visual_Standard> vis_std;
    assert(vis_std.get_ability_name(Ability_num::HEAL) == "Heal");
    assert(!vis_std.get_command_name(Commands::UP).empty());
    vis_std.switch_visual_mode();

    Visualization<Visual_File> vis_file;
    assert(vis_file.get_ability_name(Ability_num::HEAL) == "Heal");
    std::cout << "Visualization test passed\n";
}

void test_save_class() {
    Generator_Random_Levels generator;
    Game_Template<Generator_Random_Levels, 3> game(generator);
    assert(game.start_game() == 1);
    assert(game.choose_start_ability(0) == 1);

    Save_Class save_class;
    std::string temp_file = "test_save_temp.txt";
    std::remove(temp_file.c_str());

    unsigned int saved_num = 0;
    assert(save_class.save_game(temp_file, game.get_field(), game.get_player(), game.get_level_number(), Save_Load_Level_Modes::SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE, 3, saved_num) == 1);
    assert(saved_num == 1);

    unsigned int save_count = 0;
    assert(save_class.get_save_count(temp_file, save_count) == 1);
    assert(save_count == 1);

    Save_Load_Level_Modes loaded_mode;
    unsigned int loaded_levels_count = 0;
    assert(save_class.get_save_info(temp_file, 1, loaded_mode, loaded_levels_count) == 1);
    assert(loaded_mode == Save_Load_Level_Modes::SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE);
    assert(loaded_levels_count == 3);

    Field loaded_field(1, 1);
    Entity_Manager loaded_em;
    Player_Robot loaded_player(Point(0, 0), 3);
    unsigned int loaded_level = 0;
    assert(save_class.load_game(temp_file, 1, loaded_field, loaded_em, loaded_player, Save_Load_Level_Modes::SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE, 3, loaded_level) == 1);
    assert(loaded_level == 1);

    std::remove(temp_file.c_str());
    std::cout << "Save_Class test passed\n";
}


void test_game_session_manager() {
    Read_Input read_input;
    Visualization<VISUAL_TEMPLATE> visualization;
    Save_Class save_class;

    Game_Session_Manager session_manager(read_input, visualization, save_class);
    assert(session_manager.get_need_save_number() == 0);
    session_manager.load_keys("keys_list.txt");

    Generator_Random_Levels generator;
    Game_Template<Generator_Random_Levels, 3> game(generator);

    std::string temp_file = "test_session_save_temp.txt";
    std::remove(temp_file.c_str());
    unsigned int saved_num = 0;

    assert(session_manager.save_game_session(game, Save_Load_Level_Modes::SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE, temp_file, saved_num) == 0);

    game.start_game();
    game.choose_start_ability(0);
    assert(session_manager.save_game_session(game, Save_Load_Level_Modes::SAVE_LOAD_LIMITED_RANDOM_LEVELS_MODE, temp_file, saved_num) == 1);

    std::remove(temp_file.c_str());
    std::cout << "Game_Session_Manager test passed\n";
}

int main() {
    test_generator_random_levels();
    test_generator_fixed_levels();
    test_level_loop();
    test_game_template();
    test_read_input();
    test_visualization();
    test_save_class();
    test_game_session_manager();

    std::cout << "All tests passed\n";
    return 0;
}
