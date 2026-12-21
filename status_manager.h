#ifndef STATUS_MANAGER_H
#define STATUS_MANAGER_H
#include "status.h"
#include <vector>

class Robot;

class Status_Manager{
    std::vector<Status*> statuses;

public:
    Status_Manager();
    unsigned int add_status(Status_num status_num, Robot& robot_owner, unsigned int value);
    Status* find_status(Status_num status_num) const;
    unsigned int get_status_value(Status_num status_num) const;
    std::vector<Status_num> get_nums_statuses() const;
    void delete_ended();
    unsigned int return_damage_after_shield(unsigned int damage);
    unsigned int try_use_ability_with_overload();
    void turn_all();
    void statuses_clear();
    
    ~Status_Manager();
};
#endif