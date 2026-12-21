#ifndef HEAL_H
#define HEAL_H
#include "ability.h"

class Robot;

class Heal : public Ability{
    Robot& robot_owner;
    unsigned int points;

public:
    Heal(Robot& set_robot_owner);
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