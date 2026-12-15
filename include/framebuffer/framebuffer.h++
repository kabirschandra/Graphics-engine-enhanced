#pragma once
#include <vector>
#include <cmath>
#include <iostream>
#include <cstdint>
#include "../colour/colour.h++"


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

class Framebuffer {
    private:
    int width;
    int height;
    float scale;
    std::vector<uint32_t> data;

    public:
    Framebuffer(int width, int height, float scale) {
        this->width = width;
        this->height = height;
        this->scale = scale;
        this->data.resize(width * height);
    }

    int get_width(void) {
        return this->width;
    }

    int get_height(void) {
        return this->height;
    }

    float get_scale(void) {
        return this->scale;
    }

    uint32_t *get_data(void) {
        return this->data.data();
    }

    void draw_pixel(ScreenPoint point, Colour colour) {


        int x = point.x;
        int y = point.y;

        if(0 > x || x > this->width - 1) {
            return;
        } else if(0 > y || y > this->height - 1) {
            return;
        }

        this->data[this->width * y + x] = colour.get_colour();

        return;
    }




    void draw_line(ScreenPoint p1, ScreenPoint p2, Colour colour) {
        int xStart = p1.x;
        int xEnd = p2.x;
        int yStart = p1.y;
        int yEnd = p2.y;

        int uStart = xStart;
        int uEnd = xEnd;
        int vStart = yStart;
        int vEnd = yEnd;

        bool transposed = false;
        if(std::abs(yEnd - yStart) > std::abs(xEnd - xStart)) {
            uStart = yStart;
            uEnd = yEnd;
            vStart = xStart;
            vEnd = xEnd;

            transposed = true;
        } 

        if(uStart > uEnd) {
            std::swap(uStart, uEnd);
            std::swap(vStart, vEnd);
        }

        for(int u = uStart; u < uEnd; u++) {
            float t = static_cast<float>(u - uStart) / static_cast<float>(uEnd - uStart);
            int v = std::round(vStart + (vEnd - vStart) * t);

            if(transposed) {
                this->draw_pixel(ScreenPoint(v, u), colour);
            } else {
                this->draw_pixel(ScreenPoint(u, v), colour);
            }
        }

        return;
    }

    void draw_face(ScreenPoint v1, ScreenPoint v2, ScreenPoint v3, Colour colour) {

        this->draw_line(v1, v2, colour);
        this->draw_line(v2, v3, colour);
        this->draw_line(v3, v1, colour);

        return;
    }

    void draw_face(ScreenFace f, Colour colour) {
        draw_face(f.p1, f.p2, f.p3, colour);
        return;
    }

};



