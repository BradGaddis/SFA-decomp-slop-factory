#include "types.h"

s32 fn_80122848(void *, M2C_UNK, f32);                            /* extern */
extern f32 lbl_80385B08;
extern const f32 lbl_8038A80C;

s32 fn_801227AC(void *arg0, M2C_UNK arg1, f32 farg0) {
    f32 temp_f2;
    f32 temp_f2_2;
    u16 temp_r3;

    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3 & 0x100) && !(temp_r3 & 1)) {
        return 0;
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x11C);
    if (temp_f2 > lbl_8038A80C) {
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f2 - lbl_80385B08);
        return 0;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1C6) > 1) {
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x1C8);
        if (temp_f2_2 > lbl_8038A80C) {
            M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) (temp_f2_2 - lbl_80385B08);
            return 0;
        }
        M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) lbl_8038A80C;
        goto block_9;
    }
block_9:
    return fn_80122848(arg0, arg1, farg0);
}
