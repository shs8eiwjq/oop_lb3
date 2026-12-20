#ifndef ABILITY_H
#define ABILITY_H
#include "ability_num.h"

class Point;

class Ability{
public:
    virtual Ability_num get_num_ability() const = 0;
    virtual unsigned int get_energy_need() const = 0;
    virtual unsigned int get_target_need() const = 0;
    virtual void set_target(Point point) = 0;
    virtual unsigned int get_distance() const = 0;
    virtual unsigned int use() = 0;
    virtual void upgrade() = 0;
    virtual ~Ability() = 0;

    virtual unsigned int get_value() const = 0;
};
#endif