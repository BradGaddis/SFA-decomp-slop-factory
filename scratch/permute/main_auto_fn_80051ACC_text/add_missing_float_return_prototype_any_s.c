#include "types.h"

extern f32 fn_8003C180();
extern f32 fn_80054C98();
M2C_UNK fn_800C29C4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387918;
extern const f32 lbl_80387928;
extern const f32 lbl_80387934;
extern f32 lbl_8038793C;
extern f32 lbl_8038794C;
extern const f32 lbl_8038795C;
extern const f32 lbl_80387960;
extern const f32 lbl_80387964;
extern const f32 lbl_80387968;
extern const f32 lbl_8038796C;

u32 fn_80051ACC(u32 arg0) {
    M2C_UNK spA8;
    M2C_UNK sp84;
    M2C_UNK sp60;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    s32 sp44;
    s32 sp28;
    M2C_UNK sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 temp_r0;
    M2C_UNK sp20;
    s32 sp1C;
    u32 temp_ret;
    s32 sp14;
    u8 *sp58;
    s16 spC;
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;
    s32 sp40;
    s32 temp_r29;
    u32 *var_r28;
    s32 sp18;
    u8 temp_r28;
    void *temp_r6;

    s32 sp10;
    u8 *sp5C;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2AC);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {

            } else {
                M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                M2C_FIELD(arg0, s8 *, 0x157) = 0;
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x110);
                var_f0 = lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x118);
                if (temp_f2 > var_f0) {

                } else {
                    var_f0 = temp_f2;
                }
                M2C_FIELD(arg0, f32 *, 0x358) = var_f0;
                M2C_FIELD(arg0, f32 *, 0x388) = (f32) lbl_80387918;
                fn_800472AC((s32) arg0);
                sp40 = 0;
                sp44 = -1;
                fn_800D335C((u32) &sp38, (u32) &sp40, arg0, 0x12BU, 0U, 0U, 0U, 1U, lbl_8038795C);
                sp30 = sp40;
                sp34 = sp44;
                fn_800D2D78(&sp30, arg0 + 0x70);
                sp28 = sp40;
                sp2C = sp44;
                fn_800D2718(&sp28, sp40);
                fn_800D335C((u32) &sp20, (u32) &sp40, arg0, 0x12CU, 0U, 0U, 0U, 1U, lbl_8038795C);
                sp18 = sp40;
                sp1C = sp44;
                fn_800D2D78(&sp18, arg0 + 0x70);
                sp10 = sp40;
                sp14 = sp44;
                fn_800D2718(&sp10, sp40);
                fn_800C29C4();
                M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
            }
        }
    } else {
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0x388) == lbl_80387928) {
            fn_8009145C(0x113U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_80387934, lbl_80387918);
            M2C_FIELD(arg0, u8 *, 0x156) = 0U;
            M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
        }
    }
    M2C_FIELD(arg0, f32 *, 0x388) = (f32) (M2C_FIELD(arg0, f32 *, 0x388) + lbl_80385B08);
    if ((M2C_FIELD(arg0, f32 *, 0x388) / lbl_80387960) > lbl_80387934) {

    }
    temp_f1 = fn_8003C180(6, ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, f32 *, 0x110) = temp_f1;
    /* add `extern f32 fn_800456D8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_800456D8(arg0, 0U, ((s32)0), ((s32)0), temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f2 = lbl_80387918;
    temp_f1_2 = lbl_80387964 * M2C_BITWISE(f32, fn_80054C98(arg0, (u32) (u64) temp_ret, ((s32)0), lbl_80387918, lbl_80387918, ((s32)0), ((s32)0), ((s32)0))) * lbl_80385B00;
    if (temp_f1_2 < var_f2) {
        var_f0_2 = -temp_f1_2;
    } else {
        var_f0_2 = temp_f1_2;
    }
    if (var_f2 < var_f0_2) {
        var_f2 = temp_f1_2;
    }
    M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) + (var_f2 + M2C_BITWISE(f32, temp_ret)));
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x2E0);
    temp_f1_3 = -((lbl_80387968 * (lbl_80385B00 * temp_f2_2)) - temp_f2_2);
    M2C_FIELD(arg0, f32 *, 0x2E0) = temp_f1_3;
    M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) lbl_80387918;
    fn_80053628(arg0, M2C_BITWISE(f32, fn_8004A6E8(arg0, 0U, temp_f1_3, temp_f2_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r6 = M2C_FIELD(arg0, void **, 0x2B0);
    sp8 = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
    spA = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
    spC = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
    fn_8001295C((s32) &sp60, (s32) &sp8, 4);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 1) {
        sp48 = M2C_FIELD(arg0, f32 *, 0x2B4) + M2C_FIELD(arg0, f32 *, 0x364);
        sp4C = M2C_FIELD(arg0, f32 *, 0x2B8) + M2C_FIELD(arg0, f32 *, 0x368);
        sp50 = M2C_FIELD(arg0, f32 *, 0x2BC) + M2C_FIELD(arg0, f32 *, 0x36C);
        fn_800131C4(&sp54, &sp48, &sp60);
        sp8 = (s16) (lbl_8038796C * (M2C_FIELD(arg0, f32 *, 0x2D8) - M2C_FIELD(arg0, f32 *, 0x360)));
    } else {
        fn_800131C4(&sp54, arg0 + 0x2B4, &sp60);
        sp8 = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2D8));
    }
    spA = 0x8000 - (s32) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2DC));
    spC = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2E0));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp54);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp58);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp5C);
    fn_8001295C((s32) &sp84, (s32) &sp8, 4);
    fn_80013228(&spA8, &sp84, &sp60);
    fn_80011F78((u32) &spA8, (u32) &sp8, ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) sp8;
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) spA;
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) spC;
    sp48 = M2C_FIELD(arg0, f32 *, 0x2B4);
    sp4C = M2C_FIELD(arg0, f32 *, 0x2B8);
    sp50 = M2C_FIELD(arg0, f32 *, 0x2BC);
    fn_800131C4(&sp54, &sp48, &sp60);
    M2C_FIELD(arg0, f32 *, 0x348) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp54);
    M2C_FIELD(arg0, f32 *, 0x34C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp58);
    M2C_FIELD(arg0, f32 *, 0x350) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp5C);
    sp4C += lbl_8038793C;
    fn_800131C4(&sp54, &sp48, &sp60);
    M2C_FIELD(arg0, f32 *, 0x338) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp54);
    M2C_FIELD(arg0, f32 *, 0x33C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + (u32) sp58);
    M2C_FIELD(arg0, f32 *, 0x340) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + (u32) sp5C);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) {
        fn_8004A49C(arg0);
    }
    var_r3 = &lbl_802A2B60;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x177) >> 1U) & 1) {
        temp_r28 = M2C_FIELD(arg0, u8 *, 0xE6);
        fn_800328A8(arg0, 0U, 0U);
        temp_r29 = temp_r28 * 0x48;
        var_r28 = (unsigned int *) (*((u8 *)&lbl_802A2B60 + temp_r29));
        if ((var_r28 != NULL) && ((u32) *var_r28 == (u32) M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r29), u32 *, 4))) {

        } else {
            var_r28 = NULL;
        }
        if (var_r28 != NULL) {
            fn_8003CE84((u32) &lbl_802B2900, (u32) var_r28);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) var_r28);
            *((u8 *)&lbl_802A2B60 + temp_r29) = 0;
        }
        fn_8003CE84((u32) &lbl_802B2900, arg0);
        var_r3 = (int *) (fn_8003CFD0((u32) &lbl_802B2900, arg0));
    }
    return (u32) var_r3;
}
