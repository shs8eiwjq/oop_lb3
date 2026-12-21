#ifndef GAME_MENU_H
#define GAME_MENU_H
#include "visualization.h"
#include "visual_file.h"
#include "visual_standard.h"
#include "read_input.h"
#include "save_class.h"
#include <string>

#define VISUAL_TEMPLATE Visual_File

class Game_Session_Manager;
class Generator_Fixed_Levels;
class Generator_Random_Levels;
template <class Generator_Levels, unsigned int levels_count>
class Game_Template;


class Game_Menu {
    Visualization<VISUAL_TEMPLATE> visualization;
    Read_Input read_input;
    Save_Class save_class;

    void delete_active_game(Save_Load_Level_Modes active_game_mode, Game_Template<Generator_Fixed_Levels, 3>*& fixed_game, Game_Template<Generator_Random_Levels, 15>*& limited_random_game, Game_Template<Generator_Random_Levels, 0>*& unlimited_random_game);
    unsigned int return_old_game(Game_Session_Manager& session_manager, Save_Load_Level_Modes active_game_mode, std::string& path, Game_Template<Generator_Fixed_Levels, 3>* fixed_game, Game_Template<Generator_Random_Levels, 15>* limited_random_game, Game_Template<Generator_Random_Levels, 0>* unlimited_random_game);

public:
    void menu_run();
};
#endif
