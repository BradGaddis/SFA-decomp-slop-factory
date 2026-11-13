#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213D4C;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern f32 lbl_803861C0;
extern M2C_UNK lbl_803861C4;
extern void *lbl_803861D8;
extern void *lbl_803861DC;
extern void *lbl_803861E0;
extern M2C_UNK ********lbl_803861E4;
extern const f32 lbl_803894F0;
extern const f32 lbl_803894F4;
extern const f32 lbl_803894F8;
extern f32 lbl_803894FC;
extern f32 lbl_80389500;

extern M2C_UNK unksp13;
extern M2C_UNK unksp11;
extern M2C_UNK unksp12;
void fn_800D92A4(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    M2C_UNK sp40;
    s32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp20;
    f32 sp14;
    u32 saved_reg_f30;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    u32 saved_reg_r28;
    u32 sp24;
    u32 sp28;
    u32 saved_reg_f31;
    u32 sp18;
    u32 sp1C;
    u32 saved_reg_lr;
    s32 sp10;                                       /* compiler-managed */
    M2C_UNK ********var_r5;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f30;
    f32 var_f31;
    f32 var_f5;
    s16 temp_r3;
    s32 *var_r3;
    s32 temp_r0;
    s32 temp_r3_2;
    s32 temp_r4_2;
    s32 var_ctr;
    s32 var_r6;
    s8 temp_r3_3;
    u32 temp_r29;
    u32 temp_ret;
    u32 var_ctr_2;
    u32 var_r28;
    u32 var_r4;
extern u8 temp_r4[];
    u8 temp_r5;
    u8 var_r0;

    var_f1 = farg0;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x28) = (s32) saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/M2C_FIELD(Read, M2C_UNK *, 0) from unset register $r12 */), s32 *, -0x2C) = (s32) saved_reg_r29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x30) = (s32) saved_reg_r28;
    var_f30 = lbl_803894F0;
    temp_f0 = M2C_FIELD(lbl_803861E0, f32 *, 0x68);
    if (!(((u32) M2C_ERROR(/M2C_FIELD(unknown, M2C_UNK *, 0) instruction: mfcr $r0 */) >> 0x1EU) & 1)) {

    } else {
        var_f1 = M2C_FIELD(arg0, M2C_UNK *, 0);
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (var_f1 == temp_f0) {
            var_f30 = lbl_803894F4;
        } else {
            var_f30 = var_f1 / temp_f0;
        }
    }
    fn_800D9878((u32) &sp20, arg0, arg1, var_f1, farg1, farg2, farg3, farg4, M2C_ERROR(/* Read from unset register $f6 */));
    sp5C = sp20;
    sp60 = sp24;
    var_f31 = lbl_803861C0;
    sp64 = sp28;
    if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x200) {
        var_f31 *= (f32) (arg2 - arg1) / (f32) arg2;
    }
    if (!(var_f31 < lbl_803894F8)) {
        fn_800DA6DC(arg0, (u32) &sp5C);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = sp5C;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = sp60;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = sp64;
        fn_800D9760(var_f30, M2C_FIELD(lbl_803861E0, f32 *, 0x80), sp5C, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        temp_r5 = M2C_FIELD(lbl_803861DC, u8 *, 0x53);
        sp50 = sp14;
        sp54 = sp18;
        sp58 = sp1C;
        if (temp_r5 != 0) {
            var_f5 = *((u8 *) (arg0) + temp_r5);
        } else {
            var_f5 = M2C_FIELD(lbl_803861D8, f32 *, 0xE8);
        }
        temp_r3 = M2C_FIELD(lbl_803861DC, s16 *, 0x24);
        temp_f4 = ((f32) temp_r3 / lbl_803894FC) * var_f5;
        sp50 = (f32) ((f64) sp50 * (f64) temp_f4);
        sp54 = (f32) ((f64) sp54 * (f64) temp_f4);
        sp58 = (f32) ((f64) sp58 * (f64) temp_f4);
        fn_8015D8DC((s32) temp_r3, M2C_BITWISE(s32, sp14), (s32) temp_r5);
        temp_r29 = fn_80160E14((u32) M2C_FIELD(lbl_803861DC, s16 *, 0x22), -1U, (u32) &sp40);
        var_r28 = 0;
        sp4C = M2C_FIELD(lbl_803861D8, f32 *, 0x184);
loop_13:
        if (var_r28 < temp_r29) {
            fn_80160D38((u32) M2C_FIELD(lbl_803861DC, s16 *, 0x22), var_r28, (u32) &sp40);
            var_r28 += 1;
            goto loop_13;
        }
        var_r0 = 0;
        temp_r4 = (void *) M2C_FIELD(lbl_803861E0, u8 *, 0x70);
        if ((temp_r4 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
            var_r0 = 1;
        }
        if (var_r0 != 0) {
            temp_r4_2 = (int) ((int *) (temp_r4 + 1));
            var_r6 = (arg1 + *((u8 *) (arg0) + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 8))) % temp_r4_2;
            if (temp_r4_2 <= 2) {
                var_r3 = (int *) (arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r6 * 4)));
            } else {
                var_r4 = (u32) var_r6 / 11U;
                var_r5 = lbl_803861E4;
                if (var_r6 >= 0xB) {
                    temp_r3_2 = (u32) var_r6 / 88;
                    temp_r0 = (int) (var_r4 * -0xB);
                    var_ctr = (int) ((int ********) (temp_r3_2));
                    if (temp_r3_2 != 0) {
                        do {
                            var_r5 = (int ********) (********var_r5);
                            var_ctr -= 1;
                        } while (var_ctr != 0);
                        var_r4 &= 7;
                        if (var_r4 != 0) {
                            goto block_24;
                        }
                    } else {
block_24:
                        var_ctr_2 = var_r4;
                        do {
                            var_r5 = (M2C_UNK ********) *var_r5;
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                    }
                    var_r6 += temp_r0;
                }
                var_r3 = (int *) (&M2C_FIELD(&var_r5[var_r6], s32 *, 0x9E));
            }
        } else {
            var_r3 = (int *) (arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x57));
        }
        sp10 = *var_r3;
        temp_r3_3 = (s8) ((f32) unksp13 * var_f31);
        unksp13 = temp_r3_3;
        if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != -1U) {
            sp10 = (u8) ((s32) ((u8) sp10 * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
            unksp11 = (u8) ((s32) (unksp11 * M2C_FIELD(&lbl_803861C4, u8 *, 1)) >> 8);
            unksp12 = (u8) ((s32) (unksp12 * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8);
            unksp13 = (u8) ((s32) ((u8) temp_r3_3 * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8);
        }
        temp_f2 = (f32) sp10 * lbl_80389500;
        sp30 = M2C_FIELD(&lbl_80213D4C, f32 *, 0);
        temp_f1 = (f32) unksp11 * lbl_80389500;
        sp34 = M2C_FIELD(&lbl_80213D4C, f32 *, 4);
        sp38 = M2C_FIELD(&lbl_80213D4C, f32 *, 8);
        sp3C = M2C_FIELD(&lbl_80213D4C, s32 *, 0xC);
        sp30 = temp_f2;
        sp34 = temp_f1;
        sp38 = (f32) unksp12 * lbl_80389500;
        fn_80019A1C(0U, (u32) (u64) fn_80019BE0(temp_f1, temp_f2), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
        fn_80019C50(&sp30);
        temp_ret = fn_801621B0((s32) M2C_FIELD(lbl_803861DC, s16 *, 0x22), (s32) lbl_803861DC);
        fn_800198B8(temp_ret, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
        fn_80019B90();
    }
}
