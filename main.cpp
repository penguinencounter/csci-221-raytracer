#include <cassert>
#include <iostream>
#include <memory>

#include "src/colorv2.hpp"
#include "src/shape.hpp"
#include "src/scene.hpp"

void test_collide(Shape const &s, Ray const &r, bool expect_collide) {
    std::optional<Ray> col = s.collide(r);
    if(col) {
        std::cout << *col << std::endl;
    } else {
        std::cout << "collision failed" << std::endl;
    }
    assert(expect_collide != !col);
}

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv) {
    std::cout << "Hello, world!\n";
    sRGB myColor(0xFFFFFF);
    [[maybe_unused]] auto myOtherColor = myColor.with({}, 2, {});

    Sphere sp { { 0, 0, 0 }, 0.0f, Vector(3, 4, 5), 3.0f };
    Plane pl { { 0, 0, 0 }, 0.0f, { 5, 5, 0 }, Vector(0, -1, -2).normalized() };
    Ray r { {}, { 0.62, 0.79, 1.0 } };
    Ray r2 { { -1, 0, 0 }, { 0, 3, 2 } };
    Ray r3 { {}, { -2, -3, -4 } };

    test_collide(sp, r, true);
    test_collide(sp, r2, false);
    test_collide(sp, r3, false);
    test_collide(pl, r, true);
    test_collide(pl, r2, true);
    test_collide(pl, r3, false);

    Camera c { {0, 0, 0}, 512, 512 };
    Scene s { 0.3, 0.7, 5, { 0, 0, 0 }, { 32, 43, 54 }, c};
    auto bottom = std::unique_ptr<Shape>(new Plane({ 255, 255, 0 }, 0.7f, { 0, -5, 0 }, { 0, 1, 0 }));
    auto top = std::unique_ptr<Shape>(new Plane({ 0, 255, 255 }, 0.7f, { 0, 5, 0 }, { 0, -1, 0 }));
    auto sph1 = std::unique_ptr<Shape>(new Sphere({ 255, 0, 255 }, 0.7f, { 2, 1, 1 }, 1.5f ));
    auto sph2 = std::unique_ptr<Shape>(new Sphere({ 255, 255, 255 }, 0.7f, { -2, -2, 5 }, 2.0f ));

    s.add_shape(std::move(bottom));
    s.add_shape(std::move(top));
    s.add_shape(std::move(sph1));
    s.add_shape(std::move(sph2));

    sRGB c1 = s.ray_color({ { 99, 0, 99 }, { 0, 1, 1 } }); // test infinite reflections
    std::cout << c1 << std::endl;
    sRGB c2 = s.ray_color({ { 0, 0, 0}, { 2.14f, 0.12f, 0.5f } }); // this probably tests something meaningful i think
    std::cout << c2 << std::endl;
    assert(s.ray_color({ { 99, 0, 99 }, { 1, 0, 0 } }) == sRGB(32, 43, 54)); // test background color
}
