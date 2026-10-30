#include "types.h"

__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802B2900;
__declspec(section ".data") extern const f32 lbl_4_rodata_FC;

extern u8 *fn_8003D1D4(void *, u32, s32, u32);
extern void fn_4_1CC0(void);

void fn_4_1C54(void) {
    u8 *p;

    if (*(u32 *)(lbl_802A2B60 + 0x178) == 0) {
        return;
    }
    p = fn_8003D1D4(&lbl_802B2900, *(u32 *)(lbl_802A2B60 + 0x178), -1, 0x40);
    if (p != NULL) {
        *(u32 *)(p + 0x20) = (u32)fn_4_1CC0;
        *(u32 *)(p + 0x38) = 3;
        *(f32 *)(p + 0x3C) = lbl_4_rodata_FC;
    }
}
