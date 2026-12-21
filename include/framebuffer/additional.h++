#pragma once
#include <vector>
#include <cmath>
#include <iostream>
#include <cstdint>
#include "../colour/colour.h++"
#include "../math/math.h++"
#include "./screen_coordinates.h++"
#include "./framebuffer.h++"



namespace fb_additional {

    void fill_colour(Framebuffer &buff, ScreenFace f, bool cull) {
        int xMin = std::min(std::min(f.p1.x, f.p2.x), f.p3.x);
        int xMax = std::max(std::max(f.p1.x, f.p2.x), f.p3.x);
        int yMin = std::min(std::min(f.p1.y, f.p2.y), f.p3.y);
        int yMax = std::max(std::max(f.p1.y, f.p2.y), f.p3.y);

        for(int y = yMin; y < yMax; y++) {
            for(int x = xMin; x < xMax; x++) {

                float totalArea = math::signed_area(f.p1, f.p2, f.p3);
                if(1.0f > totalArea && cull) {
                    return;
                }
                if(totalArea == 0.0f) {
                    return;
                }
                Vec3 v = math::barycentric_coordinates(f, ScreenPoint(x, y));
                float alpha = v.t1;
                float beta = v.t2;
                float gamma = v.t3;

                if(alpha < 0 || beta < 0 || gamma < 0) {
                    continue;
                } else {

                    float r = alpha * 255;
                    float g = beta * 255;
                    float b = gamma * 255;

                    buff.draw_pixel(ScreenPoint(x, y), Colour(r,g,b));
                }
            }
        }

        return;
    }

};



