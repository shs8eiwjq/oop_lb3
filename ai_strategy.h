#ifndef AI_STRATEGY_H
#define AI_STRATEGY_H
#include <vector>

class Robot;
class Field;
class Point;

class Ai_Strategy{
public:
    std::vector<Point> find_cells_for_teleport(Point center, Field& field, unsigned int radius);
    Point find_base_move(Robot& robot, Field& field);
    unsigned int can_ability_move(Robot& robot, Field& field);
};
#endif