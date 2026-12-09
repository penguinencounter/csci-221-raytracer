#pragma once
#include <cstdint>
#include <vector>

// the worst compression you've ever seen!

// zlib: https://www.rfc-editor.org/info/rfc1950/
// deflate: https://www.rfc-editor.org/info/rfc1951/

std::vector<uint8_t> wrap_zlib(std::vector<uint8_t> const &content, uint32_t adler);

std::vector<uint8_t> deflate(std::vector<uint8_t> const &content);
