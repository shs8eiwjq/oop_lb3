#include "save_class.h"
#include "robot.h"
#include "robot_groups.h"
#include "factory.h"
#include "enemy_robot.h"
#include "ally_robot.h"
#include "ability_manager.h"
#include "game_field.h"
#include "cell.h"
#include <algorithm>
#include <fstream>
#include <sstream>


unsigned int Save_Class::write_robot_in_file(std::ostream& file, Robot& robot) const {
    Point point = robot.get_coordinates();
    file << "ROBOT " << robot.get_group() << " " << robot.get_health() << " " << robot.get_max_health() << " " << robot.get_attack() << " " << robot.get_energy() << " " << robot.get_max_energy() << " "
        << robot.get_xp() << " " << robot.get_xp_for_upgrade() << " " << robot.get_rank() << " " << robot.get_speed() << " " << robot.get_max_speed() << " " << point.x << " " << point.y << "\n";

    const Ability_Manager& ability_manager = robot.get_ability_manager();
    file << "ABILITIES " << ability_manager.get_ability_count() << "\n";
    for (unsigned int i = 0; i < ability_manager.get_ability_count(); i++) {
        Ability* ability = ability_manager.find_ability_index((int)i);
        if (ability == nullptr) {
            return 0;
        }
        unsigned int upgrade_count = 0;

        switch (ability->get_num_ability()) {
        case Ability_num::KICK_AROUND:
            upgrade_count = ability->get_distance() - 1;
            break;
        case Ability_num::LONG_SHOT:
            upgrade_count = ability->get_value() / 5;
            break;
        case Ability_num::HEAL:
            upgrade_count = (ability->get_value() - 25) / 10;
            break;
        case Ability_num::TELEPORTATION:
            upgrade_count = (50 - ability->get_energy_need()) / 5;
            break;
        default:
            break;
        }
        file << "ABILITY " << ability->get_num_ability() << " " << upgrade_count << "\n";
    }

    std::vector<Status_num> statuses = robot.get_nums_statuses();
    file << "STATUSES " << statuses.size() << "\n";
    for (Status_num status_num : statuses) {
        file << "STATUS " << status_num << " " << robot.get_status_value(status_num) << "\n";
    }
    file << "END_ROBOT\n";
    return file.good();
}

unsigned int Save_Class::read_robot_from_file(std::istream& file, Robot_Data& robot_data) const {
    std::string word;
    unsigned int number = 0;
    if (!(file >> word) || word != "ROBOT" || !(file >> number >> robot_data.health >> robot_data.max_health >> robot_data.attack >> robot_data.energy >> robot_data.max_energy >> robot_data.xp >> robot_data.xp_for_upgrade >> robot_data.rank >> robot_data.speed >> robot_data.max_speed >> robot_data.point.x >> robot_data.point.y)) {
        return 0;
    }
    robot_data.group = Robot_Groups(number);

    unsigned int count = 0;
    if (!(file >> word) || word != "ABILITIES" || !(file >> count) || count > 4) {
        return 0;
    }

    for (unsigned int i = 0; i < count; i++) {
        unsigned int number = 0;
        Ability_Data ability_data;
        if (!(file >> word) || word != "ABILITY" || !(file >> number >> ability_data.upgrade_count) || number > 3) {
            return 0;
        }
        ability_data.ability_num = Ability_num(number);
        robot_data.abilities.push_back(ability_data);
    }

    if (!(file >> word) || word != "STATUSES" || !(file >> count) || count > 4) {
        return 0;
    }

    for (unsigned int i = 0; i < count; i++) {
        unsigned int number = 0;
        Status_Data status_data;
        if (!(file >> word) || word != "STATUS" || !(file >> number >> status_data.value) || number > 3) {
            return 0;
        }
        status_data.status_num = Status_num(number);
        robot_data.statuses.push_back(status_data);
    }
    return (file >> word) && word == "END_ROBOT";
}

