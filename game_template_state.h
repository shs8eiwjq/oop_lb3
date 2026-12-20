#ifndef GAME_TEMPLATE_STATE_H
#define GAME_TEMPLATE_STATE_H

enum Game_Template_State{
    NOT_STARTED = 0,
    CHOOSE_START_ABILITY,
    RUN,
    LEVEL_COMPLETED,
    WIN_GAME,
    DEFEATE,
    GENERATION_ERROR
};

#endif