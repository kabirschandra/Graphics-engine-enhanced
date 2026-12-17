#pragma once
#include "../framebuffer/framebuffer.h++"
#include "../framebuffer/screen_coordinates.h++"
#include "../math/math.h++"
#include "./face3d.h++"
#include "./point3d.h++"
#include "./transforms.h++"

namespace painters_algorithm {

    void sort_faces(std::vector<Face3D> &f) {

        std::sort(f.begin(), f.end(),
        [](const Face3D &a, Face3D &b) {
            return (a.p1.z + a.p2.z + a.p3.z) < (b.p1.z + b.p2.z + b.p3.z);
        });

        return;
    }
   

    void painters_algorithm(Framebuffer &fb, std::vector<Face3D> &f, Colour colour, float scale, float focus) {

        sort_faces(f);

        for(int i = 0; i < f.size(); i++) {

            Face3D t = transforms::homogenous_project_perspective(f[i], fb.get_width(), fb.get_height(), scale, focus);
            ScreenFace face(
                ScreenPoint(t.p1.x, t.p1.y),
                ScreenPoint(t.p2.x, t.p2.y),
                ScreenPoint(t.p3.x, t.p3.y)
            );

            fb.fill_triangle_barycentric(face, colour, true);
        }

        return;
    }

};

