#include <iostream>

#include "src/colorv2.hpp"
#include "src/shape.hpp"

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv) {
    std::cout << "Hello, world!\n";
    sRGB myColor(0xFFFFFF);
    [[maybe_unused]] auto myOtherColor = myColor.with({}, 2, {});
    Sphere sp { { 0, 0, 0 }, 0.0f, Vector(3, 4, 5), 3.0f };
    Ray r { {}, { 0.62, 0.79, 1.0 } };
    std::optional<Ray> col = sp.collide(r);

    if(col) {
        std::cout << *col << std::endl;
    }
}
