#include "src/scene.hpp"
#include <memory>

static std::unique_ptr<Scene> scene_definition() {
    const Camera camera = {{.5f, -1.f, .5f}, 512, 512};
    auto scene = std::make_unique<Scene>(Scene{
        .2f, .5f, 8.f,
        {0.f, -.5f, 1.f}, {135, 206, 235},
        camera
    });

    // ADD SHAPES HERE
    scene->add_shape(Plane{
        {255, 255, 255}, 0.f, {0, 0, 0}, {0, 0, 1}
    });
    scene->add_shape(Sphere{
        {255, 0, 0}, .3f, {.25f, .45f, .4f}, .4f
    });
    scene->add_shape(Sphere{
        {0, 255, 0}, 0, {1.f, 1.f, .25f}, .25f
    });
    scene->add_shape(Sphere{
        {0, 0, 255}, .7f, {.8f, .3f, .15f}, .15f
    });

    return scene;
}

int main() {
    auto scene = scene_definition();
}
