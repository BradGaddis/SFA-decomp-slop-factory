#include "types.h"

extern void fn_80067B58(s32);

void fn_12_5544(u8 *arg0) {
    u8 *p = arg0;
    s32 i;

    for (i = 0; i < *(s8 *) (arg0 + 0x378);) {
        s32 v = *(s32 *) (p + 0x34);
        if (v >= 0) {
            fn_80067B58(v);
        }
        i++;
        p += 0xC0;
    }
}
