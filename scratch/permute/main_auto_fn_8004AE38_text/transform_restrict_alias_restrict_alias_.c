#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_80047C18();
f32 fn_8004A61C(u32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802279D8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387814;
extern const f32 lbl_8038782C;
extern const f32 lbl_80387830;
extern const f32 lbl_80387834;
extern const f32 lbl_80387838;
extern const f32 lbl_8038783C;
extern volatile f32 lbl_80387840;
extern f32 lbl_80387844;
extern volatile f32 lbl_80387848;
extern const f32 lbl_8038784C;
extern const f32 lbl_80387854;
extern volatile f32 lbl_80387858;
extern volatile f32 lbl_8038785C;
extern f32 lbl_80387870;

    extern M2C_UNK jumptable_80227A98;
    extern M2C_UNK arg_sp2C;
    extern M2C_UNK arg_sp3C;
    extern M2C_UNK arg_sp24;
u32 fn_8004AE38(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, void * __restrict arg_sp0, s32 arg_sp10, s32 arg_sp14, M2C_UNK arg_sp18, s32 arg_sp20, s32 arg_sp28, M2C_UNK arg_sp30, f32 arg_sp38, f32 arg_sp40, M2C_UNK arg_sp50, M2C_UNK arg_sp60, M2C_UNK arg_sp70, s16 arg_sp74) {
    void *self = arg_sp0;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r0_5;
    M2C_UNK *var_r3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_ret_5;
    f32 temp_ret_6;
    f32 temp_ret_7;
    f32 temp_ret_8;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_6;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r5;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r4;
    u32 var_r4_2;
    u32 var_r4_4;
    u8 temp_r3_5;
    u8 var_r4_3;
    void *temp_r29;
    void *temp_r29_2;
    void *temp_r3;
    void *temp_r3_8;
    void *temp_r4;
    void *temp_ret_4;
    void *temp_ret_3;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xE0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x28) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x2C) = (s32) saved_reg_r29;
    var_r4 = (u32) (u64) fn_80016560(2U, 0U, -0x100U);
    M2C_FIELD(arg0, s16 *, 0x262) = 0;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x274);
    if (temp_f2 > lbl_8038780C) {
        M2C_FIELD(arg0, f32 *, 0x274) = (f32) (temp_f2 - lbl_80385B08);
    }
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x278);
    if (temp_f2_2 > lbl_8038780C) {
        M2C_FIELD(arg0, f32 *, 0x278) = (f32) (temp_f2_2 - lbl_80385B08);
    }
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x27C);
    if (temp_f2_3 > lbl_8038780C) {
        M2C_FIELD(arg0, f32 *, 0x27C) = (f32) (temp_f2_3 - lbl_80385B08);
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x270);
    if (temp_f1 > lbl_8038780C) {
        M2C_FIELD(arg0, f32 *, 0x270) = (f32) (temp_f1 - lbl_80385B08);
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4) {
        temp_r4 = M2C_FIELD(arg0, void **, 0x2C0);
        if ((u8) M2C_FIELD(temp_r4, u8 *, 0xD0) == 0) {
            M2C_FIELD(temp_r4, u8 *, 0xD0) = 1U;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C0), u8 *, 0xD1) = (u8) M2C_FIELD(arg0, u8 *, 0x156);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C0), u8 *, 0xD2) = (u8) M2C_FIELD(arg0, u8 *, 0x157);
            M2C_FIELD(arg0, u8 *, 0x156) = 0U;
            M2C_FIELD(arg0, u8 *, 0x157) = 0U;
            fn_8004827C((s32) arg0);
        }
        goto block_116;
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0x2C0);
    if ((u8) M2C_FIELD(temp_r3, u8 *, 0xD0) != 0) {
        M2C_FIELD(temp_r3, u8 *, 0xD0) = 0U;
        M2C_FIELD(arg0, u8 *, 0x156) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C0), u8 *, 0xD1);
        M2C_FIELD(arg0, u8 *, 0x157) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C0), u8 *, 0xD2);
    }
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) != 5)) {
        M2C_FIELD(arg0, u8 *, 0x3D0) = 1U;
    }
    if ((((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5)) && ((u8) M2C_FIELD(arg0, u8 *, 0x3D0) != 0)) {
        M2C_FIELD(arg0, u8 *, 0x3D0) = 0U;
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x3D4);
        if ((temp_r3_2 >= 0) && (fn_80090D98((u32) temp_r3_2) != 0)) {
            M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
        }
        temp_ret = fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x10CU, 0U, 0U, 0U, lbl_80387808, lbl_8038780C, ((s32)0), ((s32)0));
        var_r4 = (u32) (u64) temp_ret;
        M2C_FIELD(arg0, s32 *, 0x3D4) = temp_ret;
    }
    fn_800474F0(arg0, var_r4, ((s32)0), ((s32)0));
    if ((u8) M2C_FIELD(arg0, u8 *, 0x12C) == 1) {
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x140) == lbl_8038782C) {
            M2C_FIELD(arg0, f32 *, 0x134) = (f32) (M2C_FIELD(arg0, f32 *, 0x134) * lbl_80387830);
            M2C_FIELD(arg0, f32 *, 0x138) = (f32) (M2C_FIELD(arg0, f32 *, 0x138) * lbl_80387830);
        }
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) && (temp_r0 = M2C_FIELD(arg0, s32 *, 0x34), ((temp_r0 < 3) == 0)) && (temp_r0 <= 7)) {
        fn_800481A4((void *) arg0, 1);
    } else {
        fn_800481A4((void *) arg0, 0);
    }
    temp_f1_2 = fn_8004A61C(arg0);
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    temp_ret_2 = fn_80024194(arg0, (u32) &arg_sp60, temp_f1_2, ((s32)0), ((s32)0));
    temp_f1_3 = M2C_BITWISE(f32, temp_ret_2);
    var_r4_2 = (u32) (u64) temp_ret_2;
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((u32) temp_r0_2 <= 0xBU) {
        var_r3 = &jumptable_80227A98;
        switch (temp_r0_2) {                        /* switch 1 */
        case 0:                                     /* switch 1 */
            temp_r0_3 = M2C_FIELD(arg0, M2C_UNK **, 0x2AC);
            temp_r29 = M2C_FIELD(arg0, void **, 0x2C0);
            switch ((u32) temp_r0_3) {                    /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                M2C_FIELD(arg0, s8 *, 0xF8) = 1;
                var_r4_2 = (u32) (u64) fn_800CAA44(arg0 + 0x80, lbl_80387834);
                M2C_FIELD(temp_r29, f32 *, 0x90) = (f32) lbl_8038780C;
                M2C_FIELD(temp_r29, f32 *, 0x94) = (f32) lbl_80387808;
                M2C_FIELD(temp_r29, f32 *, 0x98) = (f32) lbl_80387808;
                M2C_FIELD(arg0, M2C_UNK **, 0x2AC) = (M2C_UNK *) (M2C_FIELD(arg0, M2C_UNK **, 0x2AC) + 1);
                break;
            case 1:                                 /* switch 2 */
                M2C_FIELD(temp_r29, f32 *, 0x90) = (f32) (M2C_FIELD(temp_r29, f32 *, 0x90) + lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(temp_r29, f32 *, 0x90) == lbl_80387808) {
                    M2C_FIELD(temp_r29, f32 *, 0x90) = (f32) lbl_80387808;
                    M2C_FIELD(arg0, M2C_UNK **, 0x2AC) = (M2C_UNK *) (M2C_FIELD(arg0, M2C_UNK **, 0x2AC) + 1);
                }
                break;
            case 2:                                 /* switch 2 */
                M2C_FIELD(temp_r29, f32 *, 0x94) = (f32) (M2C_FIELD(temp_r29, f32 *, 0x94) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(temp_r29, f32 *, 0x94) == lbl_8038780C) {
                    M2C_FIELD(temp_r29, f32 *, 0x94) = (f32) lbl_8038780C;
                    M2C_FIELD(arg0, M2C_UNK **, 0x2AC) = (M2C_UNK *) (M2C_FIELD(arg0, M2C_UNK **, 0x2AC) + 1);
                }
                break;
            case 3:                                 /* switch 2 */
                M2C_FIELD(temp_r29, f32 *, 0x98) = (f32) (M2C_FIELD(temp_r29, f32 *, 0x98) - (lbl_80385B08 / lbl_80387838));
                if (M2C_FIELD(temp_r29, f32 *, 0x98) < lbl_8038780C) {
                    M2C_FIELD(temp_r29, f32 *, 0x98) = (f32) lbl_8038780C;
                    M2C_FIELD(arg0, s8 *, 0xF8) = 0;
                    var_r4_2 = (u32) fn_80047C18(arg0, 2);
                }
                break;
            }
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x340) + fn_8003C180(2, (s32) var_r4_2, ((s32)0), ((s32)0)));
            break;
        case 1:                                     /* switch 1 */
            temp_r0_4 = M2C_FIELD(arg0, M2C_UNK **, 0x2AC);
            temp_r29_2 = M2C_FIELD(arg0, void **, 0x2C0);
            switch ((u32) temp_r0_4) {                    /* switch 3; irregular */
            case 0:                                 /* switch 3 */
                temp_r5 = M2C_FIELD(arg0, s32 *, 0x3DC);
                arg_sp28 = temp_r5;
                arg_sp2C = M2C_FIELD(arg0, s32 *, 0x3E0);
                fn_800D32DC(&arg_sp28, 0, temp_r5, ((s32)0));
                M2C_FIELD(temp_r29_2, f32 *, 0x90) = (f32) lbl_80387808;
                M2C_FIELD(temp_r29_2, f32 *, 0x94) = (f32) lbl_8038780C;
                M2C_FIELD(arg0, M2C_UNK **, 0x2AC) = (M2C_UNK *) (M2C_FIELD(arg0, M2C_UNK **, 0x2AC) + 1);
                break;
            case 1:                                 /* switch 3 */
                M2C_FIELD(temp_r29_2, f32 *, 0x94) = (f32) (M2C_FIELD(temp_r29_2, f32 *, 0x94) + lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(temp_r29_2, f32 *, 0x94) == lbl_80387808) {
                    M2C_FIELD(temp_r29_2, f32 *, 0x94) = (f32) lbl_80387808;
                    M2C_FIELD(arg0, M2C_UNK **, 0x2AC) = (M2C_UNK *) (M2C_FIELD(arg0, M2C_UNK **, 0x2AC) + 1);
                }
                break;
            case 2:                                 /* switch 3 */
                M2C_FIELD(temp_r29_2, f32 *, 0x90) = (f32) (M2C_FIELD(temp_r29_2, f32 *, 0x90) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(temp_r29_2, f32 *, 0x90) == lbl_8038780C) {
                    fn_8003CE84((u32) &lbl_802B2900, arg0);
                    fn_8003CFD0((u32) &lbl_802B2900, arg0);
                }
                break;
            }
            break;
        case 2:                                     /* switch 1 */
            fn_8004E25C(arg0);
            break;
        case 3:                                     /* switch 1 */
            fn_8004DB24(arg0, temp_f1_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            break;
        case 4:                                     /* switch 1 */
            fn_8004D5F0(arg0, temp_f1_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            break;
        case 5:                                     /* switch 1 */
            fn_8004CF68(arg0, temp_f1_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            break;
        case 6:                                     /* switch 1 */
            fn_8004CBAC(arg0, temp_f1_3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            break;
        case 7:                                     /* switch 1 */
            if ((M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0x2AC) == NULL) {
                fn_80045D54(arg0);
                var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x2AC);
                M2C_FIELD(arg0, M2C_UNK **, 0x2AC) = (M2C_UNK *) (var_r3 + 1);
            }
            M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) ((lbl_80387844 * lbl_80385B00 * M2C_FIELD(arg0, f32 *, 0x138)) + M2C_FIELD(arg0, f32 *, 0x2C8));
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x2C8);
            M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) -((lbl_80387848 * (lbl_80385B00 * temp_f1_4)) - temp_f1_4);
            M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) -((lbl_8038784C * lbl_80385B00 * M2C_FIELD(arg0, f32 *, 0x134)) - M2C_FIELD(arg0, f32 *, 0x2C4));
            M2C_FIELD(arg0, f32 *, 0x2C4) = fn_8003C844((s32) var_r3);
            M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2D4) * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x2CC));
            fn_80050C20((void *) arg0);
            fn_800507D0(arg0);
            fn_8004EC34(arg0, 0U, lbl_8038780C, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            if (M2C_FIELD(arg0, f32 *, 0x84) > M2C_FIELD(fn_8005751C(), f32 *, 0xC)) {
                temp_f31 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(fn_8005751C(), f32 *, 0xC);
                temp_f30 = M2C_FIELD(fn_8005751C(), f32 *, 0xC);
                temp_ret_3 = (void *) (fn_8005751C());
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - fn_8003C370((s32) temp_ret_3, (s32) (u32) (u64) temp_ret_3, ((s32)0), ((s32)0), ((s32)0)));
            }
            var_f1 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
            if (M2C_FIELD(arg0, f32 *, 0x84) < var_f1) {
                temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(fn_8005751C(), f32 *, 0x10);
                temp_f31_2 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
                temp_ret_4 = (void *) (fn_8005751C());
                var_f1 = fn_8003C370((s32) temp_ret_4, (s32) (u32) (u64) temp_ret_4, ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - var_f1);
            }
            temp_r3_3 = fn_80046ABC(arg0, var_f1, ((s32)0), ((s32)0));
            if (M2C_FIELD(arg0, f32 *, 0x110) < (lbl_80387854 * M2C_FIELD(arg0, f32 *, 0x118))) {
                M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_8038780C;
            }
            temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x2CC);
            if ((temp_f1_5 < lbl_80387858) || (temp_f1_5 > lbl_8038785C)) {
                M2C_FIELD(arg0, f32 *, 0x2CC) = fn_8003C7E8((s32) temp_r3_3);
                M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) & ~8);
                fn_80047C18(arg0, 3, 0);
            }
            break;
        case 8:                                     /* switch 1 */
            fn_8004C38C(arg0);
            break;
        case 9:                                     /* switch 1 */
            temp_r0_5 = M2C_FIELD(arg0, M2C_UNK **, 0x2AC);
            switch ((u32) temp_r0_5) {                    /* switch 4; irregular */
            case 0:                                 /* switch 4 */
                M2C_FIELD(&lbl_802A2D20, s8 *, 2) = 0;
                fn_8009145C(0x112U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_80387808, lbl_8038780C);
                fn_8004827C((s32) arg0);
                fn_800D31D8(arg0 + 0x3DC, 1, ((s32)0));
                arg_sp10 = 0;
                arg_sp14 = -1;
                fn_800D335C((u32) &arg_sp18, (u32) &arg_sp10, arg0, 0x12CU, 0U, 0U, 0U, 1U, lbl_80387814);
                arg_sp20 = arg_sp10;
                arg_sp24 = arg_sp14;
                fn_800D2D78(&arg_sp20, arg0 + 0x70);
                M2C_FIELD(arg0, u8 *, 0x157) = 0U;
                M2C_FIELD(arg0, u8 *, 0x156) = 0U;
                temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x3D4);
                if ((temp_r3_4 >= 0) && (fn_80090D98((u32) temp_r3_4) != 0)) {
                    M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                }
                temp_r3_5 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r3_5 < 4U) {
                    fn_8012632C((s32) temp_r3_5, 2);
                    fn_800472AC((s32) arg0);
                    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x3D4);
                    if ((temp_r3_6 >= 0) && (fn_80090D98((u32) temp_r3_6) != 0)) {
                        M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                    }
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
                        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                    }
                    fn_800328A8(arg0, 0U, (u32) ((u8 *)&lbl_802279D8 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18)));
                }
                M2C_FIELD(arg0, s8 *, 0xF8) = 1;
                M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) lbl_8038783C;
                M2C_FIELD(arg0, M2C_UNK **, 0x2AC) = (M2C_UNK *) (M2C_FIELD(arg0, M2C_UNK **, 0x2AC) + 1);
                break;
            case 1:                                 /* switch 4 */
                M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) (M2C_FIELD(arg0, f32 *, 0x3E4) - lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x3E4) < lbl_8038780C) {
                    fn_8003CE84((u32) &lbl_802B2900, arg0);
                    fn_8003CFD0((u32) &lbl_802B2900, arg0);
                }
                break;
            }
            break;
        case 10:                                    /* switch 1 */
            fn_8004C084(arg0);
            break;
        case 11:                                    /* switch 1 */
            fn_8004BA4C(arg0);
            break;
        }
    }
    if ((u32) (M2C_FIELD(arg0, s32 *, 0) + 0x10000) != -1U) {
        var_r4_3 = 0;
        if (((u8) M2C_FIELD(arg0, u8 *, 0x334) <= 1U) && (M2C_FIELD(arg0, f32 *, 0x330) > lbl_80387808)) {
            var_r4_3 = 1;
        }
        fn_800482C4((void *) arg0, (s32) var_r4_3);
        var_f1_2 = M2C_BITWISE(f32, fn_80047DF4(arg0));
        temp_r0_6 = M2C_FIELD(arg0, s32 *, 0x34);
        if ((temp_r0_6 >= 3) && (temp_r0_6 <= 7)) {
            var_f1_2 = M2C_BITWISE(f32, fn_80044E8C(arg0));
        }
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x34) <= 2)) {
            M2C_FIELD(arg0, f32 *, 0x3B8) = (f32) ((lbl_80387830 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x3B8));
            temp_ret_5 = fn_8003C7E8((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D));
            temp_r3_7 = M2C_BITWISE(s32, temp_ret_5);
            if (temp_ret_5 < lbl_8038780C) {
                temp_ret_6 = fn_8003C7E8(temp_r3_7);
                var_r4_4 = (u32) M2C_BITWISE(u64, temp_ret_6);
                var_f2 = -temp_ret_6;
            } else {
                temp_ret_7 = fn_8003C7E8(temp_r3_7);
                var_r4_4 = (u32) M2C_BITWISE(u64, temp_ret_7);
                var_f2 = temp_ret_7;
            }
            temp_f30_3 = lbl_80387814 * var_f2;
            temp_ret_8 = fn_8003C180(0, (s32) var_r4_4, ((s32)0), ((s32)0));
            temp_f1_6 = fn_8003C180(0, (s32) (u32) M2C_BITWISE(u64, temp_ret_8), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, f32 *, 0x360) = temp_ret_8;
            M2C_FIELD(arg0, f32 *, 0x364) = temp_f1_6;
            M2C_FIELD(arg0, f32 *, 0x368) = (f32) lbl_80387808;
            M2C_FIELD(arg0, f32 *, 0x36C) = (f32) lbl_80387808;
            M2C_FIELD(arg0, f32 *, 0x370) = (f32) lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x378) = (f32) lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x37C) = (f32) lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x380) = (f32) lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x384) = (f32) lbl_8038780C;
            M2C_FIELD(arg0, s16 *, 0x3C4) = 1;
        } else {
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xE6) < 4U)) {
                fn_8008C92C(arg0 + 0x80, arg0 + 0x388, arg0 + 0x3AC, (u32) &arg_sp50, arg0, 6U, 1U, M2C_BITWISE(f32, fn_8008C92C(arg0 + 0x80, arg0 + 0x370, arg0 + 0x3A0, arg0 + 0x360, arg0, 6U, 0U, var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(arg0, s16 *, 0x3C4) = 2;
            } else {
                fn_8008C92C(arg0 + 0x80, arg0 + 0x370, arg0 + 0x3A0, arg0 + 0x360, arg0, 6U, -1U, var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(arg0, s16 *, 0x3C4) = 1;
            }
            M2C_FIELD(arg0, f32 *, 0x3B8) = (f32) lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x3C0) = (f32) lbl_8038780C;
            M2C_FIELD(arg0, f32 *, 0x3BC) = (f32) lbl_8038780C;
        }
block_116:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 0) {
            temp_r3_8 = M2C_FIELD(arg0, void **, 0x2C0);
            temp_f3 = M2C_FIELD(temp_r3_8, f32 *, 0x94);
            if (temp_f3 > lbl_8038780C) {
                var_f3 = -((lbl_80385B08 * lbl_80387830) - temp_f3);
                if (var_f3 < lbl_8038780C) {
                    var_f3 = lbl_8038780C;
                }
                M2C_FIELD(temp_r3_8, f32 *, 0x94) = var_f3;
            }
        }
        fn_80046568((s32) arg0);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) {
            arg_sp38 = M2C_FIELD(arg0, f32 *, 0x70);
            arg_sp3C = M2C_FIELD(arg0, f32 *, 0x74);
            arg_sp40 = M2C_FIELD(arg0, f32 *, 0x78);
            temp_f30_4 = (M2C_FIELD(arg0, f32 *, 0x110) / lbl_80387854) * lbl_80387870;
            arg_sp3C = M2C_BITWISE(f32, fn_80066520((u32) &arg_sp38, (u32) &arg_sp70, 0U, 0x7FFU, lbl_80387854));
            arg_sp38 += M2C_FIELD(arg0, f32 *, 0x60) * lbl_8038780C;
            temp_f4 = M2C_FIELD(arg0, f32 *, 0x68);
            arg_sp40 += temp_f4 * lbl_8038780C;
            fn_800CB6B0((u32) &arg_sp30, (u32) (M2C_FIELD(arg0, u8 **, 0x2C0) + 0xD4), arg0, (u32) &arg_sp38, (u32) arg_sp74, ((u32) ((s32)0) >> 0x1EU) & 1, 1U, 0U, temp_f30_4, lbl_80387840, M2C_FIELD(arg0, f32 *, 0x74), temp_f4, lbl_8038780C);
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) {
            fn_8008E61C(M2C_FIELD(arg0, s32 *, 0xA8), arg0 + 0x40);
        }
    }
    return fn_80016388(2U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
}
