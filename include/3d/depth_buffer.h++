#pragma once
#include <limits>
#include <algorithm>
#include "../framebuffer/framebuffer.h++"
#include "../math/math.h++"
#include "./face3d.h++"
#include <cmath>
#include "./point3d.h++"
#include "../framebuffer/screen_coordinates.h++"

class DepthBuffer {
    private:
    std::vector<float> depthBuffer;
    Framebuffer &fb;

    public:
    DepthBuffer(Framebuffer &fb) : fb(fb) {
        this->depthBuffer.resize(fb.get_height() * fb.get_width(), -std::numeric_limits<float>::infinity());
    }

    void clear(void) {
        std::fill(this->depthBuffer.begin(), this->depthBuffer.end(), -std::numeric_limits<float>::infinity());
        return;
    }


    void render(const std::vector<Face3D> &faces, Colour colour, bool cull = true) {

        for(Face3D face : faces) {

            ScreenFace f(
                ScreenPoint(face.p1.x, face.p1.y),
                ScreenPoint(face.p2.x, face.p2.y),
                ScreenPoint(face.p3.x, face.p3.y)
            );

            int xMin = std::min(std::min(f.p1.x, f.p2.x), f.p3.x);
            int xMax = std::max(std::max(f.p1.x, f.p2.x), f.p3.x);
            int yMin = std::min(std::min(f.p1.y, f.p2.y), f.p3.y);
            int yMax = std::max(std::max(f.p1.y, f.p2.y), f.p3.y);

            xMin = std::max(0, xMin);
            yMin = std::max(0, yMin);

            xMax = std::min(fb.get_width(), xMax);
            yMax = std::min(fb.get_height(), yMax);

            for(int y = yMin; y < yMax; y++) {
                for(int x = xMin; x < xMax; x++) {

                    float totalArea = math::signed_area(f.p1, f.p2, f.p3);
                    if (totalArea == 0.0f) continue;
                    if (cull && totalArea > 0.0f) continue;
                    if(totalArea == 0.0f) {
                        continue;
                    }
                    Vec3 v = math::barycentric_coordinates(f, ScreenPoint(x, y));
                    float alpha = v.t1;
                    float beta = v.t2;
                    float gamma = v.t3;

                    if(alpha < 0 || beta < 0 || gamma < 0) {
                        continue;
                    } else {

                        float z = (alpha * face.p1.z + beta * face.p2.z + gamma * face.p3.z);
                        float cZ = this->depthBuffer[y * fb.get_width() + x];

                        if(z > cZ) {
                            fb.draw_pixel(ScreenPoint(x, y), colour);
                            this->depthBuffer[y * fb.get_width() + x] = z;
                        }

                    }
                }
            }

        }


        return;
    }

};


