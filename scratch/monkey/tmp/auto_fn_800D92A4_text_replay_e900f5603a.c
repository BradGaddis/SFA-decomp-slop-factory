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

void fn_800D92A4(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))

    M2C_UNK ********temp_r5_2;
    M2C_UNK ********temp_r5_3;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f4;
    s16 temp_r3;
    s32 temp_ctr;
    s32 temp_r3_2;
    s32 temp_r4_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s8 temp_r3_3;
    u32 temp_ctr_2;
    u32 temp_r29;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_ret;
    u8 temp_r4;
    u8 temp_r5;
    u8 temp_r5_4;
    f32 phi_f1;
    f32 phi_f31;
    f32 phi_f30;
    f32 phi_f5;
    u32 phi_r28;
    u8 phi_r0;
    s32 phi_ctr;
    u32 phi_ctr_2;
    s32 *phi_r3;
    u32 phi_r4;
    M2C_UNK ********phi_r5;
    s32 phi_r6;
    M2C_UNK ********phi_r5_2;
    M2C_UNK ********phi_r5_3;

    temp_f0 = M2C_FIELD(lbl_803861E0, f32 *, 0x68);
    phi_f1 = farg0;
    phi_f30 = lbl_803894F0;
    if (!(((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1)) {

    } else {
        temp_f1 = *arg0;
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        phi_f1 = temp_f1;
        if (temp_f1 == temp_f0) {
            phi_f30 = lbl_803894F4;
        } else {
            phi_f30 = temp_f1 / temp_f0;
        }
    }
    fn_800D9878((u32) &arg_sp20, arg0, arg1, phi_f1, farg1, farg2, farg3, farg4, M2C_ERROR(/* Read from unset register $f6 */));
    arg_sp5C = arg_sp20;
    arg_sp60 = arg_sp24;
    arg_sp64 = arg_sp28;
    phi_f31 = lbl_803861C0;
    if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x200) {
        phi_f31 = lbl_803861C0 * ((f32) (arg2 - arg1) / (f32) arg2);
    }
    if (!(phi_f31 < lbl_803894F8)) {
        fn_800DA6DC(arg0, (u32) &arg_sp5C);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = arg_sp5C;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = arg_sp60;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = arg_sp64;
        fn_800D9760(phi_f30, M2C_FIELD(lbl_803861E0, f32 *, 0x80), arg_sp5C, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        temp_r5 = M2C_FIELD(lbl_803861DC, u8 *, 0x53);
        arg_sp50 = arg_sp14;
        arg_sp54 = arg_sp18;
        arg_sp58 = arg_sp1C;
        if (temp_r5 != 0) {
            phi_f5 = *(arg0 + temp_r5);
        } else {
            phi_f5 = M2C_FIELD(lbl_803861D8, f32 *, 0xE8);
        }
        temp_r3 = M2C_FIELD(lbl_803861DC, s16 *, 0x24);
        temp_f4 = ((f32) temp_r3 / lbl_803894FC) * phi_f5;
        arg_sp50 = (f32) ((f64) arg_sp50 * (f64) temp_f4);
        arg_sp54 = (f32) ((f64) arg_sp54 * (f64) temp_f4);
        arg_sp58 = (f32) ((f64) arg_sp58 * (f64) temp_f4);
        fn_8015D8DC((s32) temp_r3, (*( s32 *)(void *)&(arg_sp14)), (s32) temp_r5);
        temp_r29 = fn_80160E14((u32) M2C_FIELD(lbl_803861DC, s16 *, 0x22), -1U, (u32) &arg_sp40);
        arg_sp4C = M2C_FIELD(lbl_803861D8, f32 *, 0x184);
        phi_r28 = 0U;
loop_13:
        if (phi_r28 < temp_r29) {
            fn_80160D38((s32) M2C_FIELD(lbl_803861DC, s16 *, 0x22), (s32) phi_r28, &arg_sp40);
            phi_r28 += 1;
            goto loop_13;
        }
        temp_r4 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
        phi_r0 = 0U;
        if ((temp_r4 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
            phi_r0 = 1U;
        }
        if (phi_r0 != 0) {
            temp_r4_2 = temp_r4 + 1;
            temp_r6 = (arg1 + *(arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 8))) % temp_r4_2;
            phi_r6 = temp_r6;
            if (temp_r4_2 <= 2) {
                phi_r3 = arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (temp_r6 * 4));
            } else {
                temp_r4_3 = (u32) temp_r6 / 11U;
                phi_r4 = temp_r4_3;
                phi_r5 = lbl_803861E4;
                phi_r5_2 = lbl_803861E4;
                phi_r5_3 = lbl_803861E4;
                if (temp_r6 >= 0xB) {
                    temp_r3_2 = (u32) temp_r6 / 88;
                    phi_ctr = temp_r3_2;
                    if (temp_r3_2 != 0) {
                        do {
                            temp_r5_2 = ********phi_r5_3;
                            temp_ctr = phi_ctr - 1;
                            phi_ctr = temp_ctr;
                            phi_r5 = temp_r5_2;
                            phi_r5_2 = temp_r5_2;
                            phi_r5_3 = temp_r5_2;
                        } while (temp_ctr != 0);
                        temp_r4_4 = temp_r4_3 & 7;
                        phi_r4 = temp_r4_4;
                        if (temp_r4_4 != 0) {
                            goto block_24;
                        }
                    } else {
block_24:
                        phi_ctr_2 = phi_r4;
                        do {
                            temp_r5_3 = *phi_r5_2;
                            temp_ctr_2 = phi_ctr_2 - 1;
                            phi_ctr_2 = temp_ctr_2;
                            phi_r5 = temp_r5_3;
                            phi_r5_2 = temp_r5_3;
                        } while (temp_ctr_2 != 0);
                    }
                    phi_r6 = temp_r6 + (temp_r4_3 * -0xB);
                }
                phi_r3 = phi_r5 + ((phi_r6 * 4) + 0x9E);
            }
        } else {
            phi_r3 = arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x57);
        }
        arg_sp10 = *phi_r3;
        temp_r3_3 = (s8) ((f32) (u8) arg_sp10 * phi_f31);
        (s8) arg_sp10 = temp_r3_3;
        if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != 0xFFFF) {
            temp_r5_4 = (u8) (s16) arg_sp10;
            temp_r6_2 = (u8) arg_sp10 * M2C_FIELD(&lbl_803861C4, u8 *, 1);
            arg_sp10 = (s8) ((s32) ((u8) arg_sp10 * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
            arg_sp10 = (s8) (temp_r6_2 >> 8);
            (s16) arg_sp10 = (s8) ((s32) (temp_r5_4 * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8);
            (s8) arg_sp10 = (s8) ((s32) ((u8) temp_r3_3 * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8);
        }
        arg_sp30 = M2C_FIELD(&lbl_80213D4C, f32 *, 0);
        arg_sp34 = M2C_FIELD(&lbl_80213D4C, f32 *, 4);
        arg_sp38 = M2C_FIELD(&lbl_80213D4C, f32 *, 8);
        arg_sp3C = M2C_FIELD(&lbl_80213D4C, s32 *, 0xC);
        arg_sp30 = (f32) (u8) arg_sp10 * lbl_80389500;
        arg_sp34 = (f32) (u8) arg_sp10 * lbl_80389500;
        arg_sp38 = (f32) (u8) (s16) arg_sp10 * lbl_80389500;
        fn_80019BE0();
        fn_80019A1C(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
        fn_80019C50(&arg_sp30);
        temp_ret = fn_801621B0((s32) M2C_FIELD(lbl_803861DC, s16 *, 0x22), (s32) lbl_803861DC);
        fn_800198B8(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
        fn_80019B90();
    }
}