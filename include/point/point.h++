#pragma once
#include <iostream>

typedef struct Point {
    float x;
    float y;
    float z;

    void print(void) {
        std::cout << "{x, y, z} = {" << this->x << ", " << this->y << ", " << this->z << "}\n";
        return;
    }

} Point;

