#include "types.h"

extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8001FEA8(u16, u32);
extern void fn_12_E74(void);
extern u8 lbl_802B2900[];
extern u8 lbl_12_rodata_88[];

void fn_12_DF4(void *arg0) {
    u8 *r = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    u32 i;

    if (r != 0) {
        *(void **) (r + 0x28) = fn_12_E74;
        for (i = 0; i < 0x28u; i++) {
            fn_8001FEA8(*(u16 *) (lbl_12_rodata_88 + i * 8),
                        *(u32 *) (lbl_12_rodata_88 + i * 8 + 4));
        }
    }
}
