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
    // TODO: make max reflections a field rather than a constant (?)

    float ambient;
    float specular_intensity;
    float specular_power;
    Vector light_pos;
    sRGB background_color;
    std::vector<std::unique_ptr<Shape>> shapes;
    Camera camera;

    // Checks whether a point is in shadow.
    bool in_shadow(Vector pt) const;

    // Helper function for getting the color of a ray. Returns #000000 if depth is higher than maximum, otherwise recurs with depth-1 on reflected ray.
    sRGB ray_color_helper(Ray r, int depth) const;

    // Gets the strength of ambient lighting depending on a shape's reflectivity.
    float ambient_strength(float refl) const;

    // Gets the strength of diffuse lighting depending on collision vector & reflectivity.
    float diffuse_strength(Ray col, float refl) const;

    // Gets the strength of specular lighting depending on normal vector & original ray.
    float specular_strength(Ray col, Vector dir) const;

public:
    // Constructs an empty scene with some arbitrary parameters.
    Scene();

    // Constructs an empty scene from an incomprehensible list of parameters.
    Scene(float ambient, float specular_intensity, float specular_power, Vector light_pos, sRGB background_color, const Camera &camera);

    // Gets the final color of the given ray.
    sRGB ray_color(Ray r) const;

    // Adds a shape to the scene.
    void add_shape(std::unique_ptr<Shape> &&s);

    // Adds a shape to the scene.
    template<typename T>
    void add_shape(T &&structure);

    // Gets the color of specified pixel.
    sRGB get_pixel(int x, int y) const;
};

template<typename T>
void Scene::add_shape(T &&structure) {
    std::unique_ptr<Shape> shape = std::make_unique<T>(structure);
    add_shape(std::move(shape));
}
