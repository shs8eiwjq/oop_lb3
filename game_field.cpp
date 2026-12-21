#include "game_field.h"
#include "cell.h"
#include "robot.h"
#include "player_robot.h"
#include "entity_manager.h"
#include <algorithm>
#include <stdexcept>

Field::Field(unsigned int set_height, unsigned int set_width){
    set_height = std::max((int)set_height, 5);
    set_height = std::min((int)set_height, 25);

    set_width = std::max((int)set_width, 5);
    set_width = std::min((int)set_width, 25);

    height = set_height;
    width = set_width;

    for (unsigned int i = 0; i < height; i++) {
        std::vector<Cell> row;
        for (unsigned int j = 0; j < width; j++) {
            row.push_back(Cell(1));
        }
        field.push_back(row);
    }
}

void Field::robot_move(Robot* robot, Point point_new){
    if (robot == nullptr){
        return;
    }
    Point point_now = robot->get_coordinates();

    if (point_now == point_new) {
        return; 
    }
    if (!is_cell_inside(point_new)) {
        return; 
    }
    int state = get_cell(point_new).cell_state();
    if (state == -1){ //robot here
        Robot* robot_in_cell = get_cell(point_new).get_robot();
        robot->interaction(*robot_in_cell);
        if (robot_in_cell->get_is_dead()){
            remove_robot(robot_in_cell);
        }

    } else if (state > 0){ //available
        if (robot->can_step(state)){
            robot->pay_step(state);
            remove_robot(robot);
            place_robot(robot, point_new);
        }
    } else { // unavailable
        return;
    }
}


unsigned int Field::get_height() const{
    return height;
}

unsigned int Field::get_width() const{
    return width;
}

Cell& Field::get_cell(Point point){
    if (!is_cell_inside(point)) {
        throw std::out_of_range("Out of range\n"); 
    }
    return field[point.x][point.y];
}

unsigned int Field::place_factory(Point left_up, Factory* factory){
    if (factory == nullptr){
        return 0;
    }

    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 2; j++){
            int x = (int)left_up.x + i;
            int y = (int)left_up.y + j;
            if (!is_cell_inside(Point(x, y))){
                return 0;
            }
            Cell& cell = get_cell(Point(x, y));
            if (cell.cell_state() <= 0 || cell.get_factory() != nullptr){
                return 0;
            }
        }
    }
    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 2; j++){
            get_cell(Point(left_up.x + i, left_up.y + j)).set_factory(factory);
        }
    }
    return 1;
}

int Field::is_cell_inside(Point point) const {
    return point.x >= 0 && point.y >= 0 && point.x < height && point.y < width;
}

unsigned int Field::place_robot(Robot* robot, Point point) {
    if (is_cell_inside(point) && get_cell(point).cell_state() > 0){
        Cell& cell = get_cell(point);
        cell.set_robot(robot);
        robot->set_coordinates(point);
        cell.use_status(*robot);
        return 1;
    }
    return 0;
}

void Field::remove_robot(Robot* robot) {
    if (robot != nullptr){
        Cell& cell = get_cell(robot->get_coordinates());
        if (cell.get_robot() == robot) {
            cell.set_robot(nullptr);
        }
    }
}

void Field::update_visible(Point center, unsigned int radius, unsigned int mode){
    int final_radius = (int)std::min(radius, std::max(height, width));
    for (int i = -final_radius; i <= final_radius; i++){
        for (int j = -final_radius; j <= final_radius; j++){
            int x = center.x + i;
            int y = center.y + j;
            if (is_cell_inside(Point(x, y))){
                get_cell(Point(x, y)).change_visible(mode);
            }
        }
    }
}

void Field::create_start_statuses(unsigned int status_percents){
    status_percents = std::min(status_percents, (unsigned int)100);
    for (unsigned int i = 0; i < height; i++) {
        for (unsigned int j = 0; j < width; j++) {
            Cell& cell = get_cell(Point(i, j));
            if (cell.cell_state() >= 1 && std::rand() % 100 <= status_percents){
                unsigned int number = std::rand() % 5;
                if (number == 0){ // 20% cells with status - 2 status
                    Status_num first = Status_num(std::rand() % 5);
                    int step = (std::rand() % 4 + 1) - (int)first; // [+1 +2 +3 +4] - [0 1 2 3 4]
                    if (step == 0){
                        step = -(int)first;
                    }
                    Status_num second = Status_num((int)first + step); // alw [0 1 2 3 4]
                    cell.add_status(first);
                    cell.add_status(second);
                } else { // 80% cells with status - 1 status
                    cell.add_status(Status_num(std::rand() % 5));
                }
            }
        }
    }
}