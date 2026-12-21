#ifndef CELL_H
#define CELL_H
#include "status_num.h"

class Robot;
class Factory;

class Cell{
    int passability;
    Robot* robot_in_cell;
    unsigned int is_visible;
    unsigned int is_explored;
    Factory* factory_in_cell;

    std::vector<Status_num> statuses;

public:
    Cell(int set_passability);
    int cell_state() const;
    Robot* get_robot() const;
    void set_robot(Robot* robot);
    unsigned int get_visible() const;
    unsigned int get_explored() const;
    void change_visible(unsigned int visible);
    Factory* get_factory() const;
    void set_factory(Factory* factory);

    unsigned int return_status_points(Status_num status_num) const;
    unsigned int add_status(Status_num status_num);
    std::vector<Status_num> get_nums_statuses() const;
    void use_status(Robot& robot);

    int get_passability() const;
};
#endif