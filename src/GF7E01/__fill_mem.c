#include "types.h"

__declspec(section ".init") void __fill_mem(void* dst, int val, u32 n) {
    u8* cp = dst;
    u32 v = (u8)val;
    u32 i;
    u32* wp;

    cp--;

    if (n >= 32) {
        i = ~(u32)cp & 3;

        if (i) {
            n -= i;

            do {
                *++cp = v;
            } while (--i);
        }

        if (v) {
            v |= v << 24 | v << 16 | v << 8;
        }

        wp = (u32*)(cp + 1) - 1;

        i = n >> 5;

        if (i) {
            do {
                int j;
                for (j = 0; j < 8; j++) {
                    *++wp = v;
                }
            } while (--i);
        }

        i = (n & 31) >> 2;

        if (i) {
            do {
                *++wp = v;
            } while (--i);
        }

        cp = (u8*)(wp + 1) - 1;
        n &= 3;
    }

    if (n) {
        do {
            *++cp = v;
        } while (--n);
    }
}
