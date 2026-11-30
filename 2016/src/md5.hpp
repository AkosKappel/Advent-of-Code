// MD5 (RFC 1321), used by the puzzles that mine hashes.
#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>

namespace aoc {

namespace md5_detail {

// Per-step shift amounts and the constants floor(abs(sin(i + 1)) * 2^32).
inline constexpr std::array<int, 64> SHIFT = {
    7,  12, 17, 22, 7,  12, 17, 22, 7,  12, 17, 22, 7,  12, 17, 22, 5,  9,  14, 20, 5,  9,
    14, 20, 5,  9,  14, 20, 5,  9,  14, 20, 4,  11, 16, 23, 4,  11, 16, 23, 4,  11, 16, 23,
    4,  11, 16, 23, 6,  10, 15, 21, 6,  10, 15, 21, 6,  10, 15, 21, 6,  10, 15, 21,
};

inline constexpr std::array<uint32_t, 64> K = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be, 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
};

// Which message word each step reads.
inline constexpr std::array<int, 64> INDEX = {
    0,  1,  2,  3,  4, 5, 6,  7, 8,  9,  10, 11, 12, 13, 14, 15, 1, 6,  11, 0, 5, 10,
    15, 4,  9,  14, 3, 8, 13, 2, 7,  12, 5,  8,  11, 14, 1,  4,  7, 10, 13, 0, 3, 6,
    9,  12, 15, 2,  0, 7, 14, 5, 12, 3,  10, 1,  8,  15, 6,  13, 4, 11, 2,  9,
};

inline void process_block(std::array<uint32_t, 4> &state, const uint8_t *block) {
    uint32_t m[16];
    for (int i = 0; i < 16; i++) {
        m[i] = uint32_t{block[i * 4]} | uint32_t{block[i * 4 + 1]} << 8 |
               uint32_t{block[i * 4 + 2]} << 16 | uint32_t{block[i * 4 + 3]} << 24;
    }
    uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
    // One step: mix in the round function's value `f`, then rotate the registers.
    auto step = [&](int i, uint32_t f) {
        f += a + K[i] + m[INDEX[i]];
        a = d;
        d = c;
        c = b;
        b += std::rotl(f, SHIFT[i]);
    };
    // A separate loop per round keeps each round's function out of the inner branch.
    for (int i = 0; i < 16; i++) {
        step(i, (b & c) | (~b & d));
    }
    for (int i = 16; i < 32; i++) {
        step(i, (d & b) | (~d & c));
    }
    for (int i = 32; i < 48; i++) {
        step(i, b ^ c ^ d);
    }
    for (int i = 48; i < 64; i++) {
        step(i, c ^ (b | ~d));
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

} // namespace md5_detail

inline std::array<uint8_t, 16> md5(std::string_view data) {
    std::array<uint32_t, 4> state = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
    const auto *bytes = reinterpret_cast<const uint8_t *>(data.data());
    size_t whole = data.size() / 64 * 64;
    for (size_t i = 0; i < whole; i += 64) {
        md5_detail::process_block(state, bytes + i);
    }
    // Pad the rest with a 1 bit, zeros and the bit length, in one or two blocks.
    uint8_t tail[128] = {};
    size_t rest = data.size() - whole;
    std::memcpy(tail, bytes + whole, rest);
    tail[rest] = 0x80;
    size_t tail_length = rest < 56 ? 64 : 128;
    uint64_t bits = uint64_t{data.size()} * 8;
    for (int i = 0; i < 8; i++) {
        tail[tail_length - 8 + i] = static_cast<uint8_t>(bits >> (8 * i));
    }
    for (size_t i = 0; i < tail_length; i += 64) {
        md5_detail::process_block(state, tail + i);
    }
    std::array<uint8_t, 16> digest;
    for (int i = 0; i < 16; i++) {
        digest[i] = static_cast<uint8_t>(state[i / 4] >> (8 * (i % 4)));
    }
    return digest;
}

// Writes the digest as 32 lowercase hex digits to `out`.
inline void to_hex(const std::array<uint8_t, 16> &digest, char *out) {
    constexpr std::string_view DIGITS = "0123456789abcdef";
    for (int i = 0; i < 16; i++) {
        out[2 * i] = DIGITS[digest[i] >> 4];
        out[2 * i + 1] = DIGITS[digest[i] & 15];
    }
}

inline std::string md5_hex(std::string_view data) {
    std::string hex(32, ' ');
    to_hex(md5(data), hex.data());
    return hex;
}

} // namespace aoc
