#pragma once
#include "ray.hpp"
#include "vector.hpp"

class Camera {
public:
    Vector position;
    float hfov;
    int h_res;
    int v_res;
    Vector basis_right;
    Vector basis_up;
    Vector screen_center;
    Vector top_left;
    float width;
    float height;

    Camera() = delete;

    Camera(Vector pos, Vector facing, float hfov, int h_res, int v_res);

    Camera(Camera const &) = default;

    Camera(Camera &&) = default;

    Camera &operator=(Camera const &) = delete;

    Camera &operator=(Camera &&) = delete;

    ~Camera() = default;

    Ray make_ray(int x, int y) const;
};
