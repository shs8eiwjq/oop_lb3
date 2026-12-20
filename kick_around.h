#ifndef KICK_AROUND_H
#define KICK_AROUND_H
#include "ability.h"

class Robot;
class Field;

class Kick_Around : public Ability{
    Robot& robot_owner;
    Field& field;
    unsigned int radius;

public:
    Kick_Around(Robot& set_robot_owner, Field& set_field);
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