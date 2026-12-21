#include "game_menu.h"
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(std::time(nullptr));
    Game_Menu game_menu;
    game_menu.menu_run();
    return 0;
}
