#ifndef STATUS_H
#define STATUS_H
#include "status_num.h"

class Status{
public:
    virtual Status_num get_num_status() const = 0;
    virtual unsigned int get_active_value() const = 0;
    virtual void add_value(unsigned int point) = 0;
    virtual void decrease_value(unsigned int point) = 0;
    virtual void turn() = 0;
    virtual ~Status() = 0;
};
#endif