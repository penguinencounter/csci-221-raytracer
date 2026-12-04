#pragma once
#include "ray.hpp"
#include "vector.hpp"

class Camera {
public:
    Vector position;
    int h_res;
    int v_res;

    Camera() = delete;

    Camera(Vector pos, int h_res, int v_res);

    Camera(Camera const &) = default;

    Camera(Camera &&) = default;

    Camera &operator=(Camera const &) = delete;

    Camera &operator=(Camera &&) = delete;

    ~Camera() = default;

    Ray make_ray(int x, int y) const;
};
