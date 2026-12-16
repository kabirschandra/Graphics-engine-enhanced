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

    void clear(Colour colour = COLOUR_PRESET::BLACK){
        std::fill(this->data.begin(), this->data.end(), static_cast<uint32_t>(colour.get_colour()));
        return;
    }

    void fill_triangle_scanline(ScreenFace f, Colour colour) {

        if(f.p1.y > f.p2.y) {
            std::swap(f.p1, f.p2);
        }
        if(f.p2.y > f.p3.y) {
            std::swap(f.p2, f.p3);
        }
        if(f.p1.y > f.p2.y) {
            std::swap(f.p1, f.p2);
        }


        float p1x = static_cast<float>(f.p1.x);
        float p1y = static_cast<float>(f.p1.y);

        float p2x = static_cast<float>(f.p2.x);
        float p2y = static_cast<float>(f.p2.y);

        float p3x = static_cast<float>(f.p3.x);
        float p3y = static_cast<float>(f.p3.y);

        for(int y = f.p2.y; y < f.p3.y; y++) {
            float m1 = (p3x - p2x) / (p3y - p2y);
            float b1 = p2x - (m1 * p2y);

            float m2 = (p3x - p1x) / (p3y - p1y);
            float b2 = p1x - (m2 * p1y);

            //x = ml * y + bl
            int x1 = static_cast<int>((m1 * y) + b1);
            int x2 = static_cast<int>((m2 * y) + b2);

            int xMin = std::ceil(std::min(x1, x2));
            int xMax = std::floor(std::max(x1, x2));

            for(int x = xMin; x < xMax; x++) {
                draw_pixel(ScreenPoint(x, y), colour);
            }
        }
        for(int y = f.p1.y; y < f.p2.y; y++) {
            float m1 = (p1x - p2x) / (p1y - p2y);
            float b1 = p2x - (m1 * p2y);

            float m2 = (p3x - p1x) / (p3y - p1y);
            float b2 = p1x - (m2 * p1y);

            //x = ml * y + bl
            int x1 = static_cast<int>((m1 * y) + b1);
            int x2 = static_cast<int>((m2 * y) + b2);

            int xMin = std::ceil(std::min(x1, x2));
            int xMax = std::floor(std::max(x1, x2));

            for(int x = xMin; x < xMax; x++) {
                draw_pixel(ScreenPoint(x, y), colour);
            }
        }

        return;
    }

};



