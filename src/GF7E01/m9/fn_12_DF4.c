#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_12_rodata_88[];
extern void *fn_8003D1D4(void *, u32, s32, s32);
extern void fn_12_E74(void);
extern void fn_8001FEA8(u16, u32);

void fn_12_DF4(u32 arg0) {
    u32 p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);

    if (p != 0) {
        u32 i;

        *(u32 *) (p + 0x28) = (u32) fn_12_E74;
        for (i = 0; i < 0x28; i++) {
            fn_8001FEA8(*(u16 *) (lbl_12_rodata_88 + i * 8),
                        *(u32 *) (lbl_12_rodata_88 + i * 8 + 4));
        }
    }
}
