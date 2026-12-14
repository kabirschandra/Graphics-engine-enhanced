#pragma once
#include <iostream>
#include "./point.h++"

struct Face {
    Point p1;
    Point p2;
    Point p3;

    Face(Point p1, Point p2, Point p3) {
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
    }
};


