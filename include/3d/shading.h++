#pragma once
#include "../colour/colour.h++"
#include "./3d/face3d.h++"
#include "../math/math.h++"

namespace shading {
    

    Colour shade_triangle_lambert(Face3D triangle, Colour colour, Vec3<float> lightCoords, float diffuseIntensity) {

        Vec3<float> tCentre = triangle.centre_coord();
        Vec3<float> n = math::vector::normalise(triangle.normal_vector());
        Vec3<float> l = math::vector::normalise({
            lightCoords.t1 - tCentre.t1,
            lightCoords.t2 - tCentre.t2,
            lightCoords.t3 - tCentre.t3
        });
        float nl = math::vector::dot_product(n, l);
        float diffuse = diffuseIntensity * std::max(0.0f, nl);
        float brightnessFactor = diffuse;

        Colour newColour = colour;
        newColour.adjust_brightness(std::min(std::max(0.0f, brightnessFactor), 1.0f));

        return newColour;
    }




    Colour shade_triangle_phong(Face3D triangle, Colour colour, Vec3<float> lightCoords, 
        Camera camera,
        float diffuseIntensity = 1.0f, 
        float shininess = 32.0f,
        float specularIntensity = 0.5f,
        float amblientLight = 0.15) {

        Vec3<float> tCentre = triangle.centre_coord();
        Vec3<float> n = math::vector::normalise(triangle.normal_vector());


        Vec3<float> l = math::vector::normalise({
            lightCoords.t1 - tCentre.t1,
            lightCoords.t2 - tCentre.t2,
            lightCoords.t3 - tCentre.t3
        });
        Vec3<float> v = math::vector::normalise({
            camera.eye.x - tCentre.t1,
            camera.eye.y - tCentre.t2,
            camera.eye.z - tCentre.t3
        });
        float nl = math::vector::dot_product(n, l);

        Vec3<float> r = {
            2.0f * nl * n.t1 - l.t1,
            2.0f * nl * n.t2 - l.t2,
            2.0f * nl * n.t3 - l.t3
        };

        float ambient = amblientLight;

        float diffuse = diffuseIntensity * std::max(0.0f, nl);

        float specular = 0.0f;

        if (nl > 0.0f) {
            specular = specularIntensity * std::pow(
                std::max(0.0f, math::vector::dot_product(r, v)),
                shininess
            );
        }

        float brightnessFactor = ambient + diffuse + specular;

        Colour newColour = colour;
        newColour.adjust_brightness(std::min(std::max(0.0f, brightnessFactor), 1.0f));

        return newColour;
    }

};

