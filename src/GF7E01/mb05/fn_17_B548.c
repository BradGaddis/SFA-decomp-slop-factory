#include "types.h"

extern void fn_80067B58(s32);

void fn_17_B548(u8 *p) {
    s16 v = *(s16 *)(p + 0xDC);
    if (v >= 0) {
        fn_80067B58(v);
    }
}
