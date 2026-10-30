#include "types.h"

extern void fn_17_3BF4(u8 *, s32);
extern const f32 lbl_17_rodata_C0;
extern f32 lbl_17_rodata_C8;

void fn_17_3B50(u8 *p) {
    u8 *q = *(u8 **)(p + 0x38);
    s32 idx = *(s32 *)(q + 0x150);
    f32 sum = lbl_17_rodata_C0;
    s32 i;
    for (i = 2; i != 0; i--) { {
        u8 *e = q + idx * 8 + 0x158;
        sum += *(f32 *)e;
        if (*(s16 *)(e + 4) == 1 && *(u8 *)(e + 7) == 0) {
            if (sum <= lbl_17_rodata_C8) {
                fn_17_3BF4(p, *(u8 *)(e + 6));
                *(u8 *)(e + 7) = 1;
            }
            break;
        }
        if (++idx >= 2) {
            idx = 0;
        }
        }
    }
}