unsigned int Save_Class::read_main_game_data(std::istream& file, Main_Game_Data& main_game_data) const {
    std::string word;
    unsigned int number = 0;
    if (!(file >> word) || word != "MODE" || !(file >> number) || number > 2 || !(file >> word) || word != "LEVELS" || !(file >> main_game_data.levels_count)
        || !(file >> word) || word != "LEVEL" || !(file >> main_game_data.level_number) || !(file >> word) || word != "FIELD" || !(file >> main_game_data.height >> main_game_data.width) || main_game_data.height < 5 || main_game_data.height > 25 || main_game_data.width < 5 || main_game_data.width > 25) {
        return 0;
    }
    main_game_data.game_mode = Save_Load_Level_Modes(number);

    unsigned int cell_count = 0;
    if (!(file >> word) || word != "CELLS" || !(file >> cell_count) || cell_count != main_game_data.height * main_game_data.width) {
        return 0;
    }

    main_game_data.cells.resize(cell_count);
    std::vector<unsigned int> cell_is_read(cell_count, 0);
    for (unsigned int i = 0; i < cell_count; i++) {

        unsigned int x = 0, y = 0, visible = 0, explored = 0, status_count = 0;
        int passability = 0;
        if (!(file >> word) || word != "CELL" || !(file >> x >> y >> passability >> visible >> explored >> status_count) || x >= main_game_data.height || y >= main_game_data.width || status_count > 2){
            return 0;
        }

        unsigned int cell_index = x * main_game_data.width + y;
        if (cell_is_read[cell_index] == 1) {
            return 0;
        }
        cell_is_read[cell_index] = 1;

        Cell_Data& cell_data = main_game_data.cells[cell_index];
        cell_data.passability = passability;
        cell_data.visible = visible;
        cell_data.explored = explored;
        for (unsigned int i = 0; i < status_count; i++) {
            unsigned int number = 0;
            if (!(file >> word) || word != "CELL_STATUS" || !(file >> number) || number > 4) {
                return 0;
            }
            cell_data.statuses.push_back(Status_num(number));
        }
    }

    unsigned int factory_count = 0;
    if (!(file >> word) || word != "FACTORIES" || !(file >> factory_count) || factory_count > cell_count) {
        return 0;
    }

    for (unsigned int i = 0; i < factory_count; i++) {
        Factory_Data factory_data;
        if (!(file >> word) || word != "FACTORY" || !(file >> factory_data.point.x >> factory_data.point.y >> factory_data.period >> factory_data.moves_until_create >> factory_data.rank)){
            return 0;
        }
        main_game_data.factories.push_back(factory_data);
    }

    if (!(file >> word) || word != "PLAYER" || !read_robot_from_file(file, main_game_data.player)) {
        return 0;
    }

    unsigned int item_count = 0;
    if (!(file >> word) || word != "PLAYER_DATA" || !(file >> main_game_data.player_upgrades >> main_game_data.player_bonus_attack_turns >> item_count)){
        return 0;
    }

    for (unsigned int i = 0; i < item_count; i++) {
        unsigned int number = 0;
        if (!(file >> word) || word != "ITEM" || !(file >> number) || number > 2) {
            return 0;
        }
        main_game_data.player_items.push_back(Item_num(number));
    }

    unsigned int enemy_count = 0;
    if (!(file >> word) || word != "ENEMIES" || !(file >> enemy_count)) {
        return 0;
    }

    for (unsigned int i = 0; i < enemy_count; i++) {
        Robot_Data robot_data;
        if (!read_robot_from_file(file, robot_data)) {
            return 0;
        }
        main_game_data.enemies.push_back(robot_data);
    }

    unsigned int teammates_count = 0;
    if (!(file >> word) || word != "TEAMMATES" || !(file >> teammates_count)) {
        return 0;
    }

    for (unsigned int index = 0; index < teammates_count; index++) {
        Robot_Data robot_data;
        if (!read_robot_from_file(file, robot_data)) {
            return 0;
        }
        main_game_data.teammates.push_back(robot_data);
    }

    return (file >> word) && word == "END_SAVE";
}


