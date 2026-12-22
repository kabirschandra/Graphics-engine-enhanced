#pragma once
#include "../math/matrix.h++"
#include "./point3d.h++"
#include "./face3d.h++"
#include "../math/math.h++"
#include "../camera/camera.h++"
#include "./line3d.h++"

namespace transforms {

    Matrix translation_matrix(float tx, float ty, float tz) {

        Matrix m(4, 4, {
            1, 0, 0, tx,
            0, 1, 0, ty,
            0, 0, 1, tz,
            0, 0, 0, 1,
        });
        return m;
    }

    Matrix scale_matrix(float sx, float sy, float sz) {
        Matrix m(4, 4, {
            sx, 0, 0, 0,
            0, sy, 0, 0,
            0, 0, sz, 0,
            0, 0, 0, 1,
        });
        return m;
    }

    Matrix rotate_x_matrix(float rx) {

        float c = std::cos(rx);
        float s = std::sin(rx);

        Matrix m(4, 4, {
            1, 0, 0, 0,
            0, c, -s, 0,
            0, s, c, 0,
            0, 0, 0, 1,
        });
        return m;
    }


    Matrix rotate_y_matrix(float ry) {

        float c = std::cos(ry);
        float s = std::sin(ry);

        Matrix m(4, 4, {
            c, 0, s, 0,
            0, 1, 0, 0,
            -s, 0, c, 0,
            0, 0, 0, 1,
        });
        return m;
    }

    Matrix rotate_z_matrix(float rz) {

        float c = std::cos(rz);
        float s = std::sin(rz);

        Matrix m(4, 4, {
            c, -s, 0, 0,
            s, c, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1,
        });
        return m;
    }


    Matrix rotate_matrix(float rx, float ry, float rz) {
        return transforms::rotate_z_matrix(rz) * transforms::rotate_y_matrix(ry) * transforms::rotate_x_matrix(rx);
    }

    Matrix perspective_matrix(float f) {
        Matrix m(4, 4, {
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, -1.0f / f, 1,
        });
        return m;
    }

    Matrix viewport_matrix(int width, int height, float scale) {
        float hw = width / 2.0f;
        float hh = height / 2.0f;

        Matrix m(4, 4, {
            scale, 0, 0, hw,
            0, -scale, 0, hh,
            0, 0, 1, 0,
            0, 0, 0, 1,
        });
        return m;
    }

    Point3D homogenous(const Matrix &transform, Point3D p) {

        Matrix pv(4, 1, {p.x, p.y, p.z, 1.0f});
        Matrix result = transform * pv;

        float w = result.at(3, 0);
        return Point3D(result.at(0, 0) / w, result.at(1, 0) / w, result.at(2, 0) / w);
    }

    Point3D homogenous_translate(Point3D p, float tx, float ty, float tz) {
        return homogenous(translation_matrix(tx, ty, tz), p);
    }

    Point3D homogenous_scale(Point3D p, float sx, float sy, float sz) {
        return homogenous(scale_matrix(sx, sy, sz), p);
    }

    Point3D homogenous_rotate(Point3D p, float rx, float ry, float rz) {
        return homogenous(rotate_matrix(rx, ry, rz), p);
    }


    Face3D homogenous_translate(Face3D f, float tx, float ty, float tz) {
        Point3D p1 = homogenous(translation_matrix(tx, ty, tz), f.p1);
        Point3D p2 = homogenous(translation_matrix(tx, ty, tz), f.p2);
        Point3D p3 = homogenous(translation_matrix(tx, ty, tz), f.p3);

        return Face3D(p1, p2, p3);
    }

    Face3D homogenous_scale(Face3D f, float sx, float sy, float sz) {
        Point3D p1 = homogenous(scale_matrix(sx, sy, sz), f.p1);
        Point3D p2 = homogenous(scale_matrix(sx, sy, sz), f.p2);
        Point3D p3 = homogenous(scale_matrix(sx, sy, sz), f.p3);

        return Face3D(p1, p2, p3);
    }

