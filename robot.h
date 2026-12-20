#ifndef ROBOT_H
#define ROBOT_H
#include "point.h"
#include "ability_manager.h"
#include "status_manager.h"
#include "item_num.h"

class Robot{

protected:
    Ability_Manager ability_manager;
    Status_Manager status_manager;

    unsigned int health_now;
    unsigned int max_health;
    unsigned int attack;
    unsigned int energy_now;
    unsigned int max_energy;
    unsigned int xp_now;
    unsigned int xp_for_upgrade;
    unsigned int rank;
    unsigned int group; //0 - enemy, 1 - teammate, 2 - player

    Point point;

    unsigned int speed_now;
    unsigned int max_speed;

    unsigned int changing_specifications(unsigned int lower_limit, unsigned int upper_limit, unsigned int value_now, int change_value);
    virtual void ability_rank_up();

    unsigned int add_ability(Ability_num ability_num, Field& field);
    unsigned int upgrade_ability(Ability_num ability_num);

public:
    Robot(unsigned int health, unsigned int base_attack, unsigned int energy, unsigned int xp, int set_group, unsigned int speed, Point set_point);

    void up_rank();

    void change_health(int points);
    void change_attack(int points);
    void change_energy(int points);
    void change_xp(unsigned int points);
    void change_speed(int points);
    void recovery_speed();
    void recovery_energy();
    void interaction(Robot& other);
    Point get_coordinates() const;
    void set_coordinates(Point new_point);

    unsigned int can_step(int passability) const;
    void pay_step(int passability);
    unsigned int can_interact() const;

    unsigned int get_energy() const;
    unsigned int get_speed() const;
    unsigned int get_health() const;
    unsigned int get_max_health() const;
    unsigned int get_attack() const;
    unsigned int get_max_speed() const;
    unsigned int get_max_energy() const;
    unsigned int get_rank() const;
    unsigned int get_xp() const;
    unsigned int get_xp_for_upgrade() const;
    unsigned int get_is_dead() const;
    unsigned int get_group() const;
    unsigned int is_different_teams(Robot& other) const;
    const Ability_Manager& get_ability_manager() const;
    unsigned int get_ability_count() const;
    void take_damage(unsigned int points);
    void take_heal(unsigned int points);
    virtual void end_turn();
    virtual void add_item(Item_num item_num);
    virtual std::vector<Item_num> get_items();

    unsigned int use_ability(Ability_num ability_num, Point target_point);

    unsigned int add_status(Status_num status_num, unsigned int value);
    unsigned int has_status(Status_num status_num) const;
    unsigned int get_status_value(Status_num status_num) const;
    std::vector<Status_num> get_nums_statuses() const;


    virtual ~Robot();
};
#endif