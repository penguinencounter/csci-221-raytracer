#pragma once
#include "colorv2.hpp"
#include "shape.hpp"
#include "vector.hpp"
#include <memory>
#include <vector>

#include "camera.hpp"

class Scene {
private:
    // TODO: add camera information

    float ambient;
    float specular_intensity;
    float specular_power;
    Vector light_pos;
    sRGB background_color;
    std::vector<std::unique_ptr<Shape>> shapes;
    Camera camera;

    bool in_shadow(Vector pt);
    sRGB ray_color_helper(Ray r, int depth);
    float ambient_strength(float refl);
    float diffuse_strength(Ray col, float refl);
    float specular_strength(Ray col, Vector dir);

public:
    Scene();
    Scene(float ambient, float specular_intensity, float specular_power, Vector light_pos, sRGB background_color, const Camera &camera);
    sRGB ray_color(Ray r);
    void add_shape(std::unique_ptr<Shape> &&s);
};
