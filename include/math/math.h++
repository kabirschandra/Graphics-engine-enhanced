#pragma once
#include "../framebuffer/framebuffer.h++"
#include "./framebuffer/screen_coordinates.h++"

namespace math {

    float signed_area(ScreenPoint p1, ScreenPoint p2, ScreenPoint p3) {
        float ax = static_cast<float>(p1.x);
        float ay = static_cast<float>(p1.y);
        float bx = static_cast<float>(p2.x);
        float by = static_cast<float>(p2.y);
        float cx = static_cast<float>(p3.x);
        float cy = static_cast<float>(p3.y);
        return 0.5f * ((by-ay)*(bx+ax) + (cy-by)*(cx+bx) + (ay-cy)*(ax+cx));   
    };

}



