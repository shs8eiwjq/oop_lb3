#ifndef INVENTORY_ITEM_STATUS_H
#define INVENTORY_ITEM_STATUS_H
#include "status.h"

class Robot;

class Inventory_item_status : public Status{
    unsigned int is_active;
public:
    Inventory_item_status(Robot& robot_owner);
    Status_num get_num_status() const override;
    unsigned int get_active_value() const override;
    void add_value(unsigned int point) override;
    void decrease_value(unsigned int point) override;
    void turn() override;
};
#endif