#pragma once
#include <vector>
#include <cmath>
#include <stdexcept>
#include <iostream>
#include <cstdint>
#include "../colour/colour.h++"
#include "../math/math.h++"
#include "./screen_coordinates.h++"
#include "../3d/transforms.h++"



class Framebuffer {
    private:
    int width;
    int height;
    float scale;
    std::vector<uint32_t> colourBuffer;

    public:
    Framebuffer(int width, int height, float scale) {

        if(width < 1 || height < 1 || scale <= 0) {
            throw std::invalid_argument("Expect framebuffer dimensions to be > 0 and scale > 0");
        }

        this->width = width;
        this->height = height;
        this->scale = scale;
        this->colourBuffer.resize(width * height);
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
        return this->colourBuffer.data();
    }

    void draw_pixel(ScreenPoint point, Colour colour) {


        int x = point.x;
        int y = point.y;

        if(0 > x || x > this->width - 1) {
            return;
        } else if(0 > y || y > this->height - 1) {
            return;
        }

        this->colourBuffer[this->width * y + x] = colour.get_colour();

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

    void draw_wireframe(ScreenFace f, Colour colour, bool cull = true) {

        float totalArea = math::signed_area(f.p1, f.p2, f.p3);
        if (totalArea == 0.0f) return;
        if (cull && totalArea > 0.0f) return;

        this->draw_line(f.p1, f.p2, colour);
        this->draw_line(f.p2, f.p3, colour);
        this->draw_line(f.p3, f.p1, colour);

        return;
    }

    void draw_wireframe(std::vector<Face3D> &f, Colour colour, float focus, bool cull = true) {

        for(Face3D face : f) {

            face = transforms::homogenous_project_perspective(face, this->width, this->height, this->scale, focus);
            ScreenFace sf (
                ScreenPoint(face.p1.x, face.p1.y),
                ScreenPoint(face.p2.x, face.p2.y),
                ScreenPoint(face.p3.x, face.p3.y)
            );

            this->draw_wireframe(sf, colour, cull);
        }

        return;
    }

    void clear(Colour colour = COLOUR_PRESET::BLACK){
        std::fill(this->colourBuffer.begin(), this->colourBuffer.end(), static_cast<uint32_t>(colour.get_colour()));
        return;
    }

    void fill_triangle_scanline(ScreenFace f, Colour colour, bool cull = true) {

        float totalArea = math::signed_area(f.p1, f.p2, f.p3);
        if (totalArea == 0.0f) return;
        if (cull && totalArea > 0.0f) return;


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



    void fill_triangle_barycentric(ScreenFace f, Colour colour, bool cull = true) {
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
                    draw_pixel(ScreenPoint(x, y), colour);
                }
            }
        }


        return;
    }


};



