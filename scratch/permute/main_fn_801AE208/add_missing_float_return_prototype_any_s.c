#include "types.h"

extern M2C_UNK memset();   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219DB0;
__declspec(section ".data") extern M2C_UNK lbl_80365C58;

u32 fn_801AE208(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK *(*temp_r12)(u32, u32, f32, f32);
    M2C_UNK *var_r3_3;
    f32 temp_f27;
    f32 temp_f3_2;
    u32 temp_r3;
    f32 temp_f6;
    f64 temp_f28;
    u32 var_r29;
    f64 temp_f2;
    f64 temp_f31;
    f64 temp_f3;
    f64 temp_f4;
    f64 temp_f4_2;
    s32 temp_r0_3;
    s32 temp_ret;
    s32 var_ctr;
    s32 var_ctr_2;
    u32 var_r28;
    s32 var_r27;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r27;
    f32 temp_f5;
    s32 var_ctr_3;
    u32 var_r5;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r4;
    u32 var_r4_2;
    f64 temp_f29;
    u32 var_r6;

    temp_r27 = arg3 + 0x400;
    memset(arg3, 0, 0x400, &lbl_80219DB0);
    temp_ret = fn_801ADC34();
    if (temp_ret != 1) {
        goto block_2;
    }
    fn_801AE7D0(arg0, arg1, arg2, temp_r27, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_3;
block_2:
    fn_801AEEC0(arg0, arg1, arg2, temp_r27, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_3:
    temp_r12 = M2C_FIELD(arg0, M2C_UNK *(**)(u32, u32, f32, f32), 0x44);
    if (temp_r12 != NULL) {
        goto block_27;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 4) != 0x10) {
        goto block_17;
    }
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x3C);
    var_r3_3 = &lbl_80365C58;
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x40);
    if ((s32) M2C_FIELD(&lbl_80365C58, s32 *, 4) != 1) {
        goto block_10;
    }
    if (0 >= 0x100) {
        goto block_28;
    }
    var_r3 = temp_r27;
    *((s32 *) &var_r4) = arg3;
    var_ctr = 0x10;
loop_8:
    M2C_FIELD(var_r4, u16 *, 0) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 2) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 4) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 4) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 8) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 6) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0xC) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 8) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x10) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0xA) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x14) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0xC) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x18) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0xE) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x1C) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0x10) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x20) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0x12) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x24) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0x14) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x28) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0x16) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x2C) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0x18) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x30) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0x1A) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x34) >> 0xFU);
    M2C_FIELD(var_r4, u16 *, 0x1C) = (u16) ((u32) M2C_FIELD(var_r3, u32 *, 0x38) >> 0xFU);
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x3C);
    var_r3 += 0x40;
    M2C_FIELD(var_r4, u16 *, 0x1E) = (u16) (temp_r0 >> 0xFU);
    var_r4 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_8;
    }
    return var_r3;
block_10:
    var_r5 = temp_r27;
    var_r6 = arg3;
    temp_f4 = M2C_FIELD(&lbl_80219DB0, f64 *, 0xD0) / ((f64) temp_f5 - (f64) temp_f6);
    temp_f4_2 = M2C_FIELD(&lbl_80219DB0, f64 *, 0xF0) * (f64) temp_f4 * temp_f5;
    temp_f3 = (f64) temp_f5 * (M2C_FIELD(&lbl_80219DB0, f64 *, 0xF0) * temp_f4 * (f64) temp_f6);
    var_ctr_2 = 0x80;
loop_11:
    if ((u32) M2C_FIELD(var_r5, u32 *, 0) != 0) {
        goto block_13;
    }
    M2C_FIELD(var_r5, u32 *, 0) = 1U;
block_13:
    M2C_FIELD(var_r6, s16 *, 0) = (s16) (temp_f4_2 - (temp_f3 / (((f64) temp_f5 * (f64) M2C_FIELD(var_r5, u32 *, 0)) / M2C_FIELD(&lbl_80219DB0, f64 *, 0xE0))));
    if ((u32) M2C_FIELD(var_r5, u32 *, 4) != 0) {
        goto block_15;
    }
    M2C_FIELD(var_r5, u32 *, 4) = 1U;
block_15:
    temp_r0_2 = M2C_FIELD(var_r5, u32 *, 4);
    var_r5 += 8;
    M2C_FIELD(var_r6, s16 *, 2) = (s16) (temp_f4_2 - (temp_f3 / (((f64) temp_f5 * (f64) temp_r0_2) / M2C_FIELD(&lbl_80219DB0, f64 *, 0xE0))));
    var_r6 += 4;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_11;
    }
    return 0x43300000U;
