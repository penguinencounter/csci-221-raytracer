#include "camera.hpp"

Camera::Camera(const Vector pos, const int h_res, const int v_res)
    : position(pos), h_res(h_res), v_res(v_res) {
}

Ray Camera::make_ray(const int x, const int y) const {
    const float x_frac = static_cast<float>(x) / static_cast<float>(h_res);
    const float y_frac = static_cast<float>(y) / static_cast<float>(v_res);
    const Vector at = {x_frac, 0, 1.0f - y_frac};
    return {
        .pos = position,
        .vel = at - position
    };
}
