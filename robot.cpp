#include <algorithm>
#include "robot.h"
#include "robot_groups.h"

unsigned int Robot::changing_specifications(unsigned int lower_limit, unsigned int upper_limit, unsigned int value_now, int change_value){
    int result = (int)value_now + change_value;
    result = std::max((int)lower_limit, result);
    result = std::min((int)upper_limit, result);
    return (unsigned int)result;
}

void Robot::up_rank(){
    rank += 1;
    double magnification_factor = (1.0 + (rank / 10.0));
    xp_for_upgrade = (unsigned int)(xp_for_upgrade * magnification_factor);
    max_health = (unsigned int)(max_health * magnification_factor);
    attack = (unsigned int)(attack * magnification_factor);
    max_energy = (unsigned int)(max_energy * magnification_factor);
    if (rank % 2 == 0){
        max_speed += 1;
    }
    ability_rank_up();
}

void Robot::ability_rank_up(){}

unsigned int Robot::add_ability(Ability_num ability_num, Field& field){
    return ability_manager.add_ability(ability_num, *this, field);
}

unsigned int Robot::upgrade_ability(Ability_num ability_num){
    return ability_manager.upgrade_ability(ability_num);
}

Robot::Robot(unsigned int health, unsigned int base_attack, unsigned int energy, unsigned int xp, int set_group, unsigned int speed, Point set_point){
    max_health = std::max((int)health, 1);
    health_now = max_health;
    attack = base_attack;
    max_energy = energy;
    energy_now = max_energy;
    xp_now = 0;
    xp_for_upgrade = std::max((int)xp, 1);
    rank = 1;
    group = set_group;
    max_speed = speed;
    speed_now = max_speed;
    point = set_point;
}

void Robot::change_health(int points){
    health_now = changing_specifications(0, max_health, health_now, points);
}

void Robot::change_attack(int points){
    attack = changing_specifications(1, 9999999, attack, points);
}

void Robot::change_energy(int points){
    energy_now = changing_specifications(0, max_energy, energy_now, points);
}

void Robot::change_speed(int points){
    speed_now = changing_specifications(0, max_speed, speed_now, points);
}

void Robot::recovery_speed(){
    speed_now = max_speed;
}

void Robot::recovery_energy(){
    change_energy(get_max_energy() * 0.6);
}

void Robot::change_xp(unsigned int points){
    xp_now += points;
    while (xp_now >= xp_for_upgrade){
        xp_now -= xp_for_upgrade;
        up_rank();  
    }
}

Point Robot::get_coordinates() const{
    return point;
}

void Robot::set_coordinates(Point new_point){
    point = new_point;
}

unsigned int Robot::can_step(int state) const{
    return state > 0 && energy_now >= 10 && speed_now >= state && status_manager.find_status(Status_num::SLOW) == nullptr;
}

void Robot::pay_step(int state){
    change_energy(-10);
    change_speed(-state);
}

unsigned int Robot::can_interact() const{
    return energy_now >= 25;
}

unsigned int Robot::get_energy() const{
    return energy_now;
}

unsigned int Robot::get_speed() const{
    return speed_now;
}

unsigned int Robot::get_health() const{
    return health_now;
}

unsigned int Robot::get_max_health() const{
    return max_health;
}

unsigned int Robot::get_attack() const{
    return attack;
}

unsigned int Robot::get_max_speed() const{
    return max_speed;
}

unsigned int Robot::get_max_energy() const{
    return max_energy;
}

unsigned int Robot::get_rank() const{
    return rank;
}

unsigned int Robot::get_xp() const{
    return xp_now;
}

unsigned int Robot::get_xp_for_upgrade() const{
    return xp_for_upgrade;
}

unsigned int Robot::get_is_dead() const{
    return health_now == 0;
}

unsigned int Robot::get_group() const{
    return group;
}

unsigned int Robot::is_different_teams(Robot& other) const{
    // min returns 0 - enemy or 1 - ally or player
    return std::min((int)other.get_group(), (int)Robot_Groups::ALLY) != std::min((int)group, (int)Robot_Groups::ALLY);
}

const Ability_Manager& Robot::get_ability_manager() const{
    return ability_manager;
}

unsigned int Robot::get_ability_count() const{
    return ability_manager.get_ability_count();
}

void Robot::interaction(Robot& other){
    if (other.get_is_dead()){
        return;
    }
    if (can_interact()){
        change_energy(-25);
        if (is_different_teams(other)){
            other.take_damage(attack);
            change_xp(15);
        } else{
            other.take_heal((unsigned int)(attack * 0.75));
        }
    }
}

void Robot::take_damage(unsigned int points){
    points = status_manager.return_damage_after_shield(points);
    change_health(-(int)points);
}

void Robot::take_heal(unsigned int points){
    change_health(points);
}

void Robot::end_turn(){
    status_manager.turn_all();
    recovery_speed();
    recovery_energy();
}

unsigned int Robot::use_ability(Ability_num ability_num, Point target_point){
    Ability* ability = ability_manager.find_ability(ability_num);
    if (ability == nullptr || energy_now < ability->get_energy_need() || get_is_dead()){
        return 0;
    }
    if (status_manager.try_use_ability_with_overload() == 0){
        change_energy(-(int)ability->get_energy_need());
        return 0;
    }

    ability->set_target(target_point);
    unsigned int is_correct = ability->use();
    if (!is_correct){
        return 0;
    }
    change_energy(-(int)ability->get_energy_need());
    return 1;
}

unsigned int Robot::add_status(Status_num status_num, unsigned int value){
    return status_manager.add_status(status_num, *this, value);
}

unsigned int Robot::has_status(Status_num status_num) const{
    return status_manager.find_status(status_num) != nullptr;
}

unsigned int Robot::get_status_value(Status_num status_num) const{
    return status_manager.get_status_value(status_num);
}

std::vector<Status_num> Robot::get_nums_statuses() const{
    return status_manager.get_nums_statuses();
}

void Robot::add_item(Item_num item_num){}

std::vector<Item_num> Robot::get_items(){
    return std::vector<Item_num>();
}

Robot::~Robot(){};