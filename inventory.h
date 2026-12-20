#ifndef INVENTORY_H
#define INVENTORY_H
#include "item_num.h"
#include <vector>

class Inventory{
    std::vector<Item_num> items;
public:
    Inventory();
    unsigned int add_item(Item_num item_num);
    unsigned int delete_item(Item_num item_num);
    std::vector<Item_num> return_items();
};

#endif