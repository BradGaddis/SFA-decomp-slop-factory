#include "types.h"

s32 fn_80122848(void *, void *, f32);               /* extern */
extern f32 lbl_80385B08;
extern f32 lbl_8038A80C;

s32 fn_8012270C(void *arg0, void *arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r0;
    u16 temp_r5;

    temp_r5 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r5 & 0x100) && !(temp_r5 & 1)) {
        var_r0 = 0;
    } else {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
        if (temp_f1 > lbl_8038A80C) {
            var_r0 = 0;
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
        } else if ((s8) M2C_FIELD(arg0, u8 *, 0x1C6) > 1) {
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x1C8);
            if (temp_f1_2 > lbl_8038A80C) {
                var_r0 = 0;
                M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) (temp_f1_2 - lbl_80385B08);
            } else {
                M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) lbl_8038A80C;
                goto block_9;
            }
        } else {
block_9:
            var_r0 = fn_80122848(arg0, arg1, lbl_8038A80C);
        }
    }
    return var_r0;
}
