#pragma once
#include "../math/matrix.h++"
#include "../3d/point3d.h++"
#include "../3d/face3d.h++"
#include "../math/math.h++"

class Camera {
    public:
    Point3D eye;
    Point3D centre;
    Point3D up;
};

