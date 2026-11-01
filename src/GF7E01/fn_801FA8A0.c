#include "types.h"

u8 *fn_801FA8A0(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *s = arg1 - 1;
    u8 *d = arg0 - 1;
    u8 c;

    arg2 += 1;
    while (--arg2 != 0) {
        c = *++s;
        *++d = c;
        if (c == 0) {
            while (--arg2 != 0) {
                *++d = 0;
            }
            return arg0;
        }
    }
    return arg0;
}
