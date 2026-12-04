#include <cassert>
#include <iostream>

#include "src/colorv2.hpp"
#include "src/shape.hpp"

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
}
