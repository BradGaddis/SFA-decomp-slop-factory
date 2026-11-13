#pragma ppc_unroll_factor_limit 1
#include "types.h"

void *fn_80024BF4(s32 *, s16);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
extern f32 lbl_80385AF8;
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f32 lbl_80387380;

    extern M2C_UNK arg_sp58;
    extern M2C_UNK arg_sp54;
u32 fn_80034E84(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, void *arg_sp0, s32 arg_sp10, M2C_UNK arg_sp14, M2C_UNK arg_sp20, f32 arg_sp28, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, f32 arg_sp50, M2C_UNK arg_sp60, u32 arg_sp90) {
    f32 temp_f1;
    f32 var_f31;
    s16 temp_r0;
    s32 temp_r30;
    s16 var_r7;
    s16 var_r7_2;
    s16 var_r7_3;
    u16 var_r6;
    s32 temp_r10_2;
    s32 var_r5;
    u16 temp_r3_2;
    s16 var_r7_4;
    u32 temp_r23;
    u32 temp_r25;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 var_r0;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r0_2;
    u8 temp_r10;
    void *temp_r3;
    u8 *temp_r8;
    u8 *temp_r8_2;
    void *temp_r8_3;
    u8 *temp_r9;
    u8 *temp_r9_2;

    u8 *sp;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    var_r4 = arg1;
    *(sp + (-0x120 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    temp_r25 = var_r4;
    temp_r10 = M2C_FIELD(arg0, u8 *, 0xE6);
    var_r6 = 0;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
        var_r6 = 0xF;
    } else if (temp_r10 < 4U) {
        var_r4 = (u32) M2C_FIELD(((u8 *)&lbl_802A2E54 + temp_r10), u8 *, 0x14);
        temp_r10_2 = M2C_FIELD(&lbl_802A2E54, u8 *, 0) & 1;
        if (temp_r10_2 != 0) {
            var_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x18);
        } else {
            var_r7 = M2C_FIELD(&lbl_802A2B60, s16 *, 0x1C);
        }
        if (((s32) var_r4 == (s32) M2C_FIELD(&lbl_802A2E54, u8 *, 0x14)) || (var_r7 <= 0)) {
            var_r6 = 1 << 0;
        }
        temp_r8 = (u8 *)&lbl_802A2B60 + 0x48;
        temp_r9 = (u8 *)&lbl_802A2E54 + 1;
        if (temp_r10_2 != 0) {
            var_r7_2 = M2C_FIELD(temp_r8, s16 *, 0x18);
        } else {
            var_r7_2 = M2C_FIELD(temp_r8, s16 *, 0x1C);
        }
        if (((s32) var_r4 == (s32) M2C_FIELD(temp_r9, u8 *, 0x14)) || (var_r7_2 <= 0)) {
            var_r6 |= 1 * 2;
        }
        temp_r8_2 = temp_r8 + 0x48;
        temp_r9_2 = temp_r9 + 1;
        if (temp_r10_2 != 0) {
            var_r7_3 = M2C_FIELD(temp_r8_2, s16 *, 0x18);
        } else {
            var_r7_3 = M2C_FIELD(temp_r8_2, s16 *, 0x1C);
        }
        if (((s32) var_r4 == (s32) M2C_FIELD(temp_r9_2, u8 *, 0x14)) || (var_r7_3 <= 0)) {
            var_r6 |= 1 * 4;
        }
        temp_r8_3 = temp_r8_2 + 0x48;
        if (temp_r10_2 != 0) {
            var_r7_4 = M2C_FIELD(temp_r8_3, s16 *, 0x18);
        } else {
            var_r7_4 = M2C_FIELD(temp_r8_3, s16 *, 0x1C);
        }
        if (((s32) var_r4 == (s32) M2C_FIELD((temp_r9_2 + 1), u8 *, 0x14)) || (var_r7_4 <= 0)) {
            var_r6 |= 1 * 8;
        }
    }
    arg_sp10 = 0;
    var_f31 = lbl_80387380 + farg0;
    temp_r30 = -(s16) arg5;
loop_42:
    temp_r3 = fn_80024BF4(&arg_sp10, (s16) var_r4);
    if (temp_r3 != NULL) {
        var_r4 = M2C_FIELD(temp_r3, u32 *, 0);
        temp_r3_2 = M2C_FIELD(var_r4, u16 *, 0xC8);
        if ((temp_r3_2 & 0x8000) && !(temp_r3_2 & var_r6) && (arg0 != var_r4)) {
            arg_sp40 = M2C_FIELD(temp_r3, f32 *, 0x40);
            arg_sp44 = M2C_FIELD(temp_r3, f32 *, 0x44);
            arg_sp48 = M2C_FIELD(temp_r3, f32 *, 0x48);
            fn_8015E8A8(&arg_sp30, &arg_sp40, (void *) arg4);
            temp_ret = fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_f1 = M2C_BITWISE(f32, temp_ret);
            var_r4 = (u32) (u64) temp_ret;
            if (!(temp_f1 > var_f31)) {
                fn_8002045C((s32) &arg_sp40, (s32) &arg_sp40);
                var_r4 = (u32) (u64) fn_8002045C((s32) &arg_sp20, (s32) arg4);
                ((s32)0);
                if (arg_sp48 != arg_sp28) {
                    temp_r0 = (s16) (arg_sp40 - (f32) (s16) arg2);
                    var_r4 = (u32) (s32) (arg_sp44 - (f32) (s16) arg3);
                    if ((temp_r0 >= temp_r30) && (temp_r0 <= (s16) arg5) && ((s16) var_r4 >= temp_r30) && ((s16) var_r4 <= (s16) arg5) && !(arg_sp48 < lbl_80387370)) {
                        var_f31 = temp_f1;
                        M2C_FIELD(temp_r25, u32 *, 0) = (u32) M2C_FIELD(temp_r3, u32 *, 0);
                        temp_r3_3 = M2C_FIELD(temp_r3, u32 *, 0);
                        if (temp_r3_3 != 0) {
                            var_r5 = M2C_FIELD(temp_r3_3, s32 *, 0);
                        } else {
                            var_r5 = 0;
                        }
                        var_r4 = (s16) arg2 ^ 0x80000000;
                        M2C_FIELD(temp_r25, s32 *, 4) = var_r5;
                        M2C_FIELD(temp_r25, s16 *, 0xA) = (s16) (arg_sp40 - (f32) (s16) arg2);
                        M2C_FIELD(temp_r25, s16 *, 0xC) = (s16) (arg_sp44 - (f32) (s16) arg3);
                        arg_sp50 = arg_sp30;
                        arg_sp54 = arg_sp34;
                        arg_sp58 = arg_sp38;
                    }
                }
            }
        }
        goto loop_42;
    }
    if (var_f31 > farg0) {
        M2C_FIELD(temp_r25, u32 *, 0) = 0U;
        M2C_FIELD(temp_r25, s32 *, 4) = 0;
        M2C_FIELD(temp_r25, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
        M2C_FIELD(temp_r25, s16 *, 0xC) = 0;
        M2C_FIELD(temp_r25, s16 *, 0xA) = 0;
        M2C_FIELD(temp_r25, u8 *, 0x12) = 0xFFU;
        M2C_FIELD(temp_r25, s8 *, 0x13) = 0;
        return 0U;
    }
    temp_r23 = M2C_FIELD(temp_r25, u32 *, 0);
    fn_8015E904(&arg_sp14, &arg_sp50);
    if ((M2C_BITWISE(f32, fn_80061F84(arg4, (u32) &arg_sp14, (u32) &arg_sp60, arg0, 0x40U, lbl_8038736C, var_f31, ((s32)0), ((s32)0), ((s32)0))) > lbl_80387370) && (arg_sp90 != temp_r23)) {
        var_r0 = 0U;
    } else {
        var_r0 = 1U;
    }
    if (var_r0 != 0U) {
        M2C_FIELD(temp_r25, u8 *, 0x12) = 0xFFU;
        var_r3 = M2C_FIELD(temp_r25, u32 *, 0);
        if (var_r3 != 0) {
            if ((u8) M2C_FIELD(var_r3, u8 *, 4) == 0) {
                var_r3 = M2C_FIELD(var_r3, u32 *, 0x10);
            }
            temp_r0_2 = M2C_FIELD(var_r3, u8 *, 4);
            if ((s32) temp_r0_2 < 8) {
                if ((s32) temp_r0_2 < 5) {

                } else {
                    M2C_FIELD(temp_r25, u8 *, 0x12) = (u8) M2C_FIELD(var_r3, u8 *, 0xE6);
                }
            }
            return 1U;
        }
        goto block_59;
    }
    M2C_FIELD(temp_r25, u32 *, 0) = 0U;
    M2C_FIELD(temp_r25, s32 *, 4) = 0;
    M2C_FIELD(temp_r25, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
    M2C_FIELD(temp_r25, s16 *, 0xC) = 0;
    M2C_FIELD(temp_r25, s16 *, 0xA) = 0;
    M2C_FIELD(temp_r25, u8 *, 0x12) = 0xFFU;
    M2C_FIELD(temp_r25, s8 *, 0x13) = 0;
block_59:
    return 0U;
}
