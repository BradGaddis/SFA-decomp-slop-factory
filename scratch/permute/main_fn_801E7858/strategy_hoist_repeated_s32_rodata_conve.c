#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021BF78;
__declspec(section ".data") extern s32 lbl_80298308;
__declspec(section ".data") extern M2C_UNK lbl_80380860;

u32 fn_801E7858(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 *var_r10;
    f32 *var_r6;
    f32 *var_r7;
    f32 *var_r8;
    f32 *var_r9;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_ctr;
    s32 var_r5;

    M2C_FIELD(&lbl_80380860, s32 *, 0x1420) = a = (s32) lbl_80298308;   /* once, before the first call that uses it */;
    var_r6 = (float *) ((u8 *)&lbl_80380860 + 0x1020);
    var_r7 = (float *) ((u8 *)&lbl_80380860 + 0xC04);
    var_r8 = (float *) ((u8 *)&lbl_80380860 + 0x804);
    var_r9 = (float *) ((u8 *)&lbl_80380860 + 4);
    var_r10 = (float *) ((u8 *)&lbl_80380860 + 0x404);
    var_r5 = 0;
    var_ctr = 0x100;
loop_1:
    temp_r4 = var_r5 - 0x10;
    temp_r0 = var_r5 - 0x80;
    var_r5 += 1;
    *var_r7 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x3C) * (f32) temp_r0;
    var_r7 += 4;
    *var_r8 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x38) * (f32) temp_r0;
    var_r8 += 4;
    *var_r6 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x84) * (f32) temp_r4;
    var_r6 += 4;
    *var_r9 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x48) * (f32) temp_r0;
    var_r9 += 4;
    *var_r10 = M2C_FIELD(&lbl_8021BF78, f32 *, 0x44) * (f32) temp_r0;
    var_r10 += 4;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    return 0x43300000U;
}
