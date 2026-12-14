#pragma once
#include <vector>
#include <cmath>
#include <iostream>
#include <cstdint>
#include "../colour/colour.h++"
#include "../face/face.h++"


typedef struct PixelPoint {
    int x;
    int y;

    void print(void) {
        std::cout << "{x, y} = {" << this->x << ", " << this->y << "}\n";
        return;
    }

} PixelPoint;


class Framebuffer {
    private:
    int width;
    int height;
    std::vector<uint32_t> data;

    public:
    Framebuffer(int width, int height) {
        this->width = width;
        this->height = height;
        this->data.resize(width * height);
    }

    int get_width(void) {
        return this->width;
    }

    int get_height(void) {
        return this->height;
    }

    uint32_t *get_data(void) {
        return this->data.data();
    }

    void draw_pixel(PixelPoint point, Colour colour) {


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




    void draw_line(PixelPoint p1, PixelPoint p2, Colour colour) {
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
                this->draw_pixel(PixelPoint(v, u), colour);
            } else {
                this->draw_pixel(PixelPoint(u, v), colour);
            }
        }

        return;
    }

    void draw_triangle(PixelPoint v1, PixelPoint v2, PixelPoint v3, Colour colour) {

        this->draw_line(v1, v2, colour);
        this->draw_line(v2, v3, colour);
        this->draw_line(v3, v1, colour);

        return;
    }

};



