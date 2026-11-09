#include "types.h"

extern u8 lbl_80364774[];
extern void fn_8014CB88(s32);

void fn_801ACD20(u32 arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x10; i++) {
        u8 *p = &lbl_80364774[i * 0xE8];
        for (j = 0; j < 2; j++) {
            if (arg0 == *(u32 *)(p + 8)) {
                s32 *t = (s32 *)((u8 *)&lbl_80364774 + i * 0xE8 + j * 4);
                fn_8014CB88(*(t += 2));
                *t = 0;
                return;
            }
            p += 4;
        }
    }
}
