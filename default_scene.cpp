#include "src/scene.hpp"
#include <memory>

static std::unique_ptr<Scene> scene_definition() {
    const Camera camera = {{.5f, -1.f, .5f}, 512, 512};
    auto scene = std::make_unique<Scene>(Scene{
        .2f, .5f, 8.f,
        {0.f, -.5f, 1.f}, {135, 206, 235},
        camera
    });

    scene->add_shape(Plane{
        {255, 255, 255}, 0.f, {0, 0, 0}, {0, 0, 1}
    });
    return scene;
}

int main() {
}
