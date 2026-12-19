#ifndef BIT_H_
#define BIT_H_

#include <cstddef>
#include <cstdint>

namespace bit {

    template<typename T> inline size_t popcnt(T a) {
        size_t n    = 0;
        while (a) {
            a = a & (a - 1);
            n++;
        }
        return n;
    }

    template<typename T> inline size_t ntz(T a) {
        if (a) {
            return popcnt((a ^ (a - 1)) >> 1);
        }
        else {
            return sizeof(a);
        }
    }

    inline uint64_t reverse(uint64_t a) {
        a   = ((a & 0xffffffff00000000LLU) >> 32) ^
            ((a & 0x00000000ffffffffLLU) << 32);
        a   = ((a & 0xffff0000ffff0000LLU) >> 16) ^
            ((a & 0x0000ffff0000ffffLLU) << 16);
        a   = ((a & 0xff00ff00ff00ff00LLU) >> 8) ^
            ((a & 0x00ff00ff00ff00ffLLU) << 8);
        a   = ((a & 0xf0f0f0f0f0f0f0f0LLU) >> 4)  ^
            ((a & 0x0f0f0f0f0f0f0f0fLLU) << 4);
        a   = ((a & 0xccccccccccccccccLLU) >> 2)  ^
            ((a & 0x3333333333333333LLU) << 2);
        a   = ((a & 0xaaaaaaaaaaaaaaaaLLU) >> 1)  ^
            ((a & 0x5555555555555555LLU) << 1);
        return a;
    }

    template<typename T> inline size_t bit(T a, size_t i) {
        return (a & (0x01 << i)) > 0;
    }

}

#endif // COCOA_BIT_H_
