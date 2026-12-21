#ifndef GAME_TEMPLATE_H
#define GAME_TEMPLATE_H
#include "ability_num.h"
#include "game_field.h"
#include "level_process.h"
#include "point.h"
#include "entity_manager.h"
#include "player_robot.h"
#include <vector>
#include "commands.h"
#include "level_loop.h"
#include "game_template_state.h"


template <class Generator_Levels, unsigned int levels_count>
class Game_Template {
    Field field;
    Entity_Manager entity_manager;
    Player_Robot player;
    unsigned int level_number;

    Generator_Levels& generator_levels;
    Level_Loop level_now;
    Game_Template_State state;

    unsigned int is_last_level() const;
    unsigned int ready_level(unsigned int next_level_number);
    void update_state_after_command();

public:
    Game_Template(Generator_Levels& set_generator_levels);

    unsigned int start_game();
    unsigned int choose_start_ability(unsigned int choice);
    void do_command(Commands command, int argument_index, Point target);

    unsigned int can_rank_up() const;
    std::vector<Ability_num> get_abilities_not_learn() const;
    std::vector<Ability_num> get_abilities_can_upgrade() const;
    unsigned int choose_rank_up(unsigned int choice);

    unsigned int start_next_level();

    Game_Template_State get_state() const;
    unsigned int get_level_number() const;
    Field& get_field();
    Player_Robot& get_player();
    Entity_Manager& get_entity_manager();
    Generator_Levels& get_generator_levels();
    unsigned int set_state_load_game(unsigned int load_level_number);
};


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::is_last_level() const {
    return levels_count != 0 && level_number >= levels_count;
}


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::ready_level(unsigned int next_level_number) {
    entity_manager.entities_clear();
    player.prepare_new_level();

    if (!generator_levels.generate_level(next_level_number, field, entity_manager, player)) {
        entity_manager.entities_clear();
        return 0;
    }

    level_number = next_level_number;
    level_now.set_level_number(level_number);
    field.update_visible(player.get_coordinates(), player.get_radius(), 1);
    return 1;
}


template <class Generator_Levels, unsigned int levels_count>
void Game_Template<Generator_Levels, levels_count>::update_state_after_command() {
    Level_process level_status = level_now.get_level_process_status();

    if (level_status == Level_process::DEFEATED) {
        state = Game_Template_State::DEFEATE;
    } else if (level_status == Level_process::WIN) {
        if (is_last_level()){
            state = Game_Template_State::WIN_GAME;
        } else {
            state = Game_Template_State::LEVEL_COMPLETED;
        }
    }
}


template <class Generator_Levels, unsigned int levels_count>
Game_Template<Generator_Levels, levels_count>::Game_Template(Generator_Levels& set_generator_levels) : field(10, 10), player(Point(0, 0), 5), level_number(0), generator_levels(set_generator_levels), level_now(field, entity_manager, player, 0), state(Game_Template_State::NOT_STARTED) {}


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::start_game() {
    if (state != Game_Template_State::NOT_STARTED) {
        return 0;
    }

    if (!ready_level(1)) {
        state = Game_Template_State::GENERATION_ERROR;
        return 0;
    }

    state = Game_Template_State::CHOOSE_START_ABILITY;
    return 1;
}


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::choose_start_ability(unsigned int choice) {
    if (state != Game_Template_State::CHOOSE_START_ABILITY) {
        return 0;
    }

    const std::vector<Ability_num> abilities_not_learn = get_abilities_not_learn();
    if (choice >= abilities_not_learn.size()) {
        return 0;
    }

    if (!player.choose_ability(abilities_not_learn[choice], field)) {
        return 0;
    }

    state = Game_Template_State::RUN;
    return 1;
}


template <class Generator_Levels, unsigned int levels_count>
void Game_Template<Generator_Levels, levels_count>::do_command(Commands command, int argument_index, Point target) {
    if (state != Game_Template_State::RUN) {
        return;
    }
    level_now.do_command(command, argument_index, target);
    update_state_after_command();
}


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::can_rank_up() const {
    return level_now.can_rank_up();
}


template <class Generator_Levels, unsigned int levels_count>
std::vector<Ability_num> Game_Template<Generator_Levels, levels_count>::get_abilities_not_learn() const {
    return player.get_ability_manager().not_learn();
}


template <class Generator_Levels, unsigned int levels_count>
std::vector<Ability_num> Game_Template<Generator_Levels, levels_count>::get_abilities_can_upgrade() const {
    return player.get_ability_manager().can_upgrade();
}


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::choose_rank_up(unsigned int choice) {
    if (!level_now.can_rank_up()) {
        return 0;
    }
    return level_now.choice_rank_up(choice);
}


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::start_next_level() {
    if (state != Game_Template_State::LEVEL_COMPLETED || is_last_level()) {
        return 0;
    }

    if (!ready_level(level_number + 1)) {
        state = Game_Template_State::GENERATION_ERROR;
        return 0;
    }

    state = Game_Template_State::RUN;
    return 1;
}


template <class Generator_Levels, unsigned int levels_count>
Game_Template_State Game_Template<Generator_Levels, levels_count>::get_state() const {
    return state;
}


template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::get_level_number() const {
    return level_number;
}


template <class Generator_Levels, unsigned int levels_count>
Field& Game_Template<Generator_Levels, levels_count>::get_field() {
    return field;
}


template <class Generator_Levels, unsigned int levels_count>
Player_Robot& Game_Template<Generator_Levels, levels_count>::get_player() {
    return player;
}

template <class Generator_Levels, unsigned int levels_count>
Entity_Manager& Game_Template<Generator_Levels, levels_count>::get_entity_manager() {
    return entity_manager;
}

template <class Generator_Levels, unsigned int levels_count>
Generator_Levels& Game_Template<Generator_Levels, levels_count>::get_generator_levels() {
    return generator_levels;
}

template <class Generator_Levels, unsigned int levels_count>
unsigned int Game_Template<Generator_Levels, levels_count>::set_state_load_game(unsigned int load_level_number) {
    if (levels_count != 0 && load_level_number > levels_count) {
        return 0;
    }
    level_number = load_level_number;
    level_now.set_level_number(level_number);
    state = Game_Template_State::RUN;
    return 1;
}

#endif