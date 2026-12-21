#include "inventory_item_status.h"
#include "robot.h"
#include "item_num.h"
#include <cstdlib>

Inventory_item_status::Inventory_item_status(Robot& robot_owner){
    robot_owner.add_item(Item_num(std::rand() % 3));
    is_active = 0;
}

Status_num Inventory_item_status::get_num_status() const{
    return Status_num::INVENTORY_ITEM;
}

unsigned int Inventory_item_status::get_active_value() const{
    return is_active;
}

void Inventory_item_status::add_value(unsigned int point){}
void Inventory_item_status::decrease_value(unsigned int point){}
void Inventory_item_status::turn(){}