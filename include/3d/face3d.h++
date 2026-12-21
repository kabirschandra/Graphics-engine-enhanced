#pragma once
#include "./point3d.h++"
#include "../framebuffer/screen_coordinates.h++"
#include "../math/math.h++"

typedef struct Face3D {

    Point3D p1;
    Point3D p2;
    Point3D p3;

    Face3D(Point3D p1, Point3D p2, Point3D p3) {
        this->p1 = p1;
        this->p2 = p2;
        this->p3 = p3;
    }

    Vec3<float> normal_vector(void) {
        Vec3<float> u = {
            this->p2.x - this->p1.x,
            this->p2.y - this->p1.y,    
            this->p2.y - this->p1.y,    
        };
        Vec3<float> v = {
            this->p3.x - this->p1.x,
            this->p3.y - this->p1.y,    
            this->p3.z - this->p1.z,    
        };

        Vec3<float> n = math::vector::cross_product(u, v);
        return n;
    }

    Vec3<float> centre_coord(void) {
        return Vec3<float> {
            (this->p1.x + this->p2.x + this->p3.x) / 3,
            (this->p1.y + this->p2.y + this->p3.y) / 3,
            (this->p1.z + this->p2.z + this->p3.z) / 3,

        };
    }
    

} Face3D;


