#include "types.h"

u8 *fn_801FA828(u8 *arg0, const u8 *arg1, u32 arg2) {
    const u8 *s = arg1 - 1;
    u8 *d = arg0 - 1;
    u8 c;

    while (*++d != 0) {
    }
    d -= 1;
    arg2 += 1;
    while (--arg2 != 0) {
        c = *++s;
        *++d = c;
        if (c == 0) {
            d -= 1;
            break;
        }
    }
    *++d = 0;
    return arg0;
}