    Face3D homogenous_rotate(Face3D f, float rx, float ry, float rz) {
        Point3D p1 = homogenous(rotate_matrix(rx, ry, rz), f.p1);
        Point3D p2 = homogenous(rotate_matrix(rx, ry, rz), f.p2);
        Point3D p3 = homogenous(rotate_matrix(rx, ry, rz), f.p3);

        return Face3D(p1, p2, p3);
    }



    Point3D homogenous_project_perspective(Point3D p, int width, int height, float scale, float f) {

        Matrix projection = viewport_matrix(width, height, scale) * perspective_matrix(f);

        return homogenous(projection, p);
    }

    Face3D homogenous_project_perspective(Face3D f, int width, int height, float scale, float focus) {

        Matrix projection = viewport_matrix(width, height, scale) * perspective_matrix(focus);

        Point3D p1 = homogenous(projection, f.p1);
        Point3D p2 = homogenous(projection, f.p2);
        Point3D p3 = homogenous(projection, f.p3);

        return Face3D(p1, p2, p3);
    }

    Line3D homogenous_project_perspective(Line3D l, int width, int height, float scale, float focus) {

        Matrix projection = viewport_matrix(width, height, scale) * perspective_matrix(focus);

        
        return Line3D(homogenous(projection, l.start), homogenous(projection, l.end));
    }

    Point3D homogenous_project_orthogonal(Point3D p, int width, int height, float scale) {
        return homogenous(viewport_matrix(width, height, scale), p);
    }

    Face3D homogenous_project_orthogonal(Face3D f, int width, int height, float scale) {
        Point3D p1 = homogenous(viewport_matrix(width, height, scale), f.p1);
        Point3D p2 = homogenous(viewport_matrix(width, height, scale), f.p2);
        Point3D p3 = homogenous(viewport_matrix(width, height, scale), f.p3);

        return Face3D(p1, p2, p3);
    }

    Matrix camera_matrix(Point3D eye, Point3D centre, Point3D up) {

        // n = normalize(eye - centre)
        float nx = eye.x - centre.x;
        float ny = eye.y - centre.y;
        float nz = eye.z - centre.z;

        float normN = std::sqrt(nx * nx + ny * ny + nz * nz);

        Point3D n = {
            nx / normN,
            ny / normN,
            nz / normN
        };

        // l = normalize(up x n)
        float lx = up.y * n.z - up.z * n.y;
        float ly = up.z * n.x - up.x * n.z;
        float lz = up.x * n.y - up.y * n.x;

        float normL = std::sqrt(lx * lx + ly * ly + lz * lz);

        Point3D l = {
            lx / normL,
            ly / normL,
            lz / normL
        };

        // m = normalize(n x l)
        float mx = n.y * l.z - n.z * l.y;
        float my = n.z * l.x - n.x * l.z;
        float mz = n.x * l.y - n.y * l.x;

        float normM = std::sqrt(mx * mx + my * my + mz * mz);

        Point3D m = {
            mx / normM,
            my / normM,
            mz / normM
        };

        Matrix C(4, 4, {
            l.x, l.y, l.z, 0,
            m.x, m.y, m.z, 0,
            n.x, n.y, n.z, 0,
            0,   0,   0,   1
        });

        return C * translation_matrix(
            -centre.x,
            -centre.y,
            -centre.z
        );
    }

    Face3D camera_transform(Face3D f, Point3D eye, Point3D centre, Point3D up) {
        Point3D p1 = homogenous(camera_matrix(eye, centre, up), f.p1); 
        Point3D p2 = homogenous(camera_matrix(eye, centre, up), f.p2); 
        Point3D p3 = homogenous(camera_matrix(eye, centre, up), f.p3); 

        return Face3D(p1, p2, p3);
    }
    Face3D camera_transform(Face3D f, Camera c) {
        Point3D eye = c.eye;
        Point3D centre = c.centre;
        Point3D up = c.up;

        return camera_transform(f, eye, centre, up);
    }

    Point3D camera_transform(Point3D p, Camera c) {
        return homogenous(camera_matrix(c.eye, c.centre, c.up), p);
    }

    Line3D camera_transform(Line3D l, Camera c) {
        return {homogenous(camera_matrix(c.eye, c.centre, c.up), l.start),
                homogenous(camera_matrix(c.eye, c.centre, c.up), l.end)};
    }
};


