#ifndef COMMANDS_H
#define COMMANDS_H

enum Commands{
    EXIT = -1,
    END_TURN,
    UP,
    RIGHT,
    DOWN,
    LEFT,
    ROBOT_INFO,
    ABILITY,
    VISUAL_SWITCH_MODE,
    USE_INVENTORY_ITEM,
    SAVE_GAME,
    LOAD_GAME,
    UNCORRECT_COMMAND = 99999
};

#endif