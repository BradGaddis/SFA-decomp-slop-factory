#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_803851F8;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern f32 lbl_80387814;
extern const f32 lbl_8038781C;
extern const f32 lbl_8038783C;
extern const f32 lbl_80387870;
extern const f32 lbl_803878A0;
extern const f32 lbl_80387904;

u32 fn_8004EC34(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp84;
    M2C_UNK sp50;
    f32 sp4C;
    s32 sp48;
    s32 sp44;
    f32 sp38;
    M2C_UNK sp2C;
    M2C_UNK sp20;
    M2C_UNK sp14;
    f32 sp10;
    f32 spC;
    f32 temp_f31_2;
    M2C_UNK *var_r3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 sp8;
    f32 temp_f3;
    s16 temp_r5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r30;
    u32 temp_ret;
    u32 var_r0;
    u32 var_r27;
    u32 var_r28;
    u32 var_r29;
    u32 var_r30;
    u8 temp_r6;
    u8 temp_r6_2;
    void *temp_r3;
    void *temp_r3_2;

    u8 *sp40;
    u8 *sp3C;
    u8 *sp8A;
    M2C_FIELD(arg0, s8 *, 0x2D0) = 0;
    M2C_FIELD(arg0, f32 *, 0x2FC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2FC) - lbl_80385B08);
    temp_r0 = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C4));
    sp44 = temp_r0;
    sp4C = lbl_80387808;
    temp_r0_2 = -(s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C8));
    sp48 = temp_r0_2;
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) -temp_r0_2;
    M2C_FIELD(arg0, s32 *, 0x94) = temp_r0;
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2CC));
    fn_8003C754(&sp38, &sp44);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2E4);
    if (temp_f1 > lbl_8038780C) {
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2D8) * (temp_f1 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x80));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2DC) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x84));
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2E0) * (M2C_FIELD(arg0, f32 *, 0x2E4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x88));
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) -((lbl_803878A0 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2E4));
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2F4);
    if (temp_f1_2 > lbl_8038780C) {
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2E8) * (temp_f1_2 * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x80));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2EC) * (M2C_FIELD(arg0, f32 *, 0x2F4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x84));
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((M2C_FIELD(arg0, f32 *, 0x2F0) * (M2C_FIELD(arg0, f32 *, 0x2F4) * lbl_80385B00)) + M2C_FIELD(arg0, f32 *, 0x88));
        M2C_FIELD(arg0, f32 *, 0x2F4) = (f32) -((lbl_803878A0 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2F4));
    }
    fn_8015E8DC(&sp2C, &sp38, ((s32)0));
    if ((s32) arg1 != 2) {
        if ((s32) arg1 < 2) {
            if ((s32) arg1 < 1) {

            } else if ((u32) M2C_FIELD(arg0, u32 *, 0x304) == 0U) {
                fn_8015E8A8(&sp2C, &sp2C, arg0 + 0x324);
            }
        }
    } else if ((u32) M2C_FIELD(arg0, u32 *, 0x304) == 0U) {
        fn_8015E8DC(&sp20, arg0 + 0x324, ((s32)0));
        fn_8015E8A8(&sp2C, &sp2C, &sp20);
    }
    temp_r3 = (void *) (arg0 + 0x80);
    fn_8015E874(temp_r3, temp_r3, &sp2C);
    if ((M2C_BITWISE(f32, fn_80066520(arg0 + 0x80, (u32) &sp84, arg0, 0x7FFU, ((s32)0))) > (M2C_FIELD(arg0, f32 *, 0x84) - *((u8 *)&lbl_803851F8 + (M2C_FIELD(arg0, u8 *, 0x155) * 4)))) && ((u32) sp8A == 0x1F)) {
        var_r0 = 1U;
    } else {
        var_r0 = 0U;
    }
    if (var_r0 != 0U) {
        M2C_FIELD(arg0, s8 *, 0x2D1) = 1;
        temp_r6 = M2C_FIELD(arg0, u8 *, 0xE6);
        temp_r5 = M2C_FIELD(arg0, s16 *, 0x26E);
        if (temp_r6 < 4U) {
            return fn_8004600C(arg0, 2U, (u32) temp_r5, (u32) temp_r6, -1U);
        }
        return fn_8004600C(arg0, 2U, temp_r5 * 0xA, (u32) temp_r6, -1U);
    }
    if (((u32) M2C_FIELD(arg0, u32 *, 0x310) == 0U) || ((s32) arg1 != 2) || (var_r3 = &lbl_802A2B60, (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 1) == 0))) {
        temp_f3 = -(u32) sp3C;
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x80);
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f29 = M2C_FIELD(arg0, f32 *, 0x88);
        sp8 = -sp38;
        spC = temp_f3;
        sp10 = -(u32) sp40;
        temp_ret = fn_80061F84(arg0 + 0x80, (u32) &sp8, (u32) &sp50, arg0, 2U, lbl_80387814, lbl_80387904, temp_f3, ((s32)0), ((s32)0));
        ((s32)0);
        if (M2C_BITWISE(f32, temp_ret) == lbl_8038780C) {
            fn_8003C370(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0));
            fn_8015E8DC(&sp14, &sp38, ((s32)0));
            temp_r3_2 = (void *) (arg0 + 0x80);
            fn_8015E874(temp_r3_2, temp_r3_2, &sp14);
            var_r30 = 1U;
        } else {
            var_r30 = 0U;
        }
        if ((fn_8004FF28(arg0, (u32) &sp38, ((s32)0), ((s32)0), ((s32)0)) != 0) && (var_r30 != 0U)) {
            M2C_FIELD(arg0, f32 *, 0x80) = temp_f31;
            M2C_FIELD(arg0, f32 *, 0x84) = temp_f30;
            M2C_FIELD(arg0, f32 *, 0x88) = temp_f29;
        }
        var_r3 = (int *) (fn_8004F0FC(arg0, (u32) &sp38));
    }
    temp_f31_2 = lbl_8038783C;
    var_r29 = arg0;
    var_r28 = arg0;
    var_r27 = 0;
    do {
        if (M2C_FIELD(var_r29, f32 *, 0x1BC) > temp_f31_2) {
            /* add `extern f32 fn_80045FD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r30 = fn_80045FD4((s32) M2C_FIELD(var_r28, s16 *, 0x264));
            if (M2C_FIELD(arg0, f32 *, 0x2FC) < lbl_8038780C) {
                temp_r6_2 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r6_2 < 4U) {
                    fn_8004600C(arg0, var_r27, 0x46U, (u32) temp_r6_2, -1U);
                } else {
                    fn_8004600C(arg0, var_r27, 0x2BCU, (u32) temp_r6_2, -1U);
                }
                M2C_FIELD(arg0, f32 *, 0x2FC) = (f32) lbl_80387808;
            }
            var_r3 = (int *) (fn_80045FD4((s32) M2C_FIELD(var_r28, s16 *, 0x264)));
            if ((int) (u32) var_r3 > temp_r30) {
                M2C_FIELD(arg0, f32 *, 0x2F4) = (f32) lbl_80387870;
                M2C_FIELD(arg0, f32 *, 0x2E8) = (f32) M2C_FIELD(arg0, f32 *, 0x1C4);
                M2C_FIELD(arg0, f32 *, 0x2EC) = (f32) M2C_FIELD(arg0, f32 *, 0x1C8);
                M2C_FIELD(arg0, f32 *, 0x2F0) = (f32) M2C_FIELD(arg0, f32 *, 0x1CC);
            }
        }
        var_r27 += 1;
        var_r28 += 2;
        var_r29 += 4;
    } while ((s32) var_r27 < 2);
    return (u32) var_r3;
}
