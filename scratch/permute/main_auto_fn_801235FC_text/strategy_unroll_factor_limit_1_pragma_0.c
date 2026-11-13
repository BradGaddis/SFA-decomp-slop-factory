#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_80106FBC(f32 *);                             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A80C;
extern const f32 lbl_8038A81C;
extern const f32 lbl_8038A854;
extern f32 lbl_8038A858;
extern const f32 lbl_8038A85C;

u32 fn_801235FC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 sp12C;
    s32 sp128;
    f32 spA0;
    M2C_UNK sp70;
    s16 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    u32 sp14;
    f32 sp10;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    s32 temp_r3_4;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r3;
    void *temp_r3;

    u32 spC8;
    u32 spC4;
    u32 spC0;
    u32 sp110;
    u32 sp10C;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    u32 sp4C;
    u32 sp48;
    u32 sp44;
    u32 spA8;
    u32 spA4;
    u32 spB4;
    u32 spAC;
    u32 sp58;
    u32 sp54;
    u32 sp50;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(((u8 *)0), s32 *, -8) = (s32) saved_reg_r30;
    var_r3 = fn_80106FBC(&spA0);
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
        if (temp_f1 > M2C_FIELD(arg0, f32 *, 0x114)) {
            var_r3 = (u32) M2C_FIELD(arg0, u16 *, 8);
            if ((s32) var_r3 < (s8) M2C_FIELD(arg0, u8 *, 0x118)) {
                sp14 = sp10C;
                sp10 = sp110;
                temp_r3_2 = fn_800F9BA4((u32) &sp14, (u32) &sp10, 0U, 1U, M2C_BITWISE(f32, fn_80068B94(0U, temp_f1)), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                if (((s32) ~((temp_r3_2 - 1) | (1 - temp_r3_2)) >> 0x1F) == 0) {
                    fn_80106DE0((u32) &spA0, sp14, sp10);
                }
                var_r3 = sp10C;
                if ((s32) var_r3 >= (s32) M2C_FIELD(arg0, s32 *, 0x100)) {
                    if (((s32) var_r3 < (s32) M2C_FIELD(arg0, s32 *, 0x104)) || (((s32)0), ((sp110 == M2C_FIELD(arg0, f32 *, 0x108)) == 0))) {
                        sp18 = (s16) spC0;
                        sp1A = (s16) spC4;
                        sp1C = (s16) spC8;
                        fn_8001295C((u32) &sp70, (u32) &sp18, 4U);
                        if ((s8) M2C_FIELD(arg0, u8 *, 0x119) != 1) {
                            temp_ret = fn_80015AB8(3U);
                            temp_r3_3 = temp_ret;
                            temp_ret_2 = fn_8015EFD0(temp_r3_3, (u32) (u64) temp_ret, M2C_BITWISE(f32, temp_ret));
                            temp_f1_2 = M2C_BITWISE(f32, temp_ret_2);
                            sp30 = spAC * temp_f1_2;
                            temp_f1_3 = spB4 * M2C_BITWISE(f32, fn_8015F068(temp_r3_3, (u32) (u64) temp_ret_2, temp_f1_2));
                            sp38 = lbl_8038A80C;
                            sp34 = temp_f1_3;
                            fn_800131C4(temp_f1_3, spB4);
                            sp30 += spA0;
                            sp34 += spA4;
                            sp38 += spA8;
                        } else {
                            sp30 = lbl_8038A854 * (f32) (fn_80015AFC(3U) - 0x80);
                            temp_r3_4 = fn_80015AFC(3U) - 0x80;
                            sp12C = temp_r3_4 ^ 0x80000000;
                            sp128 = 0x43300000;
                            sp38 = lbl_8038A858;
                            sp34 = lbl_8038A854 * (f32) temp_r3_4;
                            fn_800131C4(lbl_8038A854, (f32) M2C_BITWISE(f64, sp128));
                            temp_f3 = sp34;
                            temp_f4 = sp30 + spA0;
                            temp_f2 = temp_f3 + spA4;
                            sp30 = temp_f4;
                            sp34 = temp_f2;
                            sp38 += spA8;
                            fn_80061EE4(lbl_8038A81C, temp_f2, temp_f3, temp_f4, ((s32)0), ((s32)0));
                            if (sp3C >= 0) {
                                sp20 = sp44;
                                sp24 = sp48;
                                sp28 = sp4C;
                                fn_8015E8DC(lbl_8038A85C, sp48, ((s32)0));
                                sp30 = sp50 + sp20;
                                sp34 = sp54 + sp48;
                                sp38 = sp58 + sp4C;
                            }
                        }
                        M2C_FIELD(arg0, f32 *, 0x130) = sp30;
                        M2C_FIELD(arg0, f32 *, 0x134) = sp34;
                        M2C_FIELD(arg0, f32 *, 0x138) = sp38;
                        M2C_FIELD(arg0, s32 *, 0x140) = (s32) sp18;
                        M2C_FIELD(arg0, s32 *, 0x144) = (s32) sp1A;
                        M2C_FIELD(arg0, s32 *, 0x148) = (s32) sp1C;
                        M2C_FIELD(arg0, s16 *, 0x14C) = (s16) sp10C;
                        M2C_FIELD(arg0, f32 *, 0x154) = sp110;
                        temp_r3 = M2C_FIELD(arg0, void *(**)(u32, s32), 0x110)(arg0, arg0 + 0x120);
                        if (temp_r3 != NULL) {
                            M2C_FIELD(temp_r3, s8 *, 0xFE) = 1;
                        }
                        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A80C;
                        return (u32) temp_r3;
                    }
                    goto block_15;
                }
                /* Duplicate return node #17. Try simplifying control flow for better match */
                return var_r3;
            }
        }
        /* Duplicate return node #17. Try simplifying control flow for better match */
        return var_r3;
    }
block_15:
    if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    return var_r3;
}
