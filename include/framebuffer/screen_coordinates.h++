#pragma once
#include <iostream>

typedef struct ScreenPoint {
    int x;
    int y;

    void print(void) {
        std::cout << "{x, y} = {" << this->x << ", " << this->y << "}\n";
        return;
    }

} ScreenPoint;

typedef struct ScreenFace {
    ScreenPoint p1;
    ScreenPoint p2;
    ScreenPoint p3;

    ScreenFace(ScreenPoint p1, ScreenPoint p2, ScreenPoint p3) {
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
    }

} ScreenFace;