unsigned int Save_Class::read_save_by_number(std::string path, unsigned int save_number, Main_Game_Data& main_game_data) const {
    std::ifstream file(path);
    std::string word;
    unsigned int save_count = 0, current_number = 0;
    if (!(file >> save_count) || save_number == 0 || save_number > save_count) {
        return 0;
    }

    for (unsigned int numb = 1; numb <= save_number; numb++) {
        if (!(file >> word) || word != "Game_Save" || !(file >> current_number) || current_number != numb) {
            return 0;
        }
        if (numb < save_number) {
            do {
                if (!(file >> word)) {
                    return 0;
                }
            } while (word != "END_SAVE");
        } else {
            return read_main_game_data(file, main_game_data);
        }
    }
    return 0;
}


unsigned int Save_Class::check_robot_save(Robot_Data& robot_data, Robot_Groups group) const{
    if (robot_data.group != group || robot_data.rank == 0 || robot_data.xp_for_upgrade == 0 || robot_data.xp >= robot_data.xp_for_upgrade || robot_data.health == 0 || robot_data.health > robot_data.max_health
        || robot_data.attack == 0 || robot_data.energy > robot_data.max_energy || robot_data.speed > robot_data.max_speed || robot_data.abilities.size() > 4 || robot_data.statuses.size() > 4) {
        return 0;
    }

    unsigned int is_use_abilities[4] = {0, 0, 0, 0};
    for (Ability_Data& ability : robot_data.abilities) {
        unsigned int number = (unsigned int)ability.ability_num;
        if (number > 3 || is_use_abilities[number]) {
            return 0;
        }
        is_use_abilities[number] = 1;
    }

    unsigned int is_use_statuses[4] = {0, 0, 0, 0};
    for (Status_Data& status : robot_data.statuses) {
        unsigned int number = (unsigned int)status.status_num;
        if (number > 3 || is_use_statuses[number] || status.value == 0 || (status.status_num == Status_num::OVERLOAD && status.value != 1)) {
            return 0;
        }
        is_use_statuses[number] = 1;
    }
    return 1;
}


unsigned int Save_Class::check_main_game_data(Main_Game_Data& main_game_data, Save_Load_Level_Modes mode, unsigned int levels_count) const {
    if (main_game_data.game_mode != mode || main_game_data.levels_count != levels_count || main_game_data.level_number == 0 || (main_game_data.levels_count != 0 && main_game_data.level_number > main_game_data.levels_count) || main_game_data.height < 5 || main_game_data.height > 25 || main_game_data.width < 5 || main_game_data.width > 25
        || main_game_data.cells.size() != main_game_data.height * main_game_data.width || !check_robot_save(main_game_data.player, Robot_Groups::PLAYER) || main_game_data.player.abilities.empty() || main_game_data.player.abilities.size() > 4) {
        return 0;
    }

    for (Item_num item : main_game_data.player_items) {
        if (item > 2) {
            return 0;
        }
    }

    for (Robot_Data& enemy : main_game_data.enemies) {
        if (!check_robot_save(enemy, Robot_Groups::ENEMY) || enemy.abilities.size() != 1 || (enemy.abilities[0].ability_num != Ability_num::HEAL && enemy.abilities[0].ability_num != Ability_num::TELEPORTATION)) {
            return 0;
        }
    }
    for (Robot_Data& teammate : main_game_data.teammates) {
        if (!check_robot_save(teammate, Robot_Groups::ALLY) || teammate.abilities.size() != 0) {
            return 0;
        }
    }

    std::vector<unsigned int> factory_cells(main_game_data.cells.size());

    for (Factory_Data& factory : main_game_data.factories) {
        if (factory.point.x < 0 || factory.point.y < 0 || factory.point.x + 1 >= main_game_data.height || factory.point.y + 1 >= main_game_data.width || factory.period == 0 || factory.moves_until_create > factory.period || factory.rank == 0) {
            return 0;
        }
        for (int x = factory.point.x; x <= factory.point.x + 1; x++) {
            for (int y = factory.point.y; y <= factory.point.y + 1; y++) {
                unsigned int index = x * main_game_data.width + y;
                if (factory_cells[index] == 1 || main_game_data.cells[index].passability != 0 || main_game_data.cells[index].statuses.size() != 0) {
                    return 0;
                }
                factory_cells[index] = 1;
            }
        }
    }

    for (unsigned int i = 0; i < main_game_data.cells.size(); i++) {
        Cell_Data& cell = main_game_data.cells[i];
        if (cell.passability < 0 || cell.passability > 9 || cell.visible > 1 || cell.explored > 1 || (cell.explored && cell.passability > 0) || cell.statuses.size() > 2 || (cell.passability == 0 && factory_cells[i] == 0 && cell.statuses.size() != 0)) {
            return 0;
        }
        unsigned int is_use_statuses[5] = {};
        for (Status_num status : cell.statuses) {
            if (status > 4 || is_use_statuses[status]) {
                return 0;
            }
            is_use_statuses[status] = 1;
        }
    }

    std::vector<unsigned char> is_robot_here(main_game_data.cells.size());

    std::vector<Robot_Data*> robots = {&main_game_data.player};
    for (Robot_Data& enemy : main_game_data.enemies) {
        robots.push_back(&enemy);
    }
    for (Robot_Data& teammate : main_game_data.teammates) {
        robots.push_back(&teammate);
    }


    for (Robot_Data* robot : robots) {
        if (robot->point.x < 0 || robot->point.y < 0 || robot->point.x >= main_game_data.height || robot->point.y >= main_game_data.width) {
            return 0;
        }
        unsigned int index = robot->point.x * main_game_data.width + robot->point.y;
        if (is_robot_here[index] || factory_cells[index] || main_game_data.cells[index].passability == 0) {
            return 0;
        }
        is_robot_here[index] = 1;
    }
    return 1;
}


