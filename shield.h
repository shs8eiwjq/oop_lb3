#ifndef SHIELD_H
#define SHIELD_H
#include "status.h"

class Shield : public Status{
    unsigned int points_shield;
public:
    Shield(unsigned int set_points_shield);
    Status_num get_num_status() const override;
    unsigned int get_active_value() const override;
    void add_value(unsigned int point) override;
    void decrease_value(unsigned int point) override;
    void turn() override;
};
#endif

