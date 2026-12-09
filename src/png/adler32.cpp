#include "adler32.hpp"

constexpr static int BASE = 65521;

// from rfc1950: https://www.rfc-editor.org/info/rfc1950/#section-9
uint32_t update_adler32(const uint32_t adler, const uint8_t *buf, const std::size_t len) {
    uint32_t s1 = adler & 0xFFFF;
    uint32_t s2 = (adler >> 16) & 0xFFFF;
    for (std::size_t n = 0; n < len; n++) {
        s1 = (s1 + buf[n]) % BASE;
        s2 = (s2 + s1) % BASE;
    }
    return (s2 << 16) + s1;
}

uint32_t adler32(const uint8_t *buf, const std::size_t len) {
    return update_adler32(1, buf, len);
}