unsigned int Save_Class::load_robot_state(Robot& robot, Robot_Data& robot_data, Field& field, Main_Game_Data& main_game_data, Player_Robot* player) const{
    if (player != nullptr){
        if (robot_data.abilities.empty() || !player->choose_ability(robot_data.abilities[0].ability_num, field)) {
            return 0;
        }
    }

    while (robot.get_rank() < robot_data.rank) {
        robot.up_rank();
    }

    if (robot.get_rank() != robot_data.rank || robot.get_xp_for_upgrade() != robot_data.xp_for_upgrade || robot.get_max_health() != robot_data.max_health || robot.get_max_energy() != robot_data.max_energy || robot.get_max_speed() != robot_data.max_speed) {
        return 0;
    }

    robot.change_xp(robot_data.xp);

    for (unsigned int i = 0; i < robot_data.abilities.size(); i++) {
        Ability_Data& ability_data = robot_data.abilities[i];
        if (player != nullptr) {
            if (i != 0 && !player->choose_ability(ability_data.ability_num, field)) {
                return 0;
            }

            for (unsigned int up = 0; up < ability_data.upgrade_count; up++) {
                if (!player->choose_upgrade_ability(ability_data.ability_num)) {
                    return 0;
                }
            }

        } else {
            Ability* ability = robot.get_ability_manager().find_ability(ability_data.ability_num);
            if (ability == nullptr) {
                return 0;
            }
        }
    }

    if (player != nullptr) {
        while (player->get_turns_bonus_attack() < main_game_data.player_bonus_attack_turns) {
            player->add_item(Item_num::ATTACK_ITEM);
            player->use_item(Item_num::ATTACK_ITEM);
        }
        while (player->get_turns_bonus_attack() > main_game_data.player_bonus_attack_turns) {
            player->end_turn();
        }
        for (Item_num item : main_game_data.player_items) {
            player->add_item(item);
        }
    }

    robot.change_health((int)robot_data.health - (int)robot.get_health());
    robot.change_attack((int)robot_data.attack - (int)robot.get_attack());
    robot.change_energy((int)robot_data.energy - (int)robot.get_energy());
    robot.change_speed((int)robot_data.speed - (int)robot.get_speed());

    for (Status_Data& status : robot_data.statuses) {
        robot.add_status(status.status_num, status.value);
    }

    return field.place_robot(&robot, robot_data.point);
}




