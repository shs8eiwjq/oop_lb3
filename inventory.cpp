#include "inventory.h"

Inventory::Inventory(){}

unsigned int Inventory::add_item(Item_num item_num){
    if (item_num < 0 || item_num >= 3){
        return 0;
    }
    items.push_back(item_num);
    return 1;
}

unsigned int Inventory::delete_item(Item_num item_num){
    for (int i = 0; i < items.size(); i++){
        if (items[i] == item_num){
            items.erase(items.begin() + i);
            return 1;
        }
    }
    return 0;
}

std::vector<Item_num> Inventory::return_items(){
    return items;
}