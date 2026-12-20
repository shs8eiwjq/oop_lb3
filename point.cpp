#include "point.h"

Point::Point(int set_x, int set_y){
    x = set_x;
    y = set_y;
}

int Point::operator==(const Point& other) const {
    return x == other.x && y == other.y;
}

int Point::operator!=(const Point& other) const {
    return x != other.x || y != other.y;
}