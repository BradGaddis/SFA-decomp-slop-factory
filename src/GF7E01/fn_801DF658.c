#include "types.h"

extern s64 __div2i(s64, s64);

s64 fn_801DF658(s64 a, s64 b, s64 c) {
    s32 sign;
    s64 q;

    if (c == 0) {
        if ((a ^ b) >= 0) {
            return 0x7FFFFFFFFFFFFFFFLL;
        }
        return (s64) 0x8000000000000000LL;
    }
    sign = 1;
    if (a < 0) {
        a = -a;
        sign = -1;
    }
    if (b < 0) {
        b = -b;
        sign = -sign;
    }
    if (c < 0) {
        c = -c;
        sign = -sign;
    }
    q = (a * b + c / 2) / c;
    if (sign < 0) {
        q = -q;
    }
    return q;
}
