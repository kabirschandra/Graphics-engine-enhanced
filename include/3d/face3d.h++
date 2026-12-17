#pragma once
#include "./point3d.h++"
#include "../framebuffer/screen_coordinates.h++"

typedef struct Face3D {

    Point3D p1;
    Point3D p2;
    Point3D p3;

    Face3D(Point3D p1, Point3D p2, Point3D p3) {
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
    }

    

} Face3D;


