#pragma once
#include "./point3d.h++"
#include "../framebuffer/framebuffer.h++"

typedef struct Face3D {

    Point3D p1;
    Point3D p2;
    Point3D p3;

    Face3D(Point3D p1, Point3D p2, Point3D p3) {
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
    }


    ScreenFace project_orthogonal(Framebuffer &framebuffer) {

        return ScreenFace(this->p1.project_orthogonal(framebuffer), this->p2.project_orthogonal(framebuffer) , this->p3.project_orthogonal(framebuffer));
    }

} Face3D;