unsigned int Save_Class::load_all_game_state(Main_Game_Data& main_game_data, Field& field, Entity_Manager& entity_manager, Player_Robot& player) const {
    entity_manager.entities_clear();

    field = Field(main_game_data.height, main_game_data.width);
    std::vector<unsigned int> factory_cells(main_game_data.cells.size());

    for (Factory_Data& factory : main_game_data.factories) {
        for (int x = factory.point.x; x <= factory.point.x + 1; x++) {
            for (int y = factory.point.y; y <= factory.point.y + 1; y++) {
                factory_cells[x * main_game_data.width + y] = 1;
            }
        }
    }
    for (unsigned int i = 0; i < main_game_data.cells.size(); i++) {
        if (factory_cells[i]){
            field.get_cell(Point(i / main_game_data.width, i % main_game_data.width)) = Cell(1);
        } else{
            field.get_cell(Point(i / main_game_data.width, i % main_game_data.width)) = Cell(main_game_data.cells[i].passability);
        }
    }

    for (Factory_Data& factory : main_game_data.factories) {
        if (!entity_manager.create_factory(factory.point, factory.period, factory.rank, field)) {
            return 0;
        }
        Factory* created_factory = field.get_cell(factory.point).get_factory();
        for (unsigned int i = factory.moves_until_create; i < factory.period; i++) {
            created_factory->reduction_moves(field, entity_manager);
        }
    }

    player = Player_Robot(Point(0, 0), 5);

    if (!load_robot_state(player, main_game_data.player, field, main_game_data, &player)) {
        return 0;
    }

    for (Robot_Data& robot_data : main_game_data.enemies) {
        Enemy_Robot* enemy = new Enemy_Robot(robot_data.point, field, 1, robot_data.abilities[0].ability_num);
        if (!load_robot_state(*enemy, robot_data, field, main_game_data, nullptr)) {
            delete enemy;
            return 0;
        }
        entity_manager.add_enemy(enemy);
    }

    for (Robot_Data& robot_data : main_game_data.teammates) {
        Ally_Robot* teammate = new Ally_Robot(robot_data.point);
        if (!load_robot_state(*teammate, robot_data, field, main_game_data, nullptr)) {
            delete teammate;
            return 0;
        }
        entity_manager.add_teammate(teammate);
    }

    for (unsigned int i = 0; i < main_game_data.cells.size(); i++) {
        Cell& cell = field.get_cell(Point(i / main_game_data.width, i % main_game_data.width));
        for (Status_num status : main_game_data.cells[i].statuses) {
            cell.add_status(status);
        }
        cell.change_visible(main_game_data.cells[i].explored || main_game_data.cells[i].visible);
        cell.change_visible(main_game_data.cells[i].visible);
    }
    return 1;
}


unsigned int Save_Class::get_save_count(std::string path, unsigned int& save_count) const {
    std::ifstream file(path);
    std::string line;

    if (std::getline(file, line)) {
        std::istringstream number(line);
        if (number >> save_count && number.eof()) {
            return 1;
        }
    }

    file.close();

    std::ofstream new_file(path);
    if (!new_file.is_open()) {
        return 0;
    }

    save_count = 0;
    new_file << "0\n";

    return new_file.good();
}


unsigned int Save_Class::get_save_info(std::string path, unsigned int save_number, Save_Load_Level_Modes& game_mode, unsigned int& levels_count) const {
    Main_Game_Data data;
    if (!read_save_by_number(path, save_number, data) || !check_main_game_data(data, data.game_mode, data.levels_count)) {
        return 0;
    }
    game_mode = data.game_mode;
    levels_count = data.levels_count;
    return 1;
}


