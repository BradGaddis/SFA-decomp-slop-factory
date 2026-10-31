#include "types.h"

extern void *executing_803865F8;
extern u32 lbl_80386628;
extern s32 lbl_8038662C;

u32 CategorizeError(u32 arg0, u32 arg1) {
    u32 temp_r4;

    if ((u32) (arg0 + 0xFFFE0000) == 0x400U) {
        lbl_80386628 = arg0;
        return 1U;
    }
    temp_r4 = arg0 & 0xFFFFFF;
    if (((u32) (temp_r4 + 0xFFFA0000) == 0x2800U) || ((u32) (temp_r4 + 0xFFFE0000) == 0x3A00U) || ((u32) (temp_r4 + 0xFFF50000) == 0x5A01U)) {
        return 0U;
    }
    lbl_8038662C += 1;
    if ((s32) lbl_8038662C == 2) {
        if (temp_r4 == (u32) lbl_80386628) {
            lbl_80386628 = temp_r4;
            return 1U;
        }
        lbl_80386628 = temp_r4;
        return 2U;
    }
    lbl_80386628 = temp_r4;
    if (((u32) (temp_r4 + 0xFFFD0000) == 0x1100U) || ((u32) M2C_FIELD(executing_803865F8, u32 *, 8) == 5U)) {
        return 2U;
    }
    return 3U;
}
