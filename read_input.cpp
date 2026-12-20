#include "read_input.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <cctype>

void Read_Input::set_default(){
    command_to_key.clear();
    command_to_key[Commands::EXIT] = 'q';
    command_to_key[Commands::END_TURN] = 'e';
    command_to_key[Commands::UP] = 'w';
    command_to_key[Commands::RIGHT] = 'd';
    command_to_key[Commands::DOWN] = 's';
    command_to_key[Commands::LEFT] = 'a';
    command_to_key[Commands::ROBOT_INFO] = 'i';
    command_to_key[Commands::ABILITY] = 'f';
    command_to_key[Commands::VISUAL_SWITCH_MODE] = 'v';
    command_to_key[Commands::USE_INVENTORY_ITEM] = 'u';
    command_to_key[Commands::SAVE_GAME] = 'y';
    command_to_key[Commands::LOAD_GAME] = 'l';
}

unsigned int Read_Input::find_command_num(const std::string name_command, Commands& num_command) const{
    if (name_command == "EXIT"){
        num_command = Commands::EXIT;
        return 1;
    }
    if (name_command == "END_TURN"){
        num_command = Commands::END_TURN;
        return 1;
    }
    if (name_command == "UP"){
        num_command = Commands::UP;
        return 1;
    }
    if (name_command == "RIGHT"){
        num_command = Commands::RIGHT;
        return 1;
    }
    if (name_command == "DOWN"){
        num_command = Commands::DOWN;
        return 1;
    }
    if (name_command == "LEFT"){
        num_command = Commands::LEFT;
        return 1; 
    }
    if (name_command == "ROBOT_INFO"){
        num_command = Commands::ROBOT_INFO;
        return 1;
    }
    if (name_command == "ABILITY"){
        num_command = Commands::ABILITY;
        return 1;
    }
    if (name_command == "VISUAL_SWITCH_MODE"){
        num_command = Commands::VISUAL_SWITCH_MODE;
        return 1;
    }
    if (name_command == "USE_INVENTORY_ITEM"){
        num_command = Commands::USE_INVENTORY_ITEM;
        return 1;
    }
    if (name_command == "SAVE_GAME"){
        num_command = Commands::SAVE_GAME;
        return 1;
    }
    if (name_command == "LOAD_GAME"){
        num_command = Commands::LOAD_GAME;
        return 1;
    }

    return 0;
}

Read_Input::Read_Input(){
    set_default();
}

unsigned int Read_Input::load_from_file(std::string& path){
    std::ifstream file(path);
    if (!file){
        set_default();
        return 0;
    }

    std::map<Commands, char> temp_pairs;
    std::string name_command;
    std::string key_str;

    while (file >> name_command){
        if (!(file >> key_str) || key_str.size() != 1){
            set_default();
            return 0;
        }
        Commands num_command;
        if (!find_command_num(name_command, num_command)){
            set_default();
            return 0;
        }
        char key = (char)std::tolower((unsigned char)key_str[0]);

        if (temp_pairs.count(num_command) > 0){
            set_default();
            return 0;
        }

        for (std::pair<const Commands, char>& pair : temp_pairs){
            if (pair.second == key){
                set_default();
                return 0;
            }
        }

        temp_pairs[num_command] = key;
    }

    if (temp_pairs.size() != 12){
        set_default();
        return 0;
    }

    command_to_key = temp_pairs;
    return 1;
}

const std::map<Commands, char>& Read_Input::get_keys() const{
    return command_to_key;
}

Commands Read_Input::read_command(){
    std::string command;
    if (!(std::cin >> command)){
        if (std::cin.eof()){
            return Commands::EXIT;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return Commands::UNCORRECT_COMMAND;
    }
    if (command.size() != 1){
        return Commands::UNCORRECT_COMMAND;
    }
    char key = (char)std::tolower((unsigned char)command[0]);
    for (std::pair<const Commands, char>& pair : command_to_key){
        if (pair.second == key){
            return pair.first;
        }
    }
    return Commands::UNCORRECT_COMMAND;
}

int Read_Input::read_number(){
    int number;
    if (!(std::cin >> number)){
        if (std::cin.eof()){
            return -1;
        }
        std::cin.clear();
        skip_string();
        return 99999;
    }
    return number;
}

unsigned int Read_Input::read_point(Point& point){
    int x, y;
    if (!(std::cin >> x >> y)){
        std::cin.clear();
        skip_string();
        return 0;
    }
    point = Point(x, y);
    return 1;
}

void Read_Input::skip_string(){
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
