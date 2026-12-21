#ifndef ENTITY_MANAGER_H
#define ENTITY_MANAGER_H
#include <vector>

class Robot;
class Field;
class Enemy_Robot;
class Ally_Robot;
class Factory;

class Entity_Manager{
    std::vector<Enemy_Robot*> enemies;
    std::vector<Ally_Robot*> teammates;
    std::vector<Factory*> factories;
public:
    void add_enemy(Enemy_Robot* robot);
    void add_teammate(Ally_Robot* robot);
    void add_factory(Factory* factory);
    void delete_robot(Robot* robot, Field& field);
    void find_and_delete_deads(Field& field);
    void entities_move(Field& field);
    int get_count_enemies() const;
    void factories_move(Field& field);
    void entities_clear();

    unsigned int create_teammate(Point point, Field& field);
    unsigned int create_enemy(Point point, unsigned int rank, Field& field);
    unsigned int create_factory(Point left_up, unsigned int period, unsigned int rank, Field& field);
    
    ~Entity_Manager();
};
#endif