#include "types.h"

extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_13_1E4(void);
extern void fn_13_2A50(void);
extern s32 fn_13_2A28(u32, void *);
extern u8 lbl_802B2900[];
extern u8 lbl_13_rodata_70[];

void fn_13_160(u8 *p) {
    u8 *r = fn_8003D1D4(lbl_802B2900, p, -1, 0x400);
    u32 i;
    if (r != 0) {
        *(void **)(r + 0x28) = fn_13_1E4;
        fn_13_2A50();
        for (i = 0; i < 0x14; i++) {
            fn_13_2A28(*(u16 *)(lbl_13_rodata_70 + i * 8),
                       *(void **)(lbl_13_rodata_70 + i * 8 + 4));
        }
    }
}
