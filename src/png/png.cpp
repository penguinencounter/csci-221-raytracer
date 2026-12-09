#include "png.hpp"

#include <string>
#include <stdexcept>
#include "./crc32.hpp"
#include "adler32.hpp"
#include "zlib_deflate.hpp"

using cbuf = std::vector<uint8_t>;

static void insert_bulk(cbuf &vc, const std::string &str) {
    for (uint8_t c: str) {
        vc.push_back(c);
    }
}

static void write_u32(cbuf &into, const uint32_t value) {
    into.push_back(static_cast<char>(value >> 24));
    into.push_back(static_cast<char>(value >> 16));
    into.push_back(static_cast<char>(value >> 8));
    into.push_back(static_cast<char>(value));
}

static void write_chunk(cbuf &into, const std::string &type, const cbuf &content) {
    write_u32(into, content.size());
    cbuf crc_over{};
    crc_over.reserve(content.size() + 4);
    insert_bulk(crc_over, type);
    crc_over.append_range(content);
    const uint32_t crc = crc32_byte(crc_over.data(), crc_over.size());
    into.append_range(crc_over);
    write_u32(into, crc);
}

// IHDR chunk (Image HeaDeR)
// color properties: truecolor RGB no-A (type 2) with bit depth 8
// compression: deflate (method 0)
// filter: default (method 0)
// interlace: no (interlace 0)
static void IHDR(cbuf &into, const uint32_t width, const uint32_t height) {
    cbuf content{};
    write_u32(content, width);
    write_u32(content, height);
    content.push_back(8); // bit depth
    content.push_back(2); // color type
    content.push_back(0); // compression method
    content.push_back(0); // filter method
    content.push_back(0); // interlace method
    write_chunk(into, "IHDR", content);
}

static void sRGB(cbuf &into) {
    cbuf content{};
    content.push_back(3); // absolute colorimetric
    write_chunk(into, "sRGB", content);
}

static void IEND(cbuf &into) {
    write_chunk(into, "IEND", {});
}

void PNGBitmap::configure(uint32_t w, uint32_t h, struct sRGB color) {
    grid.clear();
    width = w;
    height = h;
    for (size_t y = 0; y < h; y++) {
        grid.emplace_back(w, color);
    }
}

void PNGBitmap::set_pixel(uint32_t x, uint32_t y, struct sRGB color) {
    grid[y][x] = color;
}

bool PNGBitmap::check_integrity() const {
    if (grid.size() != height) return false;
    return std::all_of(grid.begin(), grid.end(), [&](auto const &row) {
        return row.size() == width;
    });
}

cbuf PNGBitmap::encode() const {
    if (!check_integrity()) throw std::runtime_error("integrity check failed");
    cbuf result{};
    insert_bulk(result, "\x89PNG\r\n\x1a\n");
    IHDR(result, width, height);
    sRGB(result);

    cbuf img_data{};
    for (auto const &row: grid) {
        img_data.push_back(0); // filter type 0
        for (auto const &color: row) {
            img_data.push_back(color.r);
            img_data.push_back(color.g);
            img_data.push_back(color.b);
        }
    }
    const uint32_t adler = adler32(img_data.data(), img_data.size());
    const cbuf idat = wrap_zlib(deflate(img_data), adler);
    write_chunk(result, "IDAT", idat);

    IEND(result);
    return result;
}
