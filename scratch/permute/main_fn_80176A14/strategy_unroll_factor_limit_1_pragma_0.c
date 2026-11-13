#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_8012D470();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FBAC0;
extern u32 lbl_80386A44;

u32 fn_80176A14(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 sp8;
    s32 temp_r3;
    s32 var_r0;
    u32 temp_r27;
    u32 var_r26;
    u32 var_r28;
    u32 var_r29;

    var_r26 = arg2;
    sp8 = farg0;
    temp_r27 = var_r26;
    temp_r3 = M2C_BITWISE(s32, sp8) & 0x7F800000;
    switch (temp_r3) {                              /* irregular */
    case 0x7F800000:
        if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        break;
    case 0x0:
        if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
            var_r0 = 5;
        } else {
            var_r0 = 3;
        }
        break;
    default:
        var_r0 = 4;
        break;
    }
    if (var_r0 == 1) {
        return -1U;
    }
    if ((u32) M2C_FIELD(&lbl_802FBAC0, u32 *, 0) >= (u32) lbl_80386A44) {
        return -1U;
    }
    var_r29 = arg0;
    var_r28 = 0U;
loop_19:
    if (var_r28 < arg1) {
        if (var_r26 & 1) {
            DCFlushRangeNoSync(M2C_FIELD(var_r29, u32 *, 0), M2C_FIELD(var_r29, u32 *, 4), ((s32)0));
        }
        var_r26 = var_r26 >> 1U;
        var_r29 += 8;
        var_r28 += 1;
        goto loop_19;
    }
    if (temp_r27 != 0) {
        fn_8012D470();
    }
    M2C_FIELD(M2C_FIELD(&lbl_802FBAC0, u32 *, 0x1C) + (M2C_FIELD(&lbl_802FBAC0, u32 *, 0) * 8), M2C_UNK *, 0) = farg0;
    M2C_FIELD((M2C_FIELD(&lbl_802FBAC0, u32 *, 0x1C) + (M2C_FIELD(&lbl_802FBAC0, u32 *, 0) * 8)), u32 *, 4) = fn_80175658(arg0, arg1, M2C_FIELD(&lbl_802FBAC0, u32 *, 0x1C), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(&lbl_802FBAC0, u32 *, 0) = (u32) (M2C_FIELD(&lbl_802FBAC0, u32 *, 0) + 1);
    return 0U;
}
