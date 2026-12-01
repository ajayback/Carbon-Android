#pragma once

#include <cstdint>

namespace core {

constexpr uint64_t MultiplyHigh(uint64_t a, uint64_t b) {
#if defined(__SIZEOF_INT128__)
    return static_cast<uint64_t>((static_cast<unsigned __int128>(a) * b) >> 64);
#else
    const uint64_t a0 = uint32_t(a), a1 = a >> 32;
    const uint64_t b0 = uint32_t(b), b1 = b >> 32;
    const uint64_t p00 = a0 * b0;
    const uint64_t p01 = a0 * b1;
    const uint64_t p10 = a1 * b0;
    const uint64_t p11 = a1 * b1;
    const uint64_t middle = (p00 >> 32) + uint32_t(p01) + uint32_t(p10);
    return p11 + (p01 >> 32) + (p10 >> 32) + (middle >> 32);
#endif
}

}  // namespace core
