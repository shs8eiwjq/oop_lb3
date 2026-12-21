#ifndef FACTORY_H
#define FACTORY_H
#include "point.h"

class Field;
class Entity_Manager;

class Factory{
    Point point_left_up;
    unsigned int period;
    unsigned int moves_until_create;
    unsigned int robots_rank;

public:
    Factory(Point point, unsigned int base_period, unsigned int rank);
    void reduction_moves(Field& field, Entity_Manager& manager);
    void create_robot(Field& field, Entity_Manager& manager);

    unsigned int get_period() const;
    unsigned int get_moves_until_create() const;
    unsigned int get_robots_rank() const;
};
#endif