#ifndef POINT_H
#define POINT_H

struct Point {
    int x;
    int y;

    Point(int set_x = 0, int set_y = 0);
    int operator==(const Point& other) const;
    int operator!=(const Point& other) const;
};

#endif