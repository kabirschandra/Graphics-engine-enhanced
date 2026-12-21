#pragma once
#include "../math/matrix.h++"
#include "./point3d.h++"
#include "./face3d.h++"
#include "../math/math.h++"
#include "../camera/camera.h++"
#include "../framebuffer/framebuffer.h++"


namespace d3_additional {

    std::vector<Face3D> generate_normals(std::vector<Face3D> &f, Framebuffer &fb, float s = 1.0f) {

        std::vector<Face3D> tri = {};
        for(Face3D face : f) {
            Vec3 n = face.normal_vector();
            Vec3 cen = face.centre_coord();

            Point3D start = {
                cen.t1,
                cen.t2,
                cen.t3
            };
            Point3D end = {
                cen.t1 + s * n.t1,
                cen.t2 + s * n.t2,
                cen.t3 + s * n.t3
            };
            Point3D end2 = {
                cen.t1 + s * n.t1,
                cen.t2 + s * n.t2,
                cen.t3 + s * n.t3
            };
            tri.push_back({start, end, end2});
        }
        return tri;    
    }


};