block_17:
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x3C);
    var_r3_3 = &lbl_80365C58;
    temp_f27 = M2C_FIELD(arg0, f32 *, 0x40);
    if ((s32) M2C_FIELD(&lbl_80365C58, s32 *, 4) != 1) {
        goto block_22;
    }
    if (0 >= 0x100) {
        goto block_28;
    }
    var_r3_2 = temp_r27;
    var_r4_2 = arg3;
    var_ctr_3 = 0x20;
loop_20:
    M2C_FIELD(var_r4_2, s32 *, 0) = (s32) (M2C_FIELD(var_r3_2, s32 *, 0) & 0x7FFFFF80);
    M2C_FIELD(var_r4_2, s32 *, 0) = (s32) (M2C_FIELD(var_r4_2, s32 *, 0) * 2);
    M2C_FIELD(var_r4_2, s32 *, 4) = (s32) (M2C_FIELD(var_r3_2, s32 *, 4) & 0x7FFFFF80);
    M2C_FIELD(var_r4_2, s32 *, 4) = (s32) (M2C_FIELD(var_r4_2, s32 *, 4) * 2);
    M2C_FIELD(var_r4_2, s32 *, 8) = (s32) (M2C_FIELD(var_r3_2, s32 *, 8) & 0x7FFFFF80);
    M2C_FIELD(var_r4_2, s32 *, 8) = (s32) (M2C_FIELD(var_r4_2, s32 *, 8) * 2);
    M2C_FIELD(var_r4_2, s32 *, 0xC) = (s32) (M2C_FIELD(var_r3_2, s32 *, 0xC) & 0x7FFFFF80);
    M2C_FIELD(var_r4_2, s32 *, 0xC) = (s32) (M2C_FIELD(var_r4_2, s32 *, 0xC) * 2);
    M2C_FIELD(var_r4_2, s32 *, 0x10) = (s32) (M2C_FIELD(var_r3_2, s32 *, 0x10) & 0x7FFFFF80);
    M2C_FIELD(var_r4_2, s32 *, 0x10) = (s32) (M2C_FIELD(var_r4_2, s32 *, 0x10) * 2);
    M2C_FIELD(var_r4_2, s32 *, 0x14) = (s32) (M2C_FIELD(var_r3_2, s32 *, 0x14) & 0x7FFFFF80);
    M2C_FIELD(var_r4_2, s32 *, 0x14) = (s32) (M2C_FIELD(var_r4_2, s32 *, 0x14) * 2);
    M2C_FIELD(var_r4_2, s32 *, 0x18) = (s32) (M2C_FIELD(var_r3_2, s32 *, 0x18) & 0x7FFFFF80);
    M2C_FIELD(var_r4_2, s32 *, 0x18) = (s32) (M2C_FIELD(var_r4_2, s32 *, 0x18) * 2);
    temp_r0_3 = M2C_FIELD(var_r3_2, s32 *, 0x1C);
    var_r3_2 += 0x20;
    M2C_FIELD(var_r4_2, s32 *, 0x1C) = (s32) (temp_r0_3 & 0x7FFFFF80);
    M2C_FIELD(var_r4_2, s32 *, 0x1C) = (s32) (M2C_FIELD(var_r4_2, s32 *, 0x1C) * 2);
    var_r4_2 += 0x20;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_20;
    }
    return var_r3_2;
block_22:
    var_r29 = temp_r27;
    var_r28 = arg3;
    temp_f2 = M2C_FIELD(&lbl_80219DB0, f64 *, 0xD0) / ((f64) temp_f27 - (f64) temp_f3_2);
    temp_f31 = M2C_FIELD(&lbl_80219DB0, f64 *, 0xE0);
    var_r27 = 0;
    temp_f28 = M2C_FIELD(&lbl_80219DB0, f64 *, 0xD8) * (f64) temp_f27 * temp_f2;
    temp_f29 = (f64) temp_f27 * (M2C_FIELD(&lbl_80219DB0, f64 *, 0xD8) * temp_f2 * (f64) temp_f3_2);
loop_23:
    if ((u32) M2C_FIELD(var_r29, M2C_UNK *, 0) != 0) {
        goto block_25;
    }
    M2C_FIELD(var_r29, M2C_UNK *, 0) = 1U;
block_25:
    /* add `extern f32 fn_801EFB1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_801EFB1C((f32) (temp_f28 - (temp_f29 / (((f64) temp_f27 * (f64) M2C_FIELD(var_r29, M2C_UNK *, 0)) / temp_f31))), ((s32)0));
    var_r27 += 1;
    M2C_FIELD(var_r28, M2C_UNK *, 0) = temp_r3;
    var_r29 += 4;
    var_r28 += 4;
    if (var_r27 < 0x100) {
        goto loop_23;
    }
    return temp_r3;
block_27:
    var_r3_3 = temp_r12(temp_r27, arg3, M2C_FIELD(arg0, f32 *, 0x3C), M2C_FIELD(arg0, f32 *, 0x40));
block_28:
    return (u32) var_r3_3;
}
