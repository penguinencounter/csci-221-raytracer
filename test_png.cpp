#include "src/png/png.hpp"

#include <fstream>

int main() {
    PNGBitmap bitmap{};
    bitmap.configure(8, 8);
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            sRGBf col{static_cast<float>(x) / 7.f, 0.f, static_cast<float>(y) / 7.f};
            bitmap.set_pixel(x, y, sRGB(col));
        }
    }

    const auto content = bitmap.encode();
    std::ofstream out{};
    out.open("test.png");
    for (const auto b: content) {
        out << b;
    }
    out.close();
}