unsigned int Save_Class::save_game(std::string path, Field& field, Player_Robot& player, unsigned int level_number, Save_Load_Level_Modes game_mode, unsigned int levels_count, unsigned int& saved_number) {
    unsigned int save_count = 0;
    if (!get_save_count(path, save_count)) {
        return 0;
    }

    std::ostringstream file;
    file << "MODE " << game_mode << "\n";
    file << "LEVELS " << levels_count << "\n";
    file << "LEVEL " << level_number << "\n";
    file << "FIELD " << field.get_height() << " " << field.get_width() << "\n";
    file << "CELLS " << field.get_height() * field.get_width() << "\n";
    for (unsigned int x = 0; x < field.get_height(); x++) {
        for (unsigned int y = 0; y < field.get_width(); y++) {
            Cell& cell = field.get_cell(Point(x, y));
            std::vector<Status_num> statuses = cell.get_nums_statuses();
            file << "CELL " << x << " " << y << " " << cell.get_passability() << " " << cell.get_visible() << " " << cell.get_explored() << " " << statuses.size() << "\n";
            for (Status_num status : statuses) {
                file << "CELL_STATUS " << status << "\n";
            }
        }
    }

    std::vector<Factory*> seen_factories;
    std::vector<Factory_Data> factories;
    for (unsigned int x = 0; x < field.get_height(); x++) {
        for (unsigned int y = 0; y < field.get_width(); y++) {
            Factory* factory = field.get_cell(Point(x, y)).get_factory();
            if (factory != nullptr && std::find(seen_factories.begin(), seen_factories.end(), factory) == seen_factories.end()) {
                Factory_Data factory_data;
                factory_data.point = Point(x, y);
                factory_data.period = factory->get_period();
                factory_data.moves_until_create = factory->get_moves_until_create();
                factory_data.rank = factory->get_robots_rank();
                factories.push_back(factory_data);
                seen_factories.push_back(factory);
            }
        }
    }
    file << "FACTORIES " << factories.size() << "\n";
    for (Factory_Data& factory_data : factories) {
        file << "FACTORY " << factory_data.point.x << " " << factory_data.point.y << " " << factory_data.period << " " << factory_data.moves_until_create << " " << factory_data.rank << "\n";
    }

    file << "PLAYER\n";
    if (!write_robot_in_file(file, player)) {
        return 0;
    }
    std::vector<Item_num> items = player.get_items();
    file << "PLAYER_DATA " << player.get_count_upgrade() << " " << player.get_turns_bonus_attack() << " " << items.size() << "\n";
    for (Item_num item : items) {
        file << "ITEM " << item << "\n";
    }

    std::vector<Robot*> enemies;
    std::vector<Robot*> teammates;
    for (unsigned int x = 0; x < field.get_height(); x++) {
        for (unsigned int y = 0; y < field.get_width(); y++) {
            Robot* robot = field.get_cell(Point(x, y)).get_robot();
            if (robot == nullptr || robot == &player) {
                continue;
            }
            if (robot->get_group() == Robot_Groups::ENEMY) {
                enemies.push_back(robot);
            } else if (robot->get_group() == Robot_Groups::ALLY) {
                teammates.push_back(robot);
            }
        }
    }

    file << "ENEMIES " << enemies.size() << "\n";
    for (Robot* enemy : enemies) {
        if (!write_robot_in_file(file, *enemy)) {
            return 0;
        }
    }
    file << "TEAMMATES " << teammates.size() << "\n";
    for (Robot* teammate : teammates) {
        if (!write_robot_in_file(file, *teammate)) {
            return 0;
        }
    }
    file << "END_SAVE\n";
    if (!file.good()) {
        return 0;
    }


    std::ifstream old_file(path);
    if (!old_file.is_open()) {
        return 0;
    }

    std::string line, last_saves;
    std::getline(old_file, line);

    while (std::getline(old_file, line)) {
        last_saves += line + "\n";
    }
    old_file.close();


    std::ofstream new_file(path);
    if (!new_file.is_open()) {
        return 0;
    }

    new_file << save_count + 1 << "\n" << last_saves << "Game_Save " << save_count + 1 << "\n" << file.str();

    new_file.close();
    if (!new_file.good()) {
        return 0;
    }

    saved_number = save_count + 1;
    return 1;

}


unsigned int Save_Class::load_game(std::string path, unsigned int save_number, Field& field, Entity_Manager& entity_manager, Player_Robot& player, Save_Load_Level_Modes game_mode, unsigned int levels_count, unsigned int& loaded_level) {
    Main_Game_Data data;
    if (!read_save_by_number(path, save_number, data) || !check_main_game_data(data, game_mode, levels_count)) {
        return 0;
    }

    if (!load_all_game_state(data, field, entity_manager, player)) {
        return 0;
    }
    loaded_level = data.level_number;
    return 1;
}
