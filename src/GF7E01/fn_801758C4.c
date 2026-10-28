#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FB050;
extern u32 lbl_803869F0;
extern void *lbl_80386A1C;

u32 fn_801758C4(u32 arg0) {
    u32 *temp_r4;
    u32 *temp_r3;

    u32 *base;
    u32 v;

    base = (u32 *) &lbl_802FB050;
    if (lbl_803869F0 != 0U) {
        temp_r4 = (u32 *) (M2C_FIELD(base, u32 *, 0x20) + (arg0 * 8));
        temp_r3 = (u32 *) M2C_FIELD(temp_r4, u32 *, 4);
        if (temp_r3 == NULL) {
            M2C_FIELD(temp_r4, u32 *, 0) = lbl_803869F0;
        } else {
            M2C_FIELD(temp_r3, u32 *, 4) = lbl_803869F0;
        }
        v = (u32) lbl_80386A1C;
        M2C_FIELD(temp_r4, u32 *, 4) = v;
        lbl_803869F0 = 0U;
        return v;
    }
    return arg0;
}
