#pragma once
#include <vector>

#include "../colorv2.hpp"

class PNGBitmap {
public:
    uint32_t width;
    uint32_t height;
    std::vector<std::vector<sRGB>> grid;

    void configure(uint32_t w, uint32_t h, sRGB color = {255, 0, 255});

    void set_pixel(uint32_t x, uint32_t y, sRGB color);

    bool check_integrity() const;

    [[nodiscard]] std::vector<uint8_t> encode() const;
};
