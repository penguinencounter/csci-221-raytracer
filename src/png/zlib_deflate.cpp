#include "zlib_deflate.hpp"

#include <cstdint>
#include <stdexcept>

// zlib: https://www.rfc-editor.org/info/rfc1950/
// deflate: https://www.rfc-editor.org/info/rfc1951/

std::vector<uint8_t> wrap_zlib(std::vector<uint8_t> const &content, uint32_t adler) {
    constexpr static uint8_t CMF = 0b0111'1000; // info: 7. method: 8
    constexpr static uint8_t FLG = 0b00'0'00001; // level: 0. dict: no. check bits: 1
    static_assert((CMF * 0x100 + FLG) % 31 == 0);

    std::vector<uint8_t> result{};
    result.push_back(CMF);
    result.push_back(FLG);
    result.append_range(content);
    result.push_back(static_cast<uint8_t>(adler >> 24));
    result.push_back(static_cast<uint8_t>(adler >> 16));
    result.push_back(static_cast<uint8_t>(adler >> 8));
    result.push_back(static_cast<uint8_t>(adler));
    return result;
}

namespace {
    struct bitstream {
        uint64_t scratchpad;
        uint8_t bits;
        std::vector<uint8_t> stream;

        bitstream() : scratchpad(0), bits(0), stream({}) {
        }

        void reset() {
            scratchpad = 0;
            bits = 0;
            stream.clear();
        }

        void autoflush() {
            while (bits >= 8) {
                stream.push_back(static_cast<uint8_t>(scratchpad & 0xFF));
                scratchpad >>= 8;
                bits -= 8;
            }
        }

        void flush() {
            autoflush();
            if (bits > 0) {
                bits = 8;
                autoflush();
            }
        }

        void bit(const bool is_1) {
            scratchpad |= (is_1 ? 1 : 0) << bits;
            bits++;
            autoflush();
        }

        void insert(const uint32_t input, const uint8_t actual_width) {
            scratchpad |= input << bits;
            bits += actual_width;
            autoflush();
        }

        template<uint8_t bits>
        void insert(const uint32_t input) {
            static_assert(bits <= 32);
            insert(input, bits);
        }
    };
}

std::vector<uint8_t> deflate(std::vector<uint8_t> const &content) {
    if (content.empty()) throw std::runtime_error("no content to 'compress'");
    std::vector<uint8_t> result{};
    size_t n_blocks = content.size() / 0xFFFF;
    if (content.size() % 0xFFFF > 0) n_blocks++;

    bitstream s{};
    for (size_t i = 0; i < n_blocks; i++) {
        const bool is_last = i == n_blocks - 1;
        const size_t offset = i * 0xFFFF;
        const size_t blocksize = is_last ? content.size() % 0xFFFF : 0xFFFF;
        s.reset();
        s.bit(i == n_blocks - 1); // bfinal: yes
        s.insert<2>(0); // btype: 0 (no compr)d
        s.flush();
        result.append_range(s.stream);
        result.push_back(static_cast<uint8_t>(blocksize >> 8));
        result.push_back(static_cast<uint8_t>(blocksize));
        result.push_back(static_cast<uint8_t>(~blocksize >> 8));
        result.push_back(static_cast<uint8_t>(~blocksize));
        result.insert(
            result.end(),
            content.begin() + static_cast<std::ptrdiff_t>(offset),
            content.begin() + static_cast<std::ptrdiff_t>(offset + blocksize)
        );
    }
    return result;
}
