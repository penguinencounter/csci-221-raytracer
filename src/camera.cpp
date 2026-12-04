#include "camera.hpp"

#include <cmath>


Camera::Camera(const Vector pos, const Vector facing, const float hfov, const int h_res, const int v_res)
    : position(pos), hfov(hfov), h_res(h_res), v_res(v_res) {

    const Vector centerpoint = pos + facing.normalized();
    const Vector screenspace_right = facing.cross({0, 1, 0}).normalized();
    const Vector screenspace_up = screenspace_right.cross(facing).normalized();

    const float half_width = std::atan(hfov / 2.0f);
    const float aspect = static_cast<float>(h_res) / static_cast<float>(v_res);
    const float half_height = aspect * half_width;

    screen_center = centerpoint;
    basis_up = screenspace_up;
    basis_right = screenspace_right;
    top_left = centerpoint + screenspace_up * half_height + screenspace_right * -half_width;
    width = half_width * 2;
    height = half_height * 2;
}

Ray Camera::make_ray(const int x, const int y) const {
    const float x_frac = static_cast<float>(x) / static_cast<float>(h_res);
    const float y_frac = static_cast<float>(y) / static_cast<float>(v_res);
    const Vector at = top_left + basis_up * -(y_frac * height) + basis_right * (x_frac * width);
    return {
        .pos = position,
        .vel = at
    };
}
