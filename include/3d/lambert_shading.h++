#pragma once
#include "../colour/colour.h++"
#include "./3d/face3d.h++"
#include "../math/math.h++"

namespace lambert_shading {
    
    Colour shade_triangle(Face3D triangle, Colour colour, Vec3<float> lightCoords, float lightIntensity = 1.0f, float amblientLight = 0.5) {

        Vec3<float> tCentre = triangle.centre_coord();
        Vec3<float> n = math::vector::normalise(triangle.normal_vector());
        Vec3<float> v = math::vector::normalise({
            lightCoords.t1 - tCentre.t1,
            lightCoords.t2 - tCentre.t2,
            lightCoords.t3 - tCentre.t3,
        });

        float brightnessFactor = amblientLight + lightIntensity * std::max(0.0f, math::vector::cos_angle(n, v));

        Colour newColour = colour;
        newColour.adjust_brightness(std::min(std::max(0.0f, brightnessFactor), 1.0f));

        return newColour;
    }

};

