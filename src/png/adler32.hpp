#pragma once

#include <cstdint>
#include <cstddef>

uint32_t update_adler32(uint32_t adler, const uint8_t *buf, std::size_t len);

uint32_t adler32(const uint8_t *buf, std::size_t len);
