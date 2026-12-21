#ifndef OVERLOAD_H
#define OVERLOAD_H
#include "status.h"

class Overload : public Status{
    unsigned int is_active;
public:
    Overload();
    Status_num get_num_status() const override;
    unsigned int get_active_value() const override;
    void add_value(unsigned int point) override;
    void decrease_value(unsigned int point) override;
    void turn() override;
};
#endif