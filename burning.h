#ifndef BURNING_H
#define BURNING_H
#include "status.h"

class Robot;

class Burning : public Status{
    unsigned int turn_count;
    Robot& robot_owner;
public:
    Burning(Robot& set_robot_owner, unsigned int set_turn_count);
    Status_num get_num_status() const override;
    unsigned int get_active_value() const override;
    void add_value(unsigned int point) override;
    void decrease_value(unsigned int point) override;
    void turn() override;
};
#endif