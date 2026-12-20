#include "status_manager.h"
#include <algorithm>
#include "slow.h"
#include "overload.h"
#include "burning.h"
#include "shield.h"
#include "robot.h"
#include "robot_groups.h"
#include "inventory_item_status.h"

Status_Manager::Status_Manager(){}

unsigned int Status_Manager::add_status(Status_num status_num, Robot& robot_owner, unsigned int value){
    delete_ended();
    if (value == 0){
        return 0;
    }
    Status* status = find_status(status_num);
    if (status != nullptr){
        status->add_value(value);
        return 1;
    }else{
        Status* new_status = nullptr;
        switch (status_num){
        case Status_num::SLOW:
            new_status = new Slow(value);
            break;
        case Status_num::OVERLOAD:
            new_status = new Overload();
            break;
        case Status_num::BURNING:
            new_status = new Burning(robot_owner, value);
            break;
        case Status_num::SHIELD:
            new_status = new Shield(value);
            break;
        case Status_num::INVENTORY_ITEM:
            if (robot_owner.get_group() != Robot_Groups::PLAYER){
                return 0;
            }
            new_status = new Inventory_item_status(robot_owner);
            break;
        default:
            return 0;
        }
        statuses.push_back(new_status);
        return 1;
    }
}

Status* Status_Manager::find_status(Status_num status_num) const{
    for (Status* status : statuses){
        if (status->get_num_status() == status_num && status->get_active_value() > 0){
            return status;
        }
    }
    return nullptr;
}

unsigned int Status_Manager::get_status_value(Status_num status_num) const{
    Status* status = find_status(status_num);
    if (status == nullptr){
        return 0;
    }
    return status->get_active_value();
}

std::vector<Status_num> Status_Manager::get_nums_statuses() const{
    std::vector<Status_num> nums;
    for (Status* status : statuses){
        if (status->get_active_value() > 0){
            nums.push_back(status->get_num_status());
        }
    }
    return nums;
}

void Status_Manager::delete_ended(){
    int i = 0;
    while (i < statuses.size()){
        if (statuses[i]->get_active_value() == 0){
            delete statuses[i];
            statuses.erase(statuses.begin() + i);
        }else{
            i++;
        }
    }
}

unsigned int Status_Manager::return_damage_after_shield(unsigned int damage){
    Status* status = find_status(Status_num::SHIELD);
    if (status == nullptr){
        return damage;
    }else{
        unsigned int block_points = std::min(damage, status->get_active_value());
        status->decrease_value(block_points);
        return damage - block_points;
    }
}

unsigned int Status_Manager::try_use_ability_with_overload(){
    Status* status = find_status(Status_num::OVERLOAD);
    if (status == nullptr){
        return 1;
    }else{
        status->decrease_value(1);
        delete_ended();
        return 0;
    }
}

void Status_Manager::turn_all(){
    for (int i = 0; i < statuses.size(); i++){
        statuses[i]->turn();
    }
    delete_ended();
}

void Status_Manager::statuses_clear(){
    for (Status* status : statuses){
        delete status;
    }
    statuses.clear();
}

Status_Manager::~Status_Manager(){
    statuses_clear();
}