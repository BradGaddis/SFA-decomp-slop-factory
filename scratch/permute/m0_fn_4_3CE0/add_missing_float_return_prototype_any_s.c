#include "types.h"

M2C_UNK memset(u8 *, M2C_UNK, M2C_UNK);             /* extern */
__declspec(section ".data") extern s32 lbl_4_bss_270;
__declspec(section ".data") extern f32 lbl_4_rodata_138;
__declspec(section ".data") extern f32 lbl_4_rodata_13C;
extern u8 lbl_802A2E54;

    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp34;
s32 fn_4_3CE0(s32 arg0, void *arg1, void const *arg2, s32 *arg3, void *arg_sp0, u8 arg_sp10, M2C_UNK arg_sp20, f32 arg_sp30, u8 arg_sp40, M2C_UNK arg_sp60) {
    M2C_UNK *var_r19_2;
    M2C_UNK *var_r20;
    f32 temp_f0;
    f32 temp_f31;
    s32 temp_r0;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r26;
    s32 var_ctr;
    s32 var_r18;
    s32 var_r19;
    s32 var_r25;
    s32 var_r28;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s8 var_r24;
    s8 var_r5_2;
    u8 *var_r30;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 *temp_r27;
    void *temp_r3;
    void *temp_r5;
    u8 *var_r31;

    u8 *sp;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xF0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(arg2, s32 *, 0) = 0;
    M2C_FIELD(arg2, s32 *, 8) = 0;
    if (lbl_802A2E54 & 1) {
        *arg3 = 0;
    } else {
        var_r5 = 0;
        if (lbl_802A2E54 & 2) {
            var_r5 = 2;
            arg_sp10 = 3U;
            arg_sp10 = 3U;
        }
        if (lbl_802A2E54 & 4) {
            (&arg_sp10)[var_r5] = 1;
            var_r5 += 1;
        }
        if (lbl_802A2E54 & 8) {
            (&arg_sp10)[var_r5] = 2;
            var_r5 += 1;
        }
        if (var_r5 <= 0) {
            var_r5 = 1;
            arg_sp10 = 0U;
        }
        *arg3 = (s32) (s8) (&arg_sp10)[fn_800203E4(var_r5 - 1)];
    }
    temp_r0 = *arg3;
    if (temp_r0 != 3) {
        if ((temp_r0 >= 3) || (temp_r0 == 0) || (temp_r0 < 0)) {
            var_r4 = 0;
            *arg3 = 0;
        } else {
            var_r4 = 1;
        }
    } else {
        var_r4 = 2;
    }
    temp_r3 = (void *) (lbl_4_bss_270 + (var_r4 * 4));
    temp_r26 = M2C_FIELD(temp_r3, s32 *, 0x34);
    temp_r27 = (unsigned char *) (lbl_4_bss_270 + M2C_FIELD(temp_r3, s32 *, 4));
    if ((temp_r26 <= 0) != 0) {
        M2C_FIELD(arg2, s32 *, 4) = 0;
        temp_f0 = (f32) 0;
        M2C_FIELD(arg1, f32 *, 8) = temp_f0;
        M2C_FIELD(arg1, f32 *, 4) = temp_f0;
        M2C_FIELD(arg1, f32 *, 0) = temp_f0;
        return -1;
    }
    memset(&arg_sp40, 0, 0x20);
    var_r25 = 0;
    var_r20 = &arg_sp60;
    var_r19 = 0;
    do {
        if ((var_r19 != arg0) && (fn_8001DA20((u32) var_r19, (u32) var_r20) != 0)) {
            var_r20 += 0xC;
            var_r25 += 1;
        }
        var_r19 += 1;
    } while (var_r19 < 4);
    var_r31 = temp_r27;
    temp_f31 = lbl_4_rodata_138;
    var_r30 = &arg_sp40;
    var_r24 = 0;
    var_r28 = 0;
loop_40:
    if ((var_r28 < temp_r26) != 0) {
        var_r19_2 = &arg_sp60;
        var_r18 = 0;
        arg_sp30 = M2C_FIELD(var_r31, f32 *, 0);
        arg_sp34 = M2C_FIELD(var_r31, f32 *, 4);
        arg_sp38 = M2C_FIELD(var_r31, f32 *, 8);
loop_32:
        if (var_r18 < var_r25) {
            fn_8015E8A8(&arg_sp20, &arg_sp30, var_r19_2);
            var_r3 = (s32) (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) / temp_f31);
            if (var_r3 > 0xA) {
                var_r3 = 0xA;
            }
            *var_r30 += var_r3;
            if (var_r3 < 3) {
                *var_r30 = -0x5AU;
            }
            var_r19_2 += 0xC;
            var_r18 += 1;
            goto loop_32;
        }
        if ((var_r25 >= 2) && ((s32) *arg3 == 0) && (fn_8003ACC4((u32) &arg_sp30, lbl_4_rodata_13C) != 0)) {
            *var_r30 += 0x15;
        }
        temp_r0_2 = *var_r30;
        if ((s8) temp_r0_2 > var_r24) {
            var_r24 = (s8) temp_r0_2;
        }
        var_r31 += 0x10;
        var_r30 += 1;
        var_r28 += 1;
        goto loop_40;
    }
    /* add `extern f32 fn_800203E4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3_2 = fn_800203E4(temp_r26 - 1);
    var_r5_2 = -1;
    var_r6 = 0;
    var_ctr = temp_r26;
    if (temp_r26 > 0) {
        do {
            if (var_r3_2 >= temp_r26) {
                var_r3_2 = 0;
            }
            temp_r0_3 = (&arg_sp40)[var_r3_2];
            if ((s8) temp_r0_3 > var_r5_2) {
                var_r6 = var_r3_2;
                var_r5_2 = (s8) temp_r0_3;
            }
            var_r3_2 += 1;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    temp_r0_4 = var_r6 * 0x10;
    temp_r5 = temp_r27 + temp_r0_4;
    M2C_FIELD(arg1, f32 *, 0) = (f32) *(temp_r27 + temp_r0_4);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(temp_r5, f32 *, 4);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(temp_r5, f32 *, 8);
  temp_r0_6 = (s32) (MULT_HI(0x49F49F49, temp_r0_5) - temp_r0_5) >> 8;
     temp_r0_5 = M2C_FIELD(temp_r5, s32 *, 0xC) << 0x10;
    M2C_FIELD(arg2, s32 *, 4) = (s32) (temp_r0_6 + ((u32) temp_r0_6 >> 0x1FU));
    return 0;
}
