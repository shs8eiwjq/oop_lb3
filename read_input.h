#ifndef READ_INPUT_H
#define READ_INPUT_H
#include <string>
#include <map>
#include "commands.h"
#include "point.h"

class Read_Input{
    std::map<Commands, char> command_to_key;

    void set_default();
    unsigned int find_command_num(const std::string name_command, Commands& num_command) const;

public:
    Read_Input();
    unsigned int load_from_file(std::string& path);
    const std::map<Commands, char>& get_keys() const;
    Commands read_command();
    int read_number();
    unsigned int read_point(Point& point);
    void skip_string();
};
#endif