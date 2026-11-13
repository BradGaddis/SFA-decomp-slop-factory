#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern s32 lbl_80301C48;

s32 fn_8018AA20(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 *var_r5;
    s32 *var_r6;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_ctr;
    s32 var_r8;
    void *temp_r7;
    u32 b0;

    var_r6 = &lbl_80301C48;
    var_r8 = 0;
    do {
        temp_r0 = *var_r6;
        var_r5 = var_r6;
        var_ctr = temp_r0;
        if (temp_r0 > 0) {
            do {
                temp_r0_2 = M2C_FIELD(var_r5, s32 *, 8);
                if (temp_r0_2 != -1) {
                    temp_r0_3 = temp_r0_2 * 0x48;
                    *((u8 *)&lbl_802FD048 + temp_r0_3) = 4;
                    temp_r7 = (u8 *)&lbl_802FD048 + temp_r0_3;
                    M2C_FIELD(temp_r7, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r7, f32 *, 0x14);
                }
                var_r5 += 4;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        var_r8 += 1;
        var_r6 += 0x1E8;
    } while (var_r8 < 0x20);
    fn_8018CE8C(farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    return 0;
}
