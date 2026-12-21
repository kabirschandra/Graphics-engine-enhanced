#pragma once
#include <cmath>
#include "./framebuffer/screen_coordinates.h++"

template <typename T>
class Vec3 {
    public:
    T t1;
    T t2;
    T t3;

    Vec3(T t1, T t2, T t3) {
        this->t1 = t1;
        this->t2 = t2;
        this->t3 = t3;
    }
};




namespace math {


    float signed_area(ScreenPoint p1, ScreenPoint p2, ScreenPoint p3) {
        float ax = static_cast<float>(p1.x);
        float ay = static_cast<float>(p1.y);
        float bx = static_cast<float>(p2.x);
        float by = static_cast<float>(p2.y);
        float cx = static_cast<float>(p3.x);
        float cy = static_cast<float>(p3.y);
        return 0.5f * ((by-ay)*(bx+ax) + (cy-by)*(cx+bx) + (ay-cy)*(ax+cx));   
    };

    Vec3<float> barycentric_coordinates(ScreenFace f, ScreenPoint p) {

        Vec3<float> v(std::nanf(""), std::nanf(""), std::nanf(""));
        float totalArea = math::signed_area(f.p1, f.p2, f.p3);
        if(totalArea == 0.0f) {
            return v;
        }
        v.t1 = math::signed_area(p, f.p2, f.p3) / totalArea; //Alpha
        v.t2 = math::signed_area(p, f.p3, f.p1) / totalArea; //Beta
        v.t3 = math::signed_area(p, f.p1, f.p2) / totalArea; //Gamma

        return v;
    }


    namespace vector {
        Vec3<float> cross_product(Vec3<float> v1, Vec3<float> v2) {
            Vec3<float> r = {
                v1.t2 * v2.t3 - v1.t3 * v2.t2,
                v1.t3 * v2.t1 - v1.t1 * v2.t3,
                v1.t1 * v2.t2 - v1.t2 * v2.t1
            };

            return r;
        }

        float dot_product(Vec3<float> v1, Vec3<float> v2) {
            float product = 0.0f;

            product = (
                v1.t1 * v2.t1 +
                v1.t2 * v2.t2 + 
                v1.t3 * v2.t3
            );

            return product;
        }

        float magnitude(Vec3<float> v) {
            return std::sqrtf(std::powf(v.t1, 2) + std::powf(v.t2, 2) + std::powf(v.t3, 2));
        }

        float cos_angle(Vec3<float> v1, Vec3<float> v2) {
            float dot = math::vector::dot_product(v1, v2);
            float v1Mag = math::vector::magnitude(v1);
            float v2Mag = math::vector::magnitude(v2);

            if(v1Mag * v2Mag == 0) {
                return 0.0f;
            }

            return (dot / (v1Mag * v2Mag));
        }

        Vec3<float> normalise(Vec3<float> v) {
            Vec3<float> normalised = v;
            float magnitude = math::vector::magnitude(v);

            normalised.t1 /= magnitude;
            normalised.t2 /= magnitude;
            normalised.t3 /= magnitude;

            return normalised;
        }

    }
}



