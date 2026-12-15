#pragma once
#include "../framebuffer/framebuffer.h++"



typedef struct Point3D {
    float x;
    float y;
    float z;

    ScreenPoint project_orthogonal(Framebuffer &framebuffer) {

        int width = framebuffer.get_width();
        int height = framebuffer.get_height();
        float scale = framebuffer.get_scale();

        return ScreenPoint(
            static_cast<int>(this->x * scale + width / 2.0f),
            static_cast<int>(-this->y * scale + height/ 2.0f)
            );
    }

} Point3D;

