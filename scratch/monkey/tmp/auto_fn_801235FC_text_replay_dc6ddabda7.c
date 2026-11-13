#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A80C;
extern const f32 lbl_8038A81C;
extern f32 lbl_8038A854;
extern f32 lbl_8038A858;

    extern M2C_UNK arg_sp12C;
void fn_801235FC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, void *arg_sp0, f32 arg_sp10, s32 arg_sp14, s16 arg_sp18, s16 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, s16 arg_sp3C, f32 arg_sp44, f32 arg_sp48, f32 arg_sp4C, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, M2C_UNK arg_sp70, f32 arg_spA0, f32 arg_spA4, f32 arg_spA8, f32 arg_spAC, f32 arg_spB4, s32 arg_spC0, s32 arg_spC4, s32 arg_spC8, s32 arg_sp10C, f32 arg_sp110, s32 arg_sp128) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r3;
    void *temp_r3_4;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x140 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    fn_80106FBC(&arg_spA0);
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
        if ((temp_f1 > M2C_FIELD(arg0, f32 *, 0x114)) && ((s32) M2C_FIELD(arg0, u16 *, 8) < (s8) M2C_FIELD(arg0, u8 *, 0x118))) {
            arg_sp14 = arg_sp10C;
            arg_sp10 = arg_sp110;
            temp_r3 = fn_800F9BA4((u32) &arg_sp14, (u32) &arg_sp10, 0U, 1U, M2C_BITWISE(f32, fn_80068B94(0U, temp_f1)), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            if (((s32) ~((temp_r3 - 1) | (1 - temp_r3)) >> 0x1F) == 0) {
                fn_80106DE0((s32) &arg_spA0, arg_sp14, ((s32)0));
            }
            if (arg_sp10C >= (s32) M2C_FIELD(arg0, s32 *, 0x100)) {
                if ((arg_sp10C < (s32) M2C_FIELD(arg0, s32 *, 0x104)) || (((s32)0), ((arg_sp110 == M2C_FIELD(arg0, f32 *, 0x108)) == 0))) {
                    arg_sp18 = (s16) arg_spC0;
                    arg_sp18 = (s16) arg_spC4;
                    arg_sp1C = (s16) arg_spC8;
                    fn_8001295C((s32) &arg_sp70, (s32) &arg_sp18, 4);
                    if ((s8) M2C_FIELD(arg0, u8 *, 0x119) != 1) {
                        temp_r3_2 = fn_80015AB8(3);
                        arg_sp30 = arg_spAC * fn_8015EFD0(temp_r3_2);
                        temp_f1_2 = arg_spB4 * fn_8015F068(temp_r3_2);
                        arg_sp38 = lbl_8038A80C;
                        arg_sp34 = temp_f1_2;
                        fn_800131C4(&arg_sp30, &arg_sp30, &arg_sp70);
                        arg_sp30 += arg_spA0;
                        arg_sp34 += arg_spA4;
                        arg_sp38 += arg_spA8;
                    } else {
                        arg_sp30 = lbl_8038A854 * (f32) (fn_80015AFC(3) - 0x80);
                        temp_r3_3 = fn_80015AFC(3) - 0x80;
                        arg_sp12C = temp_r3_3 ^ 0x80000000;
                        arg_sp128 = 0x43300000;
                        arg_sp38 = lbl_8038A858;
                        arg_sp34 = lbl_8038A854 * (f32) temp_r3_3;
                        fn_800131C4(&arg_sp30, &arg_sp30, &arg_sp70);
                        temp_f3 = arg_sp34;
                        temp_f4 = arg_sp30 + arg_spA0;
                        temp_f2 = temp_f3 + arg_spA4;
                        arg_sp30 = temp_f4;
                        arg_sp34 = temp_f2;
                        arg_sp38 += arg_spA8;
                        fn_80061EE4(lbl_8038A81C, temp_f2, temp_f3, temp_f4, ((s32)0), ((s32)0));
                        if (arg_sp3C >= 0) {
                            arg_sp20 = arg_sp44;
                            arg_sp24 = arg_sp48;
                            arg_sp28 = arg_sp4C;
                            fn_8015E8DC(&arg_sp20, &arg_sp20, ((s32)0));
                            arg_sp30 = arg_sp50 + arg_sp20;
                            arg_sp34 = arg_sp54 + arg_sp24;
                            arg_sp38 = arg_sp58 + arg_sp28;
                        }
                    }
                    M2C_FIELD(arg0, f32 *, 0x130) = arg_sp30;
                    M2C_FIELD(arg0, f32 *, 0x134) = arg_sp34;
                    M2C_FIELD(arg0, f32 *, 0x138) = arg_sp38;
                    M2C_FIELD(arg0, s32 *, 0x140) = (s32) arg_sp18;
                    M2C_FIELD(arg0, s32 *, 0x144) = (s32) arg_sp18;
                    M2C_FIELD(arg0, s32 *, 0x148) = (s32) arg_sp1C;
                    M2C_FIELD(arg0, s16 *, 0x14C) = (s16) arg_sp10C;
                    M2C_FIELD(arg0, f32 *, 0x154) = arg_sp110;
                    temp_r3_4 = M2C_FIELD(arg0, void *(**)(u32, s32), 0x110)(arg0, arg0 + 0x120);
                    if (temp_r3_4 != NULL) {
                        M2C_FIELD(temp_r3_4, s8 *, 0xFE) = 1;
                    }
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A80C;
                    return;
                }
                goto block_15;
            }
        }
    } else {
block_15:
        if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
    }
}
