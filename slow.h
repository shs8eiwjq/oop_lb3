#ifndef SLOW_H
#define SLOW_H
#include "status.h"

class Slow : public Status{
    unsigned int turn_count;
public:
    Slow(unsigned int set_turn_count);
    Status_num get_num_status() const override;
    unsigned int get_active_value() const override;
    void add_value(unsigned int point) override;
    void decrease_value(unsigned int point) override;
    void turn() override;
};
#endif