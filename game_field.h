#ifndef GAME_FIELD_H
#define GAME_FIELD_H
#include <vector>
#include "cell.h"
#include "point.h"

class Robot;
class Player_Robot;

class Field{
    unsigned int height;
    unsigned int width;
    std::vector<std::vector<Cell>> field;
    

public:
    Field(unsigned int set_height, unsigned int set_width);
    void robot_move(Robot* robot, Point target_point);
    unsigned int get_height() const;
    unsigned int get_width() const;
    Cell& get_cell(Point point);
    unsigned int place_factory(Point left_up, Factory* factory);
    int is_cell_inside(Point point) const;
    unsigned int place_robot(Robot* robot, Point point);
    void remove_robot(Robot* robot);
    void update_visible(Point center, unsigned int radius, unsigned int mode);

    void create_start_statuses(unsigned int status_percents);
};
#endif