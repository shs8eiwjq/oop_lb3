#ifndef TELEPORTATION_H
#define TELEPORTATION_H
#include "ability.h"
#include "point.h"

class Robot;
class Field;

class Teleportation: public Ability{
    Robot& robot_owner;
    Field& field;
    Point target_point;
    unsigned int energy_need;

public:
    Teleportation(Robot& set_robot_owner, Field& set_field);
    Ability_num get_num_ability() const override;
    unsigned int get_energy_need() const override;
    unsigned int get_target_need() const override;
    void set_target(Point point) override;
    unsigned int get_distance() const override;
    unsigned int use() override;
    void upgrade() override;

    unsigned int get_value() const override;
};
#endif